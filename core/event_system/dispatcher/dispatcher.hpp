#pragma once 

#ifndef CORE_DISPATCHER_HPP
#define CORE_DISPATCHER_HPP

#include <functional>

#include "core/macros.hpp"
#include "core/logger/logger.hpp"
#include "core/strings/string.hpp"
#include "core/memory/dynamic_allocator/dynamic_allocator.hpp"
#include "core/containers/array/array.hpp"

#ifdef DEBUG
	static auto _event_dispatcher_hpp_logger_ = CORE_GET_LOGGER( EVENT_SYSTEM_LOGGER );
#else 
	static auto _event_dispatcher_hpp_logger_ = nullptr;
#endif

#define _LOGGER_ _event_dispatcher_hpp_logger_

/*
	few macros for dispatcher errors/warnings 
*/
#define CORE_DISPATCHER_INDEX_OUT_OF_RANGE "out of range index {} passed to dispatcher {} !"
#define CORE_LISTENER_NOT_FOUND "listener {} is not found in dispatcher {} !"

namespace core {


/*
	callback function used to recive event data
*/
template<typename type> using callback = std::function<void(type const& event_data)>;

class b_dispatcher {
	public:
		virtual ~b_dispatcher() = default;
		virtual bool unsubscribe(u32 index) = NEED_IMPL;
};

template<typename type> 
class dispatcher : public b_dispatcher {
private:
	core::array< core::callback<type> > _listeners_;

	// todo: add support for name
	DEBUG_ONLY string dispatcher_name = "unkown";

public:
	// constructor
	 dispatcher(u32 count, u32 resize_value , core::allocator* allocator);
	
	 //destructor
	~dispatcher() override;

	// functions
	u32  subscribe(core::callback<type> const& callback_function) NOEXP;
	bool unsubscribe(u32 index) NOEXP override;

	void trigger(u32 index, type const& data) NOEXP;
	void trigger_all(type const& data) NOEXP;
		
	void clear() NOEXP;

	// note/todo : maybe later --> queue(data); for multi-threading

}; // dispatcher class end


} // core namespace end


#endif 