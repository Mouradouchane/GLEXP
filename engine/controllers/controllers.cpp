#if 0
#pragma once
#ifndef ENGINE_CONTROLLERS_CPP
#define ENGINE_CONTROLLERS_CPP

#include "core/containers/array/array_impl.hpp"
#include "controllers_enums.hpp"
#include "controllers.hpp"

#define FUNCTIONALITY_COUNT 64

namespace controls {

	struct map_object {
		functionality function_id; 
		keyboard_keys keyboard_key; gamepad_keys gamepad_key; joystick_keys joystick_key; 
	};
	
	// private internal variables
	static bool is_init = false;

	// list of all functionality mapped to thier buttons and controls for : keyboard , gamepad , etc ...
	static core::array<map_object> functions_map;
	static control_device device = control_device::mouse_and_keyboard;

	// private internal functions
	static void inputs_handler(GLFWwindow* window, int key, int scancode, int action, int mods) NOEXP;
	INLINE void handle_mouse_and_keyboard(GLFWwindow* window, int key, int scancode, int action, int mods) NOEXP;
	INLINE void handle_gamepad(GLFWwindow* window, int key, int scancode, int action, int mods) NOEXP;
	INLINE void handle_joystick(GLFWwindow* window, int key, int scancode, int action, int mods) NOEXP;

	static void load_default_controls() NOEXP;
}

bool controls::init() NOEXP {
	
	if (controls::is_init) {
		// create array for functionality maps
		new (&controls::functions_map) core::array<map_object>(FUNCTIONALITY_COUNT, subsystem_memory_tag::events_system);

		// todo: load from config file
		if (controls::load_controls("")) {

		}
		else controls::load_default_controls();

		return true;
	}
	
	return false;
}

// set functionality keys to default in case we failed to load them from file
static void controls::load_default_controls() NOEXP {

	controls::functions_map[(u16)functionality::full_screen_mode] = { functionality::full_screen_mode, keyboard_keys::f12 };
}

// todo:
bool controls::load_controls(string const& file_path) NOEXP{
	return false;
}

// todo:
bool controls::save_controls(string const& file_path) NOEXP{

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
keyboard_keys controls::get_keyboard_key_for(functionality id) NOEXP{
	return functions_map[(u16)id].keyboard_key;
}

// todo:
joystick_keys controls::get_joystick_key_for(functionality id) NOEXP{
	return functions_map[(u16)id].joystick_key;
}

// todo:
gamepad_keys controls::get_gamepad_key_for(functionality id) NOEXP{
	return functions_map[(u16)id].gamepad_key;
}

// todo:
void controls::give_control_to(control_device device_) NOEXP {
	controls::device = device_;
}


// todo:
control_device controls::who_is_taking_control() NOEXP {
	return controls::device;
}


/*
	private internal function's
*/

void controls::inputs_handler(GLFWwindow* window, int key, int scancode, int action, int mods) NOEXP {

	switch (controls::device) {

		case control_device::mouse_and_keyboard : { 
			controls::handle_mouse_and_keyboard(window,key,scancode,action,mods); 
			return;
		} break;

		case control_device::gamepad  : {
			controls::handle_gamepad(window,key,scancode,action,mods); 
			return;
		} break;

		case control_device::joystick : { 
			controls::handle_joystick(window,key,scancode,action,mods); 
			return;
		} break;

	}

}

// todo:
INLINE void controls::handle_mouse_and_keyboard(GLFWwindow* window, int key, int scancode, int action, int mods) NOEXP {
	
	if (action == GLFW_PRESS) {

		switch(key) {
			case GLFW_KEY_F1 : { gui::config.enable_debug_info = !gui::config.enable_debug_info; } break;
		}

	}

}

// todo:
INLINE void controls::handle_gamepad(GLFWwindow* window, int key, int scancode, int action, int mods) NOEXP {

}

// todo:
INLINE void controls::handle_joystick(GLFWwindow* window, int key, int scancode, int action, int mods) NOEXP {

}

#endif // !ENGINE_CONTROLLERS
#endif // !ENGINE_CONTROLLERS
