#pragma once

#ifndef CORE_ALLOCATOR_HANDLES_CPP
#define CORE_ALLOCATOR_HANDLES_CPP

#include "core/logger/logger.hpp"
#include "core/memory/dynamic_allocator/dynamic_allocator.hpp"
#include "handle.hpp"

#ifdef DEBUG
	static inline auto daii_lgr = CORE_GET_LOGGER(MEMORY_ALLOCATOR_LOGGER);
#else
	static inline auto daii_lgr = nullptr;
#endif


/*
	constructor's
*/

memory_handle::memory_handle(
	allocator_response response_ , core::allocator* allocator_ , void* pointer_ , 
	u8 tag_ , u8 b_index_ , u32 reg_index_ , u64 size_
) NOEXP
	: _response_(response_), _allocator_(allocator_), _block_index_(b_index_), 
	 _register_index_(reg_index_), _ptr_(pointer_) , _tag_(tag_) , _size_(size_)
{

}

/*
	destructor
*/

memory_handle::~memory_handle() NOEXP {

	if (_ptr_) {
		_allocator_->deallocate(*this);
	}

	_ptr_ = nullptr;
}

 // move ownership
memory_handle::memory_handle(memory_handle&& handle_to_move) NOEXP {
	  
	// deallocate memory if we have
    if (_ptr_) {
       _allocator_->deallocate(*this);
    }

	// move ownership
    _response_       = handle_to_move._response_;
    _tag_            = handle_to_move._tag_;
	_block_index_    = handle_to_move._block_index_;
	_register_index_ = handle_to_move._register_index_;
    _ptr_            = handle_to_move._ptr_;
	_size_           = handle_to_move._size_;
    _allocator_      = handle_to_move._allocator_;

	// cleanup passed handle
    handle_to_move = 0;

} 

 // move ownership
memory_handle::memory_handle(memory_handle& handle_to_move) NOEXP {
		  
	// deallocate memory if we have
    if (_ptr_) {
       _allocator_->deallocate(*this);
    }

	// move ownership
    _response_       = handle_to_move._response_;
    _tag_            = handle_to_move._tag_;
	_block_index_    = handle_to_move._block_index_;
	_register_index_ = handle_to_move._register_index_;
    _ptr_            = handle_to_move._ptr_;
    _allocator_      = handle_to_move._allocator_;
	_size_           = handle_to_move._size_;

	// cleanup passed handle
    handle_to_move = 0;

} 


/*
	operator's
*/
 // move ownership
memory_handle& memory_handle::operator= (memory_handle&& handle_to_move) NOEXP {
		  
	// deallocate memory if we have
    if (_ptr_) {
       _allocator_->deallocate(*this);
    }

	// move ownership
    _response_       = handle_to_move._response_;
    _tag_            = handle_to_move._tag_;
	_block_index_    = handle_to_move._block_index_;
	_register_index_ = handle_to_move._register_index_;
    _ptr_            = handle_to_move._ptr_;
    _allocator_      = handle_to_move._allocator_;
	_size_           = handle_to_move._size_;

	// cleanup passed handle
    handle_to_move = 0;

	return *this;
}

 // move ownership
memory_handle& memory_handle::operator= (memory_handle& handle_to_move) NOEXP{
		  
	// deallocate memory if we have
    if (_ptr_) {
       _allocator_->deallocate(*this);
    }

	// move ownership
    _response_       = handle_to_move._response_;
    _tag_            = handle_to_move._tag_;
	_block_index_    = handle_to_move._block_index_;
	_register_index_ = handle_to_move._register_index_;
    _ptr_            = handle_to_move._ptr_;
    _allocator_      = handle_to_move._allocator_;
	_size_           = handle_to_move._size_;

	// cleanup passed handle
    handle_to_move = 0;

	return *this;
}

 // cleanup the handle
memory_handle& memory_handle::operator= (int) NOEXP {
	
	// deallocate
	if (_ptr_) {
		_allocator_->deallocate(*this);
	}

	// clean up
	_response_       = allocator_response::full;
	_tag_            = 0;
	_block_index_    = (u8)-1;
	_register_index_ = (u32)-1;
	_ptr_            = nullptr;
	_allocator_      = nullptr;
	_size_           = 0;

	return *this;
}

string memory_handle::strtag() NOEXP {
	allocator_type atype = _allocator_->type();
	switch (atype) {
		case allocator_type::global : { return core::to_string((subsystem_memory_tag)_tag_); } break;
		default: { return core::to_string((memory_tag)_tag_); } break;
	};
}

/*
void* memory_handle::operator -> () NOEXP {

#ifdef DEBUG
	if(_ptr_) return _ptr_;

	CORE_FATAL_HPP(
		daii_lgr,CORE_LOG_CONFIG_ALL,"memory_handle<{}>: {} attempt to access nullptr memory using 'operator ->' !" ,
		 _typename_ , core::pointer_to_hex_string(this)
	);
	CORE_WARN_HPP(daii_lgr, 0, "memory_handle<{}>: {} !", _typename_,  CORE_WARNINIG_RUNTIME_CRASH);
	return nullptr;
#else
	return _ptr_;
#endif

}

 
type& memory_handle::operator* () NOEXP {

#ifdef DEBUG
	if(_ptr_) return *_ptr_;

	CORE_FATAL_HPP(
		daii_lgr,CORE_LOG_CONFIG_ALL,"memory_handle<{}>: {} attempt to access nullptr memory using 'operator *' !" ,
		 _typename_ , core::pointer_to_hex_string(this)
	);
	CORE_WARN_HPP(daii_lgr, 0, "memory_handle<{}>: {} !", _typename_,  CORE_WARNINIG_RUNTIME_CRASH);
	return *_ptr_;
#else
	return *_ptr_;
#endif

}
*/

#endif
