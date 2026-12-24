#pragma once
#ifndef ENGINE_CONTROLLERS_CPP
#define ENGINE_CONTROLLERS_CPP

#include "core/containers/array/array_impl.hpp"
#include "controllers_enums.hpp"
#include "controllers.hpp"

#define FUNCTIONALITY_COUNT 64

namespace controls {
	// private internal variables
	static bool is_init = false;
	static control_device device = control_device::mouse_and_keyboard;

	static core::array<keyboard_keys> func_keyboard;
	static core::array<joystick_keys> func_joystick;
	static core::array<gamepad_keys>  func_gamepad;

	// private internal functions
	static void inputs_handler(GLFWwindow* window, int key, int scancode, int action, int mods) NOEXP;
}

bool controls::init() NOEXP {
	
	if (controls::is_init) {
		// setup functionality arrays
		new (&controls::func_keyboard) core::array<keyboard_keys>(FUNCTIONALITY_COUNT,subsystem_memory_tag::events_system);
		new (&controls::func_joystick) core::array<joystick_keys>(FUNCTIONALITY_COUNT,subsystem_memory_tag::events_system);
		new (&controls::func_gamepad)  core::array<gamepad_keys >(FUNCTIONALITY_COUNT,subsystem_memory_tag::events_system);

		// todo: load from config file


		return true;
	}
	
	return false;
}

// todo:
bool controls::load_keys(string const& file_path) NOEXP{
}

// todo:
bool controls::save_keys(string const& file_path) NOEXP{

}

// todo:
bool controls::set_key(functionality id, keyboard_keys new_key_value) NOEXP{

}


// todo:
bool controls::set_key(functionality id, joystick_keys new_joy_value) NOEXP{

}

// todo:
bool controls::set_key(functionality id, gamepad_keys  new_pad_value) NOEXP{

}

// todo:
void controls::get_key(functionality id, keyboard_keys* pointer) NOEXP{

}

// todo:
void controls::get_key(functionality id, joystick_keys* pointer) NOEXP{

}

// todo:
void controls::get_key(functionality id, gamepad_keys*  pointer) NOEXP{

}

// todo:
void controls::give_control_to(control_device device) NOEXP {

}


// todo:
control_device controls::get_current_device_in_control() NOEXP {
	
}


/*
	private internal function's
*/

void controls::inputs_handler(GLFWwindow* window, int key, int scancode, int action, int mods) NOEXP {
	// todo:

}

#endif // !ENGINE_CONTROLLERS
