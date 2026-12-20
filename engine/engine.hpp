#pragma once 

#ifndef ENGINE_HPP
#define ENGINE_HPP

#include "core/macros.hpp"
#include "core/types.hpp"
#include "core/window/window.hpp"
#include "core/strings/string.hpp"

/*
	few macros for errors and warnings for engine
*/
#define ENGINE_INIT_FAILED   "engine failed to init because of {} ."
#define ENGINE_RUNTIME_CRASH "engine run-time crash because of {} ."
#define ENGINE_ALREADY_INIT  "engine is already initilized and ready to use !"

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

struct engine_config;

namespace engine {

	enum class fps : u16 {
		_max_fps = 1000,
		_30_fps  = 30,
		_60_fps  = 60,
		_120_fps = 120,
		_144_fps = 144,
	};

	/*
		engine function's
	*/ 
	DLL_API engine_response init(engine_config const& config) NOEXP;
	DLL_API engine_response init(string const& config_file_path) NOEXP;

	DLL_API engine_status run() NOEXP;

	DLL_API engine_response shutdown() NOEXP;

} // namespace engine end


struct engine_config {
	engine::fps   target_fps;
	bool          enable_vsync;
	bool          enable_aspect_ratio;
	u16           width;
	u16           height;
	window_mode   window_mode;
	window_resize window_resize;
	string        window_title;
	string        graphics_api_info;
	f64           camera_max_speed;
	f64           camera_min_speed;
	u64           memory_budget;
};

#endif