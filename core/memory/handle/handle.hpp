#pragma once

#ifndef CORE_ALLOCATOR_HANDLES_HPP
#define CORE_ALLOCATOR_HANDLES_HPP

#include "core/macros.hpp"
#include "core/types.hpp"
#include "core/pair/pair.hpp"
#include "core/memory/memory_enums.hpp"

/*
	few handles ready to use
*/
#define MEMORY_HANDLE_BUSY     memory_handle(allocator_response::busy,-1,-1,nullptr,memory_tag::unkown,nullptr)
#define MEMORY_HANDLE_REG_FULL memory_handle(allocator_response::register_full,-1,-1,nullptr,memory_tag::unkown,nullptr)
#define MEMORY_HANDLE_FRAG     memory_handle(allocator_response::fragmeneted,-1,-1,nullptr,memory_tag::unkown,nullptr)
#define MEMORY_HANLDE_FULL     memory_handle(allocator_response::full,-1,-1,nullptr,memory_tag::unkown,nullptr)


namespace core {
	DLL_API_CLASS dynamic_allocator;
	DLL_API_CLASS memory_block;
	DLL_API_CLASS memory_registry;
};

// used to request memory from dynamic_allocator
struct memory_request;
struct memory_request_2;

enum class allocator_type : u8 {
	global = 0,
	dynamic,
	arena,
	pool
};

struct allocator_description {
	allocator_type type;
	void* allocator;
};

/*
	- memory_handle used with core::dynamic_allocator to dynamically allocate memory
	- this handle can deal with reallocation and fast deallocation and query info
*/
DLL_API_CLASS memory_handle {

private:
	allocator_response       _response_       = allocator_response::full;
	memory_tag               _tag_            = memory_tag::unkown;
	u8                       _block_index_    = (u8)-1;
	u32                      _register_index_ = (u32)-1;
	void*                    _ptr_            = nullptr;
	core::dynamic_allocator* _allocator_      = nullptr; // parent memory allocator for this handle

	/*
		private constructor
		only friends can use tis constructor to craft handle
	*/
	memory_handle(
		allocator_response response_ , u8 b_index_ , u32 reg_index_ , void* pointer_ , 
		memory_tag tag_ , core::dynamic_allocator* allocator_
	) NOEXP;

public:
	/*
		constructor's
	*/ 
	memory_handle() NOEXP = default;
	memory_handle(memory_handle &&  handle_to_move) NOEXP; // move ownership
	memory_handle(memory_handle &   handle_to_move) NOEXP; // move ownership

	/*
		operator's
	*/
	memory_handle& operator= (memory_handle &&  handle_to_move) NOEXP; // move ownership
	memory_handle& operator= (memory_handle &   handle_to_move) NOEXP; // move ownership
	memory_handle& operator= (int) NOEXP; // cleanup the handle

	// destructor
	~memory_handle() NOEXP;

	/*
		function's
	*/ 
	INLINE void* pointer() NOEXP { return _ptr_; } // todo: check for reallocation
	INLINE void* pointer() const NOEXP { return _ptr_; } // todo: check for reallocation
	INLINE allocator_response       response() NOEXP { return _response_; }
	INLINE allocator_response       response() const NOEXP { return _response_; }
	INLINE memory_tag               tag() NOEXP { return _tag_; }
	INLINE memory_tag               tag() const NOEXP { return _tag_; }
	INLINE core::dynamic_allocator* allocator() NOEXP { return _allocator_; }
	INLINE core::dynamic_allocator* allocator() const NOEXP { return _allocator_; }

private: 
	// friends who can access handle internal variables
	friend DLL_API_CLASS core::dynamic_allocator;
	friend DLL_API_CLASS core::memory_block;
	friend DLL_API_CLASS core::memory_registry;

	/*
		copying is not allowed
	*/
	memory_handle(memory_handle const& handle_to_copy) NOEXP = delete; 
	memory_handle& operator= (memory_handle const& handle_to_copy) NOEXP = delete; 

}; // class memory_handle end


// used to request memory from dynamic_allocator
struct memory_request {
	           u64        size = 0;
	           u64        alignement = 0;
	DEBUG_ONLY memory_tag tag = memory_tag::unkown;
	           u8         block_index = 0;
	           bool       wait_for_memory_block = false;
	           bool       try_other_memory_blocks = true;
};

// used to request memory from dynamic_allocator
struct memory_request_2 {
	           u64        size_1 = 0;
	           u64        size_2 = 0;
	           u64        alignement_1 = 0;
	           u64        alignement_2 = 0;
	DEBUG_ONLY memory_tag tag_1 = memory_tag::unkown;
	DEBUG_ONLY memory_tag tag_2 = memory_tag::unkown;
	           u8         block_index = 0;
	           bool       wait_for_memory_block = false;
	           bool       try_other_memory_blocks = true;
};

#endif