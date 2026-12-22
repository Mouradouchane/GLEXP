#pragma once 

#ifndef ENGINE_ENUMS_HPP
#define ENGINE_ENUMS_HPP

#include "core/types.hpp"

enum class engine_response : u8 {
	failed  = 0,
	success = 1,
	already_init,
};

// engine run-time status
enum class engine_status : u8 {
	stoped = 0,
	paused = 1,
	loading,
	working,
	waiting,
};

#endif