#pragma once

#ifndef CORE_EVENT_SYSTEM_HPP
#define CORE_EVENT_SYSTEM_HPP

#include "core/macros.hpp"
#include "core/strings/string.hpp"
#include "core/memory/dynamic_allocator/dynamic_allocator.hpp"

#include "core/events_system/events_dispatcher/dispatcher.hpp"

#define CORE_EVENT_MANAGER_LISTENER_NOT_FOUND "listener id {} not found in event system !"
#define CORE_EVENT_MANAGER_LISTENER_INVALID   "listener id=({},{}) is not valid for event_system {} ! this could be a bug !"

enum class event_manager_type : u16 {
	unspecified = 0,

	mouse_events,
	keyboard_events,
	memory_events,
	gui_events,
	graphics_events,
	physics_events,
	collision_events,
	ai_events,
	audio_events,

#ifdef DEBUG
	dev_events,
#endif

	// todo: in future
	// gamepad_events, 
	// joystick_events,
};


struct event_manager_configs {
	const core::allocator&  allocator;
	u32                     size;
	u32                     resize;
	id32                    uid;
	const string&           name;
	event_manager_type      category;
};

namespace core {

class event_system {

private: // event system private variables
	STRING _name_;
	u32    _size_;
	u32    _resize_;
	event_manager_type _category_;
	core::allocator* _allocator_ = nullptr;

	core::array< pair<u32, b_dispatcher*> > _dispatchers_map_;

public: // event system public function

	/*
		constructor's
	*/ 
	event_system() NOEXP = default;
	event_system(
		string const& mananger_name, core::allocator const& memory_allocator, 
		event_manager_type mananger_types, u32 dispatchers_count
	) NOEXP;
		
	/*
		destructor
	*/
	~event_system() NOEXP;

	/*
		manager public functions
	*/
	template<typename type> listener_id start_listen(callback<type> const& callback_function) NOEXP;
	bool stop_listen(listener_id id) NOEXP;

	template<typename type> void trigger_all(type const& data) NOEXP;
	template<typename type> void trigger(listener_id id, type const& data) NOEXP;

	template<typename type> void queue_all(type data) NOEXP; 
	template<typename type> void queue(listener_id id, type const& data) NOEXP;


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

};
// class event_mananger end

} 
// namespace core end


#endif