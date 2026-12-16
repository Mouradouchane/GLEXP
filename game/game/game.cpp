#pragma once 

#ifndef MAIN_GAME_CPP
#define MAIN_GAME_CPP

#include "game.hpp"

// private namespace for game internal variables
namespace {
	core::window _window_;
	bool         _running_;
};


game_response game::init() NOEXP {
	// todo: load config from file 

	// create window
#ifdef DEBUG
	new (&_window_) core::window("game prototype v0" , {800,600} , {10,10} , window_mode::window,window_resize::not_resizeable);
#else
	// todo: construct window based on loaded config
	CORE_CRASH();
#endif


}

void game::run() NOEXP {
	_running_ = true;

	while (game::running) {


	}

}

game_response game::shutdown() NOEXP {
	// todo: save data into files + clean-up memory
}
#endif