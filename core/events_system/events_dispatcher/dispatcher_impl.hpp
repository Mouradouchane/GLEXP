#pragma once 

#ifndef CORE_DISPATCHER_IMPL_HPP
#define CORE_DISPATCHER_IMPL_HPP

#include "core/hashing/hashing.hpp"
#include "dispatcher.hpp"
#include "core/containers/hash_table/hash_table_impl.hpp"

#ifdef DEBUG
	static auto _event_dispatcher_hpp_logger_ = CORE_GET_LOGGER( EVENT_SYSTEM_LOGGER );
#else 
	static auto _event_dispatcher_hpp_logger_ = nullptr;
#endif

// todo: move to hpp logs
#define _LOGGER_ _event_dispatcher_hpp_logger_

/*
	 dispatcher implementation
*/

// constructor 
template<typename type> 
dispatcher<type>::dispatcher(u32 count, u32 resize_value, core::allocator const& allocator) {

	/*
			core::allocator const& allocator_ , memory_tag tag , u32 table_size , u32 resize_value ,
		u64 (*hashing_function)(type const& data , u64 table_length)
	*/
	new (&this->_listeners_) core::hash_table< callback<type> >(
		&allocator, memory_tag::event, count, resize_value, core::hash_t<type>
	);

	CORE_DEBUG_D("dispatcher constructed <{}>",typeid(type).name());
}

// destructor
template<typename type> 
dispatcher<type>::~dispatcher() NOEXP {

	CORE_DEBUG_D("dispatcher destructed <{}>", typeid(type).name());
}

/*
	====== dispatcher public functions ======
*/ 

template<typename type>
u64 dispatcher<type>::subscribe(callback<type> const& callback_function) NOEXP {
	return (u64)_listeners_.insert(callback_function);
}


template<typename type> 
bool dispatcher<type>::unsubscribe(u64 index) NOEXP {

	if (this->_listeners_.remove(index)) {
		return true;
	}
	
	#ifdef DEBUG
		CORE_ERROR_F(CORE_DISPATCHER_INDEX_OUT_OF_RANGE , index, this->dispatcher_name);
	#endif
	return false;
}

// call all listeners 
template<typename type> 
void dispatcher<type>::trigger_all(type const& data) NOEXP {

	for (u32 i = 0; i < this->_listeners_.size(); i++ ) {
		if (this->_listeners_[i]) {
			this->_listeners_[i](data);
		}
	}

	CORE_DEBUG_D_D("all listeners for <{}> in {} triggered !" , typeid(type).name() , (void*)this);
}

// call specific listener
template<typename type> 
void dispatcher<type>::trigger(u64 index, type const& data) NOEXP {
	
	if ( _listeners_.[index].second && _listeners_.[index] != _listeners_.end() ) {
		this->_listeners_[index](data);
		return;
	}

	CORE_ERROR_D(CORE_DISPATCHER_INDEX_OUT_OF_RANGE, index , "no_dispatcher_name");

}

template<typename type> 
void dispatcher<type>::clear() NOEXP {
	this->_listeners_.clear();
	CORE_DEBUG_D("all listeners in dispatcher {} is deleted !" , this->dispatcher_name);
}


#endif