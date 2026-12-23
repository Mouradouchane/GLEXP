#pragma once
#ifndef ENGINE_GUI_HPP
#define ENGINE_GUI_HPP

#include "core/macros.hpp"
#include "core/types.hpp"
#include "core/window/window.hpp"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "engine/engine_enums.hpp"

struct gui_config;

enum class gui_flags : u64 {
	none = 0,
};

namespace gui {
	extern gui_config config; // used to control gui

	engine_response init(window_internal_object obj) NOEXP;
	engine_response set_config(gui_config new_config) NOEXP;
	engine_response shutdown() NOEXP;

	// frame 
	void frame_begin() NOEXP;
	void frame_end(bool render_using_graphics_api) NOEXP; // can render to framebuffer using graphics "api"

	// to group gui elements
	void begin(string const& title , void* p_open , u64 flags) NOEXP;
	void end() NOEXP;

	// gui elements
	void fixed_text(string const& text , u16 font_size, u16 x = 0, u16 y = 0) NOEXP;

} // namespace gui end


// todo: add this future
struct gui_config { 
	bool  enable_debug_info = false;
	float fixed_text_size   = 18.0f;

	gui_config(gui_config const& other) NOEXP = default;
	gui_config(gui_config &&     other) NOEXP = default;
	gui_config() NOEXP = default;

	~gui_config() NOEXP = default;

	gui_config& operator=(gui_config const& other) NOEXP = default;
	gui_config& operator=(gui_config &&     other) NOEXP = default;
};

#endif // ! ENGINE_GUI