#pragma once

#ifndef CORE_EVENT_OBJECT_HPP
#define CORE_EVENT_OBJECT_HPP

#include "core/types.hpp"

enum class event_category : u16 {
	unkown = 0,

	mouse,
	keyboard,
	controller,

	window,
	gui,
	graphics,
	physics,
	animation,
	network,

	file,
	global_allocator,

}; // enum event-category end

struct event_info {
	u16 category;
	u16 type;
};

/*
	main event object
*/
template<typename type> struct event_t {
	core::event_info info;
	const type       data;
};

#endif
