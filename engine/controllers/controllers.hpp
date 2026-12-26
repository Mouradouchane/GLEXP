#pragma once
#ifndef ENGINE_CONTROLLERS_HPP
#define ENGINE_CONTROLLERS_HPP

#include "core/macros.hpp"
#include "core/types.hpp"

// look in controllers_enum.hpp for more details
enum class keyboard_keys  : u16;
enum class keyboard_mods  : u16;
enum class mouse_keys     : u16;
enum class joystick_keys  : u16;
enum class gamepad_keys   : u16;
enum class functionality  : u16;
enum class control_device : u8;


/*
	namespace controls for mananging functionality and the devices who have control over functionality ,
	like : keyboard and mouse , gamepad , etc...
*/
namespace controls {

	bool init() NOEXP;

	bool load_controls(string const& file_path) NOEXP;
	bool save_controls(string const& file_path) NOEXP;

	bool set_key(functionality id, keyboard_keys new_key_value) NOEXP;
	bool set_key(functionality id, joystick_keys new_joy_value) NOEXP;
	bool set_key(functionality id, gamepad_keys  new_pad_value) NOEXP;

	keyboard_keys get_keyboard_key_for(functionality id) NOEXP;
	joystick_keys get_joystick_key_for(functionality id) NOEXP;
	gamepad_keys  get_gamepad_key_for (functionality id) NOEXP;

	void           give_control_to(control_device device) NOEXP;
	control_device who_is_taking_control( ) NOEXP;

} // namespace controls end


#endif // !ENGINE_CONTROLLERS
