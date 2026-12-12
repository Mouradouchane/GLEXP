#if 1
#pragma once 

#ifndef CORE_MEMORY_REGISTRE_CPP
#define CORE_MEMORY_REGISTRE_CPP

#include <vector>

#include "core/logger/logger.hpp"
#include "registery.hpp"

#ifdef DEBUG
	static auto _core_registry_alloc_logger_ = CORE_GET_LOGGER(MEMORY_ALLOCATOR_LOGGER);
#else 
	static auto _core_registry_alloc_logger_ = nullptr;
#endif

#define _LOGGER_  _core_registry_alloc_logger_

namespace core {

/*
		constructor
*/ 
/*
memory_registry::memory_registry() NOEXP {
	
	// setup variables
	// this->capacity = memory_registry::default_register_capacity;
	this->capacity = 512;
	this->size = sizeof(memory_allocation) * this->capacity;

	// allocate list memory
	memory_handle_g ghand = core::memory::allocate(
		memory_request{
			.size = this->size,
			.tag = subsystem_memory_tag::memory_system
		}
	);
	
	this->handle = ghand;

	// fill list
	this->list = (memory_allocation*)this->handle._ptr_;
	// std::memset(this->list, 0, this->size);

	// update variables
	this->allocations_count = 0;
	this->allocations_size  = 0;

	if (this->list) {
		CORE_DEBUG(0,"new registry created with capacity={} .", this->capacity);
	}

}
*/

memory_registry::memory_registry(u32 register_capacity) NOEXP {
	
	core::allocator g_allocator;

	// set variables
	this->capacity = (register_capacity) ? register_capacity : memory_registry::default_register_capacity;
	this->size = sizeof(memory_allocation) * this->capacity;

	// allocate list memory
	this->handle = g_allocator.allocate(
		memory_request{
			.size = this->size,
			.tag = (u8)subsystem_memory_tag::memory_system
		}
	);

	// fill list
	this->list = (memory_allocation*)this->handle.pointer();
	std::memset(this->list, 0, this->size);
	
	this->allocations_count = 0;
	this->allocations_size  = 0;
			
	if (this->list) {
		CORE_DEBUG(0, "new registry created with capacity={} .", this->capacity);
	}
}

/*
	destructor
*/

memory_registry::~memory_registry() NOEXP {
	core::allocator g_allocator;

	// [WARNNING] : any allocations left registred in register will be lost !
	g_allocator.deallocate(this->handle);

	this->size     = 0;
	this->capacity = 0;
}


/*
	registry public functions
*/

u32 memory_registry::insert(void* ptr, u32 size, memory_tag _tag_) NOEXP {

	if (this->allocations_count < this->capacity) {

		// hash then search for empty place to insert new allocation
		u32 index = this->hash_pointer(ptr);
		u32 i = this->search(index, nullptr);

		if (i < this->capacity) {
		#ifdef DEBUG
			this->list[i] = memory_allocation{ ptr , size , _tag_ };
		#else 
			this->list[i] = memory_allocation{ ptr , size };
		#endif

			this->allocations_count += 1;
			this->allocations_size  += size;

			return i;
		}
		else { // failed to find empty place in registry 
			CORE_FATAL(CORE_LOG_CONFIG_ALL, REGISTRY_FAILED_TO_INSERT, core::pointer_to_hex_string(ptr), size);
			return this->capacity;
		}

	}
	else {
		CORE_WARN(CORE_LOG_CONFIG_ALL, REGISTRY_IS_FULL);
		return this->capacity;
	}

}

u32 memory_registry::insert(memory_allocation allocation) NOEXP {
	return this->insert(allocation.ptr, allocation.size, allocation.tag);
}

void memory_registry::remove(u32 index) NOEXP {
	if (index < this->size) this->list[index] = memory_allocation{};
}

memory_allocation memory_registry::cut(void* ptr, u32 index) NOEXP {

	memory_allocation alloc = {0};

	if (index < this->capacity) {

		if(this->list[index].ptr == ptr) {

			alloc = this->list[index];

			this->allocations_count -= 1;
			this->allocations_size  -= this->list[index].size;

			this->list[index] = {0};
		}

		return alloc;
	}
	else { // ptr not found
		CORE_ERROR(CORE_LOG_CONFIG_ALL, REGISTRY_PTR_NOT_FOUND, core::pointer_to_hex_string(ptr));
		return alloc;
	}

}

memory_allocation memory_registry::cut(u32 index) NOEXP {

	memory_allocation alloc = { 0 };

	if (index < this->capacity) {

		alloc = this->list[index];

		this->allocations_count -= 1;
		this->allocations_size  -= this->list[index].size;

		this->list[index] = { 0 };
	
		return alloc;
	}
	else { // ptr not found
		CORE_ERROR(CORE_LOG_CONFIG_ALL, CORE_INDEX_OUT_OF_RANGE ,index , "registery");
		return alloc;
	}

}


u32 memory_registry::exist(void* ptr) NOEXP {
	return this->search(this->hash_pointer(ptr), ptr);
}

u64 memory_registry::get_size() NOEXP {
	return this->size;
}

u64 memory_registry::get_capacity() NOEXP {
	return this->capacity;
}

u32 memory_registry::get_allocations_count() NOEXP {
	return this->allocations_count;
}

u32 memory_registry::get_allocations_size()  NOEXP {
	return this->allocations_size;
}

// note: this could be a disaster on preformance level because it O(N)
memory_allocation_info memory_registry::get_allocation_with_size(u32 target_size) NOEXP {

	for (u32 i = 0; i < this->capacity; i++) {

		if (this->list[i].size >= target_size) {
			return memory_allocation_info { 
				.ptr   = this->list[i].ptr,
				.size  = this->list[i].size,
				.index = i,
				.tag   = this->list[i].tag
			};
		}

	}

	return memory_allocation_info{ 0 };
}

// O(1) faster
memory_allocation memory_registry::get_allocation_info(u32 index) NOEXP {

	if (index < this->capacity) {
		return this->list[index];
	}

	return memory_allocation {
		.ptr  = nullptr,
		.size = 0
	};
}


void memory_registry::merge_free_areas() NOEXP {

	// copy list
	std::vector<memory_allocation> c_list(this->list , this->list + this->capacity);

	// sort allocations by address
	std::sort(
		c_list.begin(), c_list.end(), 
		[&](memory_allocation const& A , memory_allocation const& B) -> bool {
			return (A.ptr < B.ptr);
		}
	);

	// start the merge process
	for (u32 i = 0; i < (c_list.size() - 1); i++) {
		
		// if tow allocations contigues in list
		if (c_list[i + 1].ptr == ((byte*)c_list[i].ptr + c_list[i].size)) {
			// merge both of them
			c_list[i + 1].ptr   = c_list[i].ptr;
			c_list[i + 1].size += c_list[i].size;

			// empty current allocation
			c_list[i] = memory_allocation{ 0 };
		}

	}

	// empty registry list
	std::memset(this->list, 0, this->size);

	memory_allocation_info new_biggest = { 0 };

	// insert back the new once
	for (u32 i = 0; i < c_list.size(); i++) {

		if (c_list[i].ptr) {
			u32 index = this->search( this->hash_pointer(c_list[i].ptr) , nullptr);

			if (index < this->capacity) {
				// direct insert
				this->list[i] = c_list[i];

				// keep track of the biggest allocation
				if (this->list[i].size > new_biggest.size) {
					new_biggest = memory_allocation_info {
						this->list[i].ptr,
						this->list[i].size,
						i
					};
				}
			}

		}

	}

}


/*
	registry helper functions
*/

// todo: get some good hashing function later -> https://github.com/cyan4973/xxhash
u32 memory_registry::hash_pointer(void* ptr) NOEXP {

	return u32((u64)ptr % this->capacity);
}

u32 memory_registry::search(u32 start_index, void* ptr) NOEXP {

	u32 i = start_index;

	// search from start_index to end
	for (; i < this->capacity; i++) {
		if (this->list[i].ptr == ptr) return i;
	}

	// search from 0 to start_index
	i = 0;
	for (; i < start_index; i++) {
		if (this->list[i].ptr == ptr) return i;
	}

	// not found
	return this->capacity;
}



} // namesapce core end

#endif
#endif