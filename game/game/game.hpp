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

	// load game assets and configs here
	game_response init()     NOEXP; 

	// game start here
	void          run()      NOEXP;

	// optional: save game data , etc...
	game_response shutdown() NOEXP;

	game_response load_config() NOEXP;
	game_response load_asset()  NOEXP;

};
// game namespace end


#endif // !GAME