#pragma once

#ifndef CORE_EVENT_MANAGER_HPP
#define CORE_EVENT_MANAGER_HPP

#include <unordered_map>

#include "core/macros.hpp"
#include "core/strings/string.hpp"
#include "core/memory/dynamic_allocator/dynamic_allocator.hpp"

#include "core/event_system/dispatcher/dispatcher.hpp"

#ifdef DEBUG
	CORE_GET_LOGGER_VAR(_em_hpp_logger_, EVENT_SYSTEM_LOGGER);
#else 
	static auto _em_hpp_logger_ = nullptr;
#endif

#define _LOGGER_    _em_hpp_logger_

#define CORE_EVENT_MANAGER_LISTENER_NOT_FOUND "listener id {} not found in event manager !"
#define CORE_EVENT_MANAGER_LISTENER_INVALID   "listener id=({},{}) is not valid for event_manager {} ! this could be a bug !"

enum class event_manager_category : u16 {
	unspecified_events = 0,

	mouse_events,
	keyboard_events,
	window_events,
	ui_events,
	audio_events,
	graphics_events,
	physics_events,
	collision_events,
	ai_events,
	memory_events,

#ifdef DEBUG
	dev_events,
#endif
};


struct event_manager_configs {
				core::allocator const&  allocator;
				u32                     size;
				u32                     resize;
	DEBUG_ONLY	id32                    uid;  // unique id
	DEBUG_ONLY	string const&           name;
	DEBUG_ONLY	event_manager_category  category;
};

namespace core {

class event_manager {
private: // private static configs
	static inline u32 _total_event_managers_ = 0u;
	static const  u32 _default_size_   = 32u;
	static const  u32 _default_resize_ = 32u;

	// this just to convert type T to integer-id
	template<typename T> static u32 get_type_id() {
		static const u32 id = _next_id_++;
		return id;
	}

	static inline u32 _next_id_ = 0; // note: need C++17 for inline

private: // event manager private variables
	STRING _name_;
	u32    _size_;
	u32    _resize_;
	event_manager_category _category_;
	core::allocator* _allocator_ = nullptr;

	// todo: "optimization" change from map to array for 0(1) insted of log(n) -> map.find( )
	std::unordered_map<u32, b_dispatcher*> _dispatchers_map_;

public: // event manager public function

	// constructor
	event_manager(event_manager_configs const& parameters);
		
	//destructor
	~event_manager();

	// manager public functions
	template<typename type> listener_id start_listen(core::callback<type> const& callback_function) noexcept;
	bool stop_listen(listener_id id) noexcept;

	template<typename type> void trigger_all(type const& data) noexcept;
	template<typename type> void trigger(listener_id id, type const& data) noexcept;

	template<typename type> void queue_all(type data) noexcept; 
	template<typename type> void queue(listener_id id, type const& data) noexcept;

}; 
// class event_system end


} // namespace core end


#endif