#pragma once 

#ifndef WINDOW_HPP
#define WINDOW_HPP

#include "core/macros.hpp"
#include "core/types.hpp"
#include "core/strings/string.hpp"

#ifdef WINDOWS
	// exclude rarely-used stuff from windows
	#define WIN32_LEAN_AND_MEAN
	// windows header files
	#include <SDKDDKVer.h>
	#include <windows.h>
#endif

#define  GLFW_INCLUDE_NONE
#include "libs/glfw/glfw3.h"
#include "libs/glew/glew.h"

#include "libs/glfw/glfw3.h"

// window default macros
#define DEFAULT_WINDOW_X 0
#define DEFAULT_WINDOW_Y 0

#define DEFAULT_WINDOW_WIDTH  800
#define DEFAULT_WINDOW_HEIGHT 600

#define FPS
#define DEFAULT_FRAME_RATE 60

// window errors/warning macros
#define INVALID_WINDOW_OBJECT "window {} internal object is nullptr !"
#define FAILED_TO_CREATE_WINDOW "failed to create window '{}' interal object !"

/*
	few window types and enums
*/
struct window_position {
	u32 x;
	u32 y;
};

struct window_size {
	u32 width;
	u32 height;
};

struct window_internal_object {
	GLFWwindow* window = nullptr;
};

enum class window_mode : u8 {
	window      = 0,
	maximized   = 1,
	windowed    = 2,
	full_screen = 3
};

enum class window_resize : u8 {
	not_resizeable = 0,
	resizeable     = 1
};

struct window_info {
	string          _name_;
	window_position _position_;
	window_size     _size_;
	window_mode     _mode_;
	window_resize   _resize_;
	u32             _fps_;
};

namespace core {

/*
	class window used to create gui window
	note : using GLFW for now
*/
	
DLL_API_CLASS window {
private :
	// window variables
	GLFWwindow* _window_object_ = nullptr;

	string _name_ = "";

	window_position _position_ { 
		.x = DEFAULT_WINDOW_X,
		.y = DEFAULT_WINDOW_Y
	};

	window_size _size_ {
		.width  = DEFAULT_WINDOW_WIDTH,
		.height = DEFAULT_WINDOW_HEIGHT
	};

	window_mode   _mode_   = window_mode::window;
	window_resize _resize_ = window_resize::resizeable;

	u32 _fps_ = DEFAULT_FRAME_RATE;

public:
	// constructor's
	window() NOEXP = default;
	window(core::window const& other) NOEXP = default;
	window(core::window &&     other) NOEXP = default;

	window(string const& name, window_size size, window_position position) NOEXP;
	window(string const& name, window_size size, window_position position, window_mode mode, window_resize resize) NOEXP;
	
	// destructor
	~window() NOEXP;

	// operator's
	core::window& operator=(core::window const& other) NOEXP = default;
	core::window& operator=(core::window &&     other) NOEXP = default;
	
	// function's
	window_position  get_position() NOEXP;
	window_size      get_size()     NOEXP;
	window_mode		 get_mode()     NOEXP;
	window_resize    get_resize()   NOEXP;
 	string           get_name()     NOEXP;

	window_internal_object get_internal_object() NOEXP;
	window_internal_object get_internal_object() const NOEXP;

	void set_name(string const& new_name) NOEXP;
	void set_size(window_size new_size)   NOEXP;
	void set_position(window_position new_poisiton) NOEXP;
	void set_frame_rate(u32 new_frame_rate) NOEXP;
	void set_mode(window_mode new_mode) NOEXP;

private: // few private helper functions
	INLINE void handle_window_mode(window_mode new_mode , u32 new_fps) NOEXP;
	INLINE void init_window_flags() NOEXP;

}; // class window end


} // namespace core end


#endif