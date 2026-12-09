#pragma once

#ifndef CORE_ALLOCATOR_HANDLES_HPP
#define CORE_ALLOCATOR_HANDLES_HPP

#include "core/macros.hpp"
#include "core/types.hpp"
#include "core/pair/pair.hpp"
#include "core/memory/enums.hpp"

/*
	few handles ready to use
*/
#define MEMORY_HANDLE_BUSY     memory_handle(allocator_response::busy,          this, nullptr, (u8)memory_tag::unkown, nullptr, -1, -1)
#define MEMORY_HANDLE_REG_FULL memory_handle(allocator_response::register_full, this, nullptr, (u8)memory_tag::unkown, nullptr, -1, -1)
#define MEMORY_HANDLE_FRAG     memory_handle(allocator_response::fragmeneted,   this, nullptr, (u8)memory_tag::unkown, nullptr, -1, -1)
#define MEMORY_HANLDE_FULL     memory_handle(allocator_response::full,          this, nullptr, (u8)memory_tag::unkown, nullptr, -1, -1)

namespace core {
	DLL_API_CLASS allocator;
	DLL_API_CLASS dynamic_allocator;
	DLL_API_CLASS memory_block;
	DLL_API_CLASS memory_registry;
	DLL_API_CLASS arena_allocator;
};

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


/*
	- memory_handle used with core::dynamic_allocator to dynamically allocate memory
	- this handle can deal with reallocation and fast deallocation and query info
*/
DLL_API_CLASS memory_handle {

private:
	allocator_response       _response_       = allocator_response::full;
	u8                       _tag_            = 0;
	u8                       _block_index_    = (u8)-1;
	u64                      _register_index_ = (u64)-1;
	u64                      _size_           = 0;
	void*                    _ptr_            = nullptr;
	core::allocator*         _allocator_;     // parent allocator is here

	/*
		private constructor
		only friends can use tis constructor to craft handle
	*/
	memory_handle(
		allocator_response response_ ,  core::allocator* allocator_ , 
		void* pointer_ , u8 tag_ , u8 b_index_ , u32 reg_index_ , u64 size_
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
	INLINE allocator_response response()       NOEXP { return _response_; }
	INLINE allocator_response response() const NOEXP { return _response_; }

	// todo: check for reallocation
	INLINE void* pointer()       NOEXP { return _ptr_; } 
	INLINE void* pointer() const NOEXP { return _ptr_; }

	INLINE u8 tag()       NOEXP { return _tag_; }
	INLINE u8 tag() const NOEXP { return _tag_; }

	INLINE u64 size()       NOEXP { return _size_; }
	INLINE u64 size() const NOEXP { return _size_; }

	INLINE core::allocator* allocator()       NOEXP { return _allocator_; }
	INLINE core::allocator* allocator() const NOEXP { return _allocator_; }

private: 
	// friends who can access handle internal variables
	friend DLL_API_CLASS core::allocator;
	friend DLL_API_CLASS core::dynamic_allocator;
	friend DLL_API_CLASS core::memory_block;
	friend DLL_API_CLASS core::memory_registry;

	/*
		copying is not allowed
	*/
	memory_handle(memory_handle const& handle_to_copy) NOEXP = delete; 
	memory_handle& operator= (memory_handle const& handle_to_copy) NOEXP = delete; 

}; // class memory_handle end


#endif