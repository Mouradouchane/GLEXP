#pragma once 

#ifndef MAIN_GAME_HPP
#define MAIN_GAME_HPP

#include "core/macros.hpp"
#include "core/types.hpp"
#include "core/window/window.hpp"

enum class game_response : u8 {
	failed  = 0,
	success = 1,
};

/*
	here is all high level functions to controll and do what you want 
	with core and engine
*/
namespace game {

	game_response init()     NOEXP;
	game_response render()   NOEXP;
	void          run()      NOEXP;
	game_response shutdown() NOEXP;

	game_response render_window() NOEXP;

	game_response set_window_config() NOEXP;
	window_info   get_window_config() NOEXP;

	game_response load_configs()  NOEXP;
	game_response load_assets()   NOEXP;

};
// game namespace end


#endif // !GAME