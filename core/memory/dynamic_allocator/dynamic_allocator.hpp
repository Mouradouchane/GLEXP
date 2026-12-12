#pragma once 

#ifndef CORE_DYNAMIC_MEMORY_ALLOCATOR_HPP
#define CORE_DYNAMIC_MEMORY_ALLOCATOR_HPP

#include "core/macros.hpp"
#include "core/types.hpp"
#include "core/locks/atomic_types.hpp"

#include "core/memory/global_allocator/global_allocator.hpp"
#include "core/memory/dynamic_allocator/block/block.hpp"

#include "core/containers/array/array.hpp"
#include "core/strings/string.hpp"

namespace core {

/*
	- dynamic_allocator handle dynamic memory allocation with different size's like new/malloc .
	- note: this allocator run on limited memory budget , if run's out of memory you get "nullptr" or "crash" .
	- note: designed to be capable of multi-threaded allocations !

	- how it's work ?
		- the allocator loops through free_blocks list and lock for avalible block ,
		  then "locks" that block to performe the allocation .
		- by having multiple blocks we can handle multiple allocations at the sametime without much blocking .
*/
DLL_API_CLASS dynamic_allocator : public core::allocator {
private:

#ifdef DEBUG
	DEBUG_ONLY subsystem_memory_tag _tag_;
	DEBUG_ONLY string _name_;

	// used for "debugging purposes" to keep track of memory usage
	DEBUG_ONLY atomic_u64 _sections_[MAX_MEMORY_TAGS] = { 0u };
#endif

	core::array<memory_block> _blocks_; 

	u64        _memory_budget_    = 0; // total memory
	atomic_u64 _allocated_memory_ = 0; // used  memory

	u64 _block_size_   = min_budget_allowed; // note: not right if blocks have different size's
	u8  _blocks_count_ = 0;

public:
	// public config variables
	static const u8  max_memory_blocks_allowed = 255;
	static const u64 min_budget_allowed =    4 KB;
	static const u64 max_budget_allowed = 4096 MB;
		
	// constructor's
	dynamic_allocator(string const& name, const u64 blocks_size , const u8 blocks_count, const u16 max_allocations_per_block, const subsystem_memory_tag tag) NOEXP;
	dynamic_allocator(string const& name, core::array<block_description> blocks_description, const subsystem_memory_tag tag) NOEXP;

	// destructor
	~dynamic_allocator() NOEXP;


	/*
		dynamic_allocator public functions
	*/
	memory_handle allocate(u64 size, memory_tag tag, u8 block_index, bool wait_for_block = false , bool try_other_memory_blocks = true) NOEXP;
	memory_handle allocate(u64 size, u64 alignement, memory_tag tag, u8 block_index, bool wait_for_block = false, bool try_other_memory_blocks = true) NOEXP;
	memory_handle allocate(memory_request const& request) NOEXP override;
	
	// 2 allocations in one request
	same_pair<memory_handle> allocate_tow( memory_request_2 const& tow_requests ) NOEXP override; 
		
	void deallocate(memory_handle& handle) NOEXP override;
		
	// retrun few info about a memory block
	block_status memory_block_status(u8 block_index) NOEXP; 
	u32          blocks_count() NOEXP;

	u64 total_memory() NOEXP; // size of all blocks "memory budget"
	u64 free_memory()  NOEXP; // free memory in all blocks
	u64 allocated_memory()  NOEXP; // for all sections
	u64 allocated_memory(memory_tag section_memory_tag) NOEXP; // for specific section
	u64 peak_memory_usage() NOEXP;
	
	allocator_type type() NOEXP override { return allocator_type::dynamic; }

	DEBUG_ONLY string const& name() NOEXP;
	DEBUG_ONLY subsystem_memory_tag tag() NOEXP;

private: // helper functions

	// not allowed contructor's
	dynamic_allocator() = delete;
	dynamic_allocator(dynamic_allocator &&     other) = delete;
	dynamic_allocator(dynamic_allocator const& other) = delete;

	// not allowed operator's
	dynamic_allocator& operator = (const dynamic_allocator &&     other) = delete;
	dynamic_allocator& operator = (const dynamic_allocator const& other) = delete;

};
// class dynamic_allocator end


} // namesapce core end


#endif