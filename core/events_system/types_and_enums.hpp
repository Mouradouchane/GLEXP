#pragma once

#ifndef CORE_EVENT_OBJECT_HPP
#define CORE_EVENT_OBJECT_HPP

#include "core/types.hpp"

enum class event_category : u16 {
	unkown = 0,

	mouse,
	keyboard,
	game_pad,
	joystick,

	gui,
	graphics,
	physics,
	animation,
	network,

	file,
	memory,

}; // enum event-category end

struct event_info {
	u16 category;
	u16 type;
};

/*
	main event object
*/
template<typename type> struct event_t {
	u16  category;
	u16  type;
	type data;
};

#endif
