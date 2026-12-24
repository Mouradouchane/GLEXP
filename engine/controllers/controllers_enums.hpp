#pragma once
#ifndef ENGINE_CONTROLLERS_ENUM_HPP
#define ENGINE_CONTROLLERS_ENUM_HPP

#include "libs/glfw/glfw3.h"

#include "core/macros.hpp"
#include "core/types.hpp"

/*
	keyboard key values
*/
enum class keyboard_keys: u16 {
	// words keys 
	space         = GLFW_KEY_SPACE      ,
	apostrophe    = GLFW_KEY_APOSTROPHE ,
	comma         = GLFW_KEY_COMMA      ,
	minus         = GLFW_KEY_MINUS      ,
	period        = GLFW_KEY_PERIOD     ,
	slash         = GLFW_KEY_SLASH      ,
	key_0         = GLFW_KEY_0 ,
	key_1         = GLFW_KEY_1 ,
	key_2         = GLFW_KEY_2 ,
	key_3         = GLFW_KEY_3 ,
	key_4         = GLFW_KEY_4 ,
	key_5         = GLFW_KEY_5 ,
	key_6         = GLFW_KEY_6 ,
	key_7         = GLFW_KEY_7 ,
	key_8         = GLFW_KEY_8 ,
	key_9         = GLFW_KEY_9 ,
	semi_colon    = GLFW_KEY_SEMICOLON ,
	equal         = GLFW_KEY_EQUAL ,
	a             = GLFW_KEY_A,
	b             = GLFW_KEY_B,
	c             = GLFW_KEY_C,
	d             = GLFW_KEY_D,
	e             = GLFW_KEY_E,
	f             = GLFW_KEY_F,
	g             = GLFW_KEY_G,
	h             = GLFW_KEY_H,
	i             = GLFW_KEY_I,
	j             = GLFW_KEY_J,
	k             = GLFW_KEY_K,
	l             = GLFW_KEY_L,
	m             = GLFW_KEY_M,
	n             = GLFW_KEY_N,
	o             = GLFW_KEY_O,
	p             = GLFW_KEY_P,
	q             = GLFW_KEY_Q,
	r             = GLFW_KEY_R,
	s             = GLFW_KEY_S,
	t             = GLFW_KEY_T,
	u             = GLFW_KEY_U,
	v             = GLFW_KEY_V,
	w             = GLFW_KEY_W,
	x             = GLFW_KEY_X,
	y             = GLFW_KEY_Y,
	z             = GLFW_KEY_Z,
	left_bracket  = GLFW_KEY_LEFT_BRACKET  ,
	back_slash    = GLFW_KEY_BACKSLASH     ,
	right_bracket = GLFW_KEY_RIGHT_BRACKET ,
	grave_accent  = GLFW_KEY_GRAVE_ACCENT  ,
	world_1       = GLFW_KEY_WORLD_1       ,
	world_2       = GLFW_KEY_WORLD_2       ,

	// function keys
	escape       = GLFW_KEY_ESCAPE       ,  
	enter        = GLFW_KEY_ENTER        ,  
	tab          = GLFW_KEY_TAB          ,  
	backspace    = GLFW_KEY_BACKSPACE    ,  
	insert       = GLFW_KEY_INSERT       ,  
	delete_      = GLFW_KEY_DELETE       ,  
	right        = GLFW_KEY_RIGHT        ,  
	left         = GLFW_KEY_LEFT         ,  
	down         = GLFW_KEY_DOWN         ,  
	up           = GLFW_KEY_UP           ,  
	page_up      = GLFW_KEY_PAGE_UP      ,  
	page_down    = GLFW_KEY_PAGE_DOWN    ,  
	home         = GLFW_KEY_HOME         ,  
	end          = GLFW_KEY_END          ,  
	caps_lock    = GLFW_KEY_CAPS_LOCK    ,  
	scroll_lock  = GLFW_KEY_SCROLL_LOCK  ,  
	num_lock     = GLFW_KEY_NUM_LOCK     ,  
	print_screen = GLFW_KEY_PRINT_SCREEN ,  
	pause        = GLFW_KEY_PAUSE        ,  

	// f keys
	f1  = GLFW_KEY_F1,
	f2  = GLFW_KEY_F2,
	f3  = GLFW_KEY_F3,
	f4  = GLFW_KEY_F4,
	f5  = GLFW_KEY_F5,
	f6  = GLFW_KEY_F6,
	f7  = GLFW_KEY_F7,
	f8  = GLFW_KEY_F8,
	f9  = GLFW_KEY_F9,
	f10 = GLFW_KEY_F10,
	f11 = GLFW_KEY_F11,
	f12 = GLFW_KEY_F12,
	f13 = GLFW_KEY_F13,
	f14 = GLFW_KEY_F14,
	f15 = GLFW_KEY_F15,
	f16 = GLFW_KEY_F16,
	f17 = GLFW_KEY_F17,
	f18 = GLFW_KEY_F18,
	f19 = GLFW_KEY_F19,
	f20 = GLFW_KEY_F20,
	f21 = GLFW_KEY_F21,
	f22 = GLFW_KEY_F22,
	f23 = GLFW_KEY_F23,
	f24 = GLFW_KEY_F24,
	f25 = GLFW_KEY_F25,

	// number keys
	numpad_0 = GLFW_KEY_KP_0,
	numpad_1 = GLFW_KEY_KP_1,
	numpad_2 = GLFW_KEY_KP_2,
	numpad_3 = GLFW_KEY_KP_3,
	numpad_4 = GLFW_KEY_KP_4,
	numpad_5 = GLFW_KEY_KP_5,
	numpad_6 = GLFW_KEY_KP_6,
	numpad_7 = GLFW_KEY_KP_7,
	numpad_8 = GLFW_KEY_KP_8,
	numpad_9 = GLFW_KEY_KP_9,

	// special keys
	decimal        = GLFW_KEY_KP_DECIMAL    ,
	divide         = GLFW_KEY_KP_DIVIDE     ,
	multiply       = GLFW_KEY_KP_MULTIPLY   ,
	subtract       = GLFW_KEY_KP_SUBTRACT   ,
	add            = GLFW_KEY_KP_ADD        ,
	enter          = GLFW_KEY_KP_ENTER      ,
	equal          = GLFW_KEY_KP_EQUAL      ,
	left_shift     = GLFW_KEY_LEFT_SHIFT    ,
	left_control   = GLFW_KEY_LEFT_CONTROL  ,
	left_alt       = GLFW_KEY_LEFT_ALT      ,
	left_super     = GLFW_KEY_LEFT_SUPER    ,
	right_shift    = GLFW_KEY_RIGHT_SHIFT   ,
	right_control  = GLFW_KEY_RIGHT_CONTROL ,
	right_alt      = GLFW_KEY_RIGHT_ALT     ,
	right_super    = GLFW_KEY_RIGHT_SUPER   ,
	menu           = GLFW_KEY_MENU          ,

}; // enum keyboard_keys end

/*
	keyboard mods for combos
	note: used to detected if keys pressed with one of the special keys 
*/
enum class keyboard_mods : u16 {
	shift     = GLFW_MOD_SHIFT,
	control   = GLFW_MOD_CONTROL,
	alt       = GLFW_MOD_ALT,
	super     = GLFW_MOD_SUPER, // "win key"
	caps_lock = GLFW_MOD_CAPS_LOCK,
	num_lock  = GLFW_MOD_NUM_LOCK,
};

/*
	mouse buttons
	todo: add mouse support
*/
enum class mouse_keys: u16 {
	button_1 = GLFW_MOUSE_BUTTON_1,         
	button_2 = GLFW_MOUSE_BUTTON_2,         
	button_3 = GLFW_MOUSE_BUTTON_3,         
	button_4 = GLFW_MOUSE_BUTTON_4,         
	button_5 = GLFW_MOUSE_BUTTON_5,         
	button_6 = GLFW_MOUSE_BUTTON_6,         
	button_7 = GLFW_MOUSE_BUTTON_7,         
	button_8 = GLFW_MOUSE_BUTTON_8,      
	last     = GLFW_MOUSE_BUTTON_8,      
	left     = GLFW_MOUSE_BUTTON_LEFT,
	right    = GLFW_MOUSE_BUTTON_RIGHT,
	center   = GLFW_MOUSE_BUTTON_MIDDLE,
};


// todo: add support for joystick
enum class joystick_keys: u16 {
	key_1    = GLFW_JOYSTICK_1    ,         
	key_2    = GLFW_JOYSTICK_2    ,         
	key_3    = GLFW_JOYSTICK_3    ,         
	key_4    = GLFW_JOYSTICK_4    ,         
	key_5    = GLFW_JOYSTICK_5    ,         
	key_6    = GLFW_JOYSTICK_6    ,         
	key_7    = GLFW_JOYSTICK_7    ,         
	key_8    = GLFW_JOYSTICK_8    ,         
	key_9    = GLFW_JOYSTICK_9    ,         
	key_10   = GLFW_JOYSTICK_10   ,         
	key_11   = GLFW_JOYSTICK_11   ,         
	key_12   = GLFW_JOYSTICK_12   ,         
	key_13   = GLFW_JOYSTICK_13   ,         
	key_14   = GLFW_JOYSTICK_14   ,         
	key_15   = GLFW_JOYSTICK_15   ,         
	key_16   = GLFW_JOYSTICK_16   ,         
	key_last = GLFW_JOYSTICK_LAST ,
};


/*
	gamepad/controller
	todo: add support for gamepad/controller
*/
enum class gamepad_keys: u16 {
	a                  = GLFW_GAMEPAD_BUTTON_A            ,
	b                  = GLFW_GAMEPAD_BUTTON_B            ,
	x                  = GLFW_GAMEPAD_BUTTON_X            ,
	y                  = GLFW_GAMEPAD_BUTTON_Y            ,
	left_bumper        = GLFW_GAMEPAD_BUTTON_LEFT_BUMPER  ,
	right_bumper       = GLFW_GAMEPAD_BUTTON_RIGHT_BUMPER ,
	back               = GLFW_GAMEPAD_BUTTON_BACK         ,
	start              = GLFW_GAMEPAD_BUTTON_START        ,
	guide              = GLFW_GAMEPAD_BUTTON_GUIDE        ,
	left_thumb         = GLFW_GAMEPAD_BUTTON_LEFT_THUMB   ,
	right_thumb        = GLFW_GAMEPAD_BUTTON_RIGHT_THUMB  ,
	dpad_up            = GLFW_GAMEPAD_BUTTON_DPAD_UP      ,
	dpad_right         = GLFW_GAMEPAD_BUTTON_DPAD_RIGHT   ,
	dpad_down          = GLFW_GAMEPAD_BUTTON_DPAD_DOWN    ,
	dpad_left          = GLFW_GAMEPAD_BUTTON_DPAD_LEFT    ,
	last               = GLFW_GAMEPAD_BUTTON_LAST         ,
	cross              = GLFW_GAMEPAD_BUTTON_CROSS        ,    
	circle             = GLFW_GAMEPAD_BUTTON_CIRCLE       ,    
	square             = GLFW_GAMEPAD_BUTTON_SQUARE       ,    
	triangle           = GLFW_GAMEPAD_BUTTON_TRIANGLE     ,
	axis_left_x        = GLFW_GAMEPAD_AXIS_LEFT_X         ,
	axis_left_y        = GLFW_GAMEPAD_AXIS_LEFT_Y         ,
	axis_right_x       = GLFW_GAMEPAD_AXIS_RIGHT_X        ,
	axis_right_y       = GLFW_GAMEPAD_AXIS_RIGHT_Y        ,
	axis_left_trigger  = GLFW_GAMEPAD_AXIS_LEFT_TRIGGER   ,
	axis_right_trigger = GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER  ,
	axis_last          = GLFW_GAMEPAD_AXIS_LAST           ,
};

/*
	used to choose wich device to have control
*/
enum class control_device : u8 {
	mouse_and_keyboard = 0,
	gamepad            = 1, 
	joystick           = 2,
};


/*
	functionality we have in our core/engine ,
	you can add your own functionality :)
*/
enum class functionality : u16 {
	// view mode
	window_mode = 0,
	maximized_mode,
	windowed_mode,	
	full_screen_mode,
	
	// debug & info
	help,
	logs,
	performance,
	
	pause,

	// movement
	move_forward,
	move_backward,
	move_left,
	move_right,
	move_up,
	move_down,

}; // enum functionallity end


#endif