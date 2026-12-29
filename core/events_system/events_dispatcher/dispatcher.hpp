#pragma once 

#ifndef CORE_DISPATCHER_HPP
#define CORE_DISPATCHER_HPP

#include <functional>

#include "core/macros.hpp"
#include "core/logger/logger.hpp"
#include "core/strings/string.hpp"
#include "core/memory/dynamic_allocator/dynamic_allocator.hpp"
#include "core/containers/hash_table/hash_table.hpp"

#ifdef DEBUG
	static auto _event_dispatcher_hpp_logger_ = CORE_GET_LOGGER( EVENT_SYSTEM_LOGGER );
#else 
	static auto _event_dispatcher_hpp_logger_ = nullptr;
#endif

#define _LOGGER_ _event_dispatcher_hpp_logger_

/*
	few macros for dispatcher errors/warnings 
*/
#define EVENT_DISPATCHER_INDEX_OUT_OF_RANGE "out of range index {} passed to dispatcher {} !"
#define EVENT_DISPATCHER_LISTENER_NOT_FOUND "listener {} is not found in dispatcher {} !"

/*
	callback function used to recive event data
*/
template<typename type> using callback = std::function<void(type const& event_data)>;


class b_dispatcher {
	public:
		virtual ~b_dispatcher() NOEXP = default;
		virtual bool unsubscribe(u32 index) NOEXP = NEED_IMPL;
};

template<typename type> class dispatcher : public b_dispatcher {

private:
	// array of listeners 
	core::hash_table< callback<type> > _listeners_;

public:
	// constructor's
	dispatcher() = default;
	dispatcher(u32 listeners_count, u32 resize_value , core::allocator const& allocator) NOEXP;
	
	 // destructor
	~dispatcher() NOEXP override;

	// functions
	u64  subscribe(callback<type> const& callback_function) NOEXP;
	bool unsubscribe(u64 index) NOEXP override;

	void trigger(u64 index, type const& data) NOEXP;
	void trigger_all(type const& data) NOEXP;
		
	void clear() NOEXP;

	// note/todo : maybe later --> queue(data); for multi-threading

}; // dispatcher class end

#endif 