#if 1
#pragma once 

#ifndef CORE_MEMORY_BLOCK_CPP
#define CORE_MEMORY_BLOCK_CPP

#include "core/logger/logger.hpp"
#include "core/locks/scope_lock/scope_lock.hpp"

#include "block.hpp"

#ifdef DEBUG
	static auto _core_memory_block_alloc_logger_ = CORE_GET_LOGGER(MEMORY_ALLOCATOR_LOGGER);
#else 
	static auto _core_memory_block_alloc_logger_ = nullptr;
#endif

#define _LOGGER_  _core_memory_block_alloc_logger_

/*
	constructor's
*/

core::memory_block::memory_block(u64 size , u16 max_allowed_allocations, subsystem_memory_tag tag_) NOEXP {

	// check size
	if (size < min_size_allowed || size > max_size_allowed ) {
		MBE002(0, size, min_size_allowed, max_size_allowed);
		return;
	}

	std::scoped_lock lc(_lock_);

	// setup variables
	_size_ = size;

#ifdef DEBUG
	_tag_ = tag_;
#endif
	
	core::allocator g_allocator;
	
	// allocate memory
	_handle_ = g_allocator.allocate(
		memory_request{ 
			.size = _size_,
			.tag  = (u8)_tag_
		}
	);
	
	if (_handle_.response( ) != allocator_response::success) {
		CORE_FATAL(CORE_LOG_CONFIG_ALL, ALLOCATOR_FAILED, BYTE_TO_STRING(size) , core::to_string(_tag_));
		return;
	}

	// setup variables
	_start_ = (byte*)_handle_.pointer();
	_end_   = _start_ + _size_;

	// create register's
	new (&_alloc_list_) memory_registry(max_allowed_allocations);
	new (&_free_list_ ) memory_registry(max_allowed_allocations);

	// make memory free to use
	_free_list_.insert( 
		memory_allocation { 
			.ptr  = _start_ ,
			.size = _size_  ,
			.tag  = memory_tag::unkown
		}
	);

	_alive_ = true;

	CORE_DEBUG(
		0, "new memory_block is created for {} usage , {} .", 
		BYTE_TO_STRING(_size_) , core::to_string(_tag_)
	);
}

/*
	destructor
*/

core::memory_block::~memory_block() NOEXP {
	
	// lock memory block
	id32 id = _lock_.wait_for_lock();

	if (_start_) {
		u32 active_memory      = _alloc_list_.get_allocations_size();
		u32 active_allocations = _alloc_list_.get_allocations_count();

	#ifdef DEBUG // detected memory leaks
		if (active_memory || active_allocations) {
			CORE_WARN(CORE_LOG_CONFIG_ALL, "{} memory-leak detected with total size of {}byte !", active_allocations, active_memory);
			DEBUG_BREAK;
		}
	#endif

		// free memory block
		core::allocator g_allocator;
		g_allocator.deallocate(_handle_);
		
		_start_ = nullptr;
		_end_   = nullptr;
	}

	_alive_ = false;

	CORE_DEBUG(
		0, "memory_block is destructed , {} usage , size {}bytes .", 
		core::to_string(_tag_), BYTE_TO_STRING(_size_)
	);

	_lock_.release(id);
}


/*

	memory_block public functions

*/


void core::memory_block::allocate(memory_request const& request, memory_handle& handle) NOEXP {

	// if the block is busy at the moment
	if (_lock_.is_locked() && !request.wait_for_memory_block){
		handle = MEMORY_HANDLE_BUSY;
		return;
	}
	
	// lock the block + wait for it
	// note: becarefull you have to unlock it manualy or you get a "death-lock"
	id32 lock_id = _lock_.wait_for_lock();

	// check if memory_block is full
	if (request.size > _size_) {
		_lock_.release(lock_id);
		
		handle = MEMORY_HANLDE_FULL;
		return;
	}

	// check if registry is full
	if (_alloc_list_.get_allocations_count() >= _alloc_list_.get_capacity()) {
		MBE001(0, _alloc_list_.get_capacity());

		_lock_.release(lock_id);
		handle = MEMORY_HANDLE_REG_FULL;
		return;
	}

	// try to find free memory in free list , "first fit"
	memory_allocation_info allocation = _free_list_.get_allocation_with_size(request.size);
	
	if (allocation.ptr) {
		// take free memory
		_free_list_.cut(allocation.index);

		// register new allocation
		handle._register_index_ = _alloc_list_.insert(allocation.ptr, request.size, (memory_tag)request.tag);

		// put back if any memory is lefted
		if (request.size < allocation.size) {
			_free_list_.insert((byte*)allocation.ptr + request.size, allocation.size - request.size, allocation.tag);
		}

		handle._ptr_ = allocation.ptr;	
		handle._response_ = allocator_response::success;

		_lock_.release(lock_id);
		return;
	}
	
	/*
		failed to find free memory for allocation because block is "too fragmeneted" or "full"
	*/ 
	_lock_.release(lock_id);
	process_free_list(); // todo[IMPORTANT]: put this in different thread --> pass it to the work_system

	handle = MEMORY_HANDLE_FRAG;
}

void core::memory_block::allocate_tow(memory_request_2 const& request, same_pair<memory_handle>& handles) NOEXP {

	// if busy + no wait
	if (_lock_.is_locked() && !request.wait_for_memory_block ) {
		handles.first  = MEMORY_HANDLE_BUSY;
		handles.second = MEMORY_HANDLE_BUSY;
		return;
	}
	
	core::atomic_scope_lock scope_lock(_lock_);

	/*
		check if active registry is full
	*/ 
	if (_alloc_list_.get_allocations_count() > (_alloc_list_.get_capacity() - 2)) {
		MBE005(0);

		handles.first  = MEMORY_HANDLE_REG_FULL;
		handles.second = MEMORY_HANDLE_REG_FULL;
		
		return;
	}

	/*
		try to allocate from free list
	*/ 
	memory_allocation_info allocation = _free_list_.get_allocation_with_size(request.size_1 + request.size_2);

	void* pointer_1 = nullptr;
	void* pointer_2 = nullptr;
	u32 reg_index_1 = -1;
	u32 reg_index_2 = -1;
	u32 reg_cap = _alloc_list_.get_capacity();

	handle_registry_2(&pointer_1, &pointer_2, allocation, request , reg_index_1, reg_index_2);

	if (reg_index_1 < reg_cap && reg_index_2 < reg_cap) {
		handles.first  = memory_handle(allocator_response::success, nullptr,pointer_1,request.tag_1, 0, reg_index_1 , request.size_1);
		handles.second = memory_handle(allocator_response::success, nullptr,pointer_2,request.tag_2, 0, reg_index_2 , request.size_2);
		return;
	}
	else {
		// if one allocation failed "roll-back"
		_alloc_list_.cut(reg_index_1);
		_alloc_list_.cut(reg_index_2);
	}

	/*
		failed to find memory to allocate because block is "too fragmeneted" or "full" .
	*/ 
	
	// todo[IMPORTANT]: put this in different thread ---> pass it to the work_system .
	// note: becareful because "scope lock" my bug here !!!
	process_free_list();

	handles.first  = MEMORY_HANDLE_FRAG;
	handles.second = MEMORY_HANDLE_FRAG;
}

// faster
// todo: put deallocation task in sepearated thread and return immediately 
bool core::memory_block::deallocate(memory_handle& handle) NOEXP {

	atomic_scope_lock scope_lock(_lock_);

	// get allocation
	memory_allocation allocation = _alloc_list_.cut(handle._ptr_ , handle._register_index_);

	// "deallocate"
	if (allocation.ptr) { 
		_free_list_.insert(allocation);

		CORE_DEBUG(
			0, "memory_block deallocate memory {} , size {} , used for {} .", 
			core::pointer_to_hex_string(allocation.ptr) , BYTE_TO_STRING(allocation.size) , 
			core::to_string(allocation.tag)
		);
	
		return true;
	}

	// otherwise failed to deallocate
	CORE_WARN_F(
		"memory_block failed to deallocate {} passed in invalid memory_handle !", 
		core::pointer_to_hex_string(handle._ptr_)
	);
	return false;
}

bool core::memory_block::is_busy() NOEXP {
	return _lock_.is_locked();
}

bool core::memory_block::is_alive() NOEXP {
	return _alive_;
}

u64 core::memory_block::total_memory() NOEXP {
	return _size_;
}

u64 core::memory_block::free_memory() NOEXP {
	core::atomic_scope_lock scope_lock(_lock_);

	return _free_list_.get_allocations_size();
}

u64 core::memory_block::allocated_memory() NOEXP {
	core::atomic_scope_lock scope_lock(_lock_);

	return _alloc_list_.get_allocations_size();
}

memory_allocation core::memory_block::get_allocation_info(memory_handle const& handle) NOEXP {

	memory_allocation info = _alloc_list_.get_allocation_info(handle._register_index_);

	if (handle._ptr_ == info.ptr) return info;
	
	CORE_WARN( CORE_LOG_CONFIG_ALL, 
		"invalid handle passed to memory_block.get_allocation_info function , handle not matching with what in registry !" , 
	);

	return memory_allocation{ };
}


void core::memory_block::get_status(block_status& obj) NOEXP {

	obj = block_status {
		_size_,
		_free_list_.get_allocations_size(),
		_alloc_list_.get_allocations_size(),
		_alloc_list_.get_allocations_count(),
		_tag_
	};

}

/*
	private helper functions
*/

INLINE void core::memory_block::handle_registry_2(
	void** ptr_1,
	void** ptr_2,
	memory_allocation_info const& allocation,
	memory_request_2 const& request,
	u32& index_1,
	u32& index_2
) NOEXP {

	if (allocation.ptr) {

		// remove from free_list
		_free_list_.remove(allocation.index);

		// "allocate" by move it to active_list 
		index_1 = _alloc_list_.insert(allocation.ptr, request.size_1, (memory_tag)request.tag_1);
		index_2 = _alloc_list_.insert((byte*)allocation.ptr + request.size_1, request.size_2, (memory_tag)request.tag_2);

		// if memory left put it back in free_list
		if ((request.size_1 + request.size_2) < allocation.size) {
			_free_list_.insert(
				(byte*)allocation.ptr + (request.size_1 + request.size_2),
				allocation.size - (request.size_1 + request.size_2),
				memory_tag::unkown
			);
		}

		*ptr_1 = allocation.ptr;
		*ptr_2 = ((byte*)allocation.ptr + request.size_1);
	}
	else {
		*ptr_1  = nullptr;
		*ptr_2  = nullptr;
		index_1 = _alloc_list_.capacity;
		index_2 = _alloc_list_.capacity;
	}

}

void core::memory_block::process_free_list() NOEXP {
	atomic_scope_lock scope_lock(_lock_);
	
	_free_list_.merge_free_areas();
}

#endif
#endif