#pragma once

#ifndef CORE_EVENT_SYSTEM_HPP
#define CORE_EVENT_SYSTEM_HPP

#include "core/macros.hpp"
#include "core/strings/string.hpp"
#include "core/memory/dynamic_allocator/dynamic_allocator.hpp"

#include "core/events_system/events_dispatcher/dispatcher.hpp"

#define CORE_EVENT_MANAGER_LISTENER_NOT_FOUND "listener id {} not found in event system !"
#define CORE_EVENT_MANAGER_LISTENER_INVALID   "listener id=({},{}) is not valid for event_system {} ! this could be a bug !"

enum class listen_to : u32 {
	unspecified_events = 0,

	mouse_events = 1,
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
	debug_events,
#endif

	// todo: in future
	// gamepad_events, 
	// joystick_events,
	
	count
}; 
// enum listen_to end

/*
	event's objects
*/
struct event_t;
struct keyboard_event;
struct gamepad_event;
struct mouse_event_;
struct gui_event;

// id for event listener
struct listener_id {
	// todo: add check for matching signature before you stop_listen
	listen_to category  = listen_to::unspecified_events;
	u32       index     = (u32)-1;
	u32       signature = 0;

	listener_id& operator=(int) NOEXP {
		this->category  = listen_to::unspecified_events;
		this->index     = (u32)-1;
		this->signature = 0;
	}
};

/*
	event_system: - used to communicate between engine component/subsystem's .
	              - you can trigger immediate event or you can queue them .
*/
DLL_API_CLASS event_system {
private: 

	DEBUG_ONLY string _name_;
	core::array< b_dispatcher* > _dispatchers_;

	// not allowed constructor's & operator's
	event_system(event_system &&     other) NOEXP = delete;
	event_system(event_system const& other) NOEXP = delete;
	event_system& operator=(event_system &&     other) NOEXP = delete;
	event_system& operator=(event_system const& other) NOEXP = delete;
	
public: // event system public function

	/*
		constructor's
	*/ 
	event_system() NOEXP = default;
	event_system(string const& name, core::allocator const& allocator_) NOEXP;
		
	/*
		destructor
	*/
	~event_system() NOEXP;

	/*
		public functions
	*/
	bool stop_listen(listener_id const& id) NOEXP;

	listener_id start_listen(callback<keyboard_event> const& callback_function) NOEXP;
	listener_id start_listen(callback<gamepad_event>  const& callback_function) NOEXP;
	listener_id start_listen(callback<mouse_event_>   const& callback_function) NOEXP;
	listener_id start_listen(callback<gui_event>      const& callback_function) NOEXP;
	
	void trigger_event(keyboard_event const& event_object) NOEXP;
	void trigger_event(gamepad_event  const& event_object) NOEXP;
	void trigger_event(mouse_event_   const& event_object) NOEXP;
	void trigger_event(gui_event      const& event_object) NOEXP;
	
	/*
		todo: have double queues, while current queue begin processed the other one start reciving , 
		      just like swap buffers .
	*/
	void queue_event(keyboard_event event_object) NOEXP;
	void queue_event(gamepad_event  event_object) NOEXP;
	void queue_event(mouse_event_   event_object) NOEXP;
	void queue_event(gui_event      event_object) NOEXP;

	// process all queued events
	void flush() NOEXP;

};
// class event_mananger end



#endif