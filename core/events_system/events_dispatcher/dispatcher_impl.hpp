#pragma once 

#ifndef CORE_DISPATCHER_IMPL_HPP
#define CORE_DISPATCHER_IMPL_HPP

#include "dispatcher.hpp"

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
dispatcher<type>::dispatcher(u32 count, u32 resize_value, core::allocator* allocator) {

	new (&this->_listeners_) core::array< callback<type> >(count, resize_value, *allocator);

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
u32 dispatcher<type>::subscribe(callback<type> const& callback_function) NOEXP {
	if (_push_ctr_ < _listeners_.capacity()) {
		this->_listeners_[_push_ctr_] = callback_function;
		_push_ctr_ += 1;
		
		return _push_ctr_;
	}
	else return _listeners_.capacity();
}


template<typename type> 
bool dispatcher<type>::unsubscribe(u32 index) NOEXP {

	if (index >= this->_listeners_.capacity()) {
	#ifdef DEBUG
		CORE_ERROR_F(CORE_DISPATCHER_INDEX_OUT_OF_RANGE , index, this->dispatcher_name);
	#endif
		return false;
	}

	this->_listeners_[index] = nullptr;
	return true;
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
void dispatcher<type>::trigger(u32 index, type const& data) NOEXP {
	
	if (index >= _listeners_.size()) {
		CORE_ERROR_D(CORE_DISPATCHER_INDEX_OUT_OF_RANGE, index , this->dispatcher_name);
		return;
	}

	if (this->_listeners_[index]) {
		this->_listeners_[index](data);
		return;
	}
	
	CORE_WARN_F(CORE_LISTENER_NOT_FOUND, index , this->dispatcher_name);
}

template<typename type> 
void dispatcher<type>::clear() NOEXP {
	this->_listeners_.clear();
	CORE_DEBUG_D("all listeners in dispatcher {} is deleted !" , this->dispatcher_name);
}


#endif