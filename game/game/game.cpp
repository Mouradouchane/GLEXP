#pragma once 

#ifndef MAIN_GAME_CPP
#define MAIN_GAME_CPP

#include "engine/engine.hpp"
#include "game.hpp"

// load game assets and configs here
game_response game::init() NOEXP {

	engine_config cfg = {
		.target_fps   = engine::fps::_30_fps,
		.width  = 800,
		.height = 600,
		.window_mode  = window_mode::window,
		.window_title = "game - ",
	};

	if(engine::init(cfg) != engine_response::success) return game_response::failed;
	else return game_response::success;
}

// game start here
void game::run() NOEXP {
	engine_status status = engine::run();
}

// optional: save game data , etc...
game_response game::shutdown() NOEXP {
	engine::shutdown();
	return game_response::success;
}
#endif