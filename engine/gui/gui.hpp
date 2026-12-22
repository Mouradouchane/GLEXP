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

namespace gui {

	engine_response init(window_internal_object obj) NOEXP;
	engine_response set_config() NOEXP;
	engine_response shutdown() NOEXP;

	void new_frame() NOEXP;
	void render() NOEXP; // render to framebuffer using graphics "api"

} // namespace gui end


// todo: add this future
struct gui_config { 
	
	gui_config(gui_config const& other) NOEXP = default;
	gui_config(gui_config &&     other) NOEXP = default;
	gui_config() NOEXP = default;

	~gui_config() NOEXP = default;

	gui_config& operator=(gui_config const& other) NOEXP = default;
	gui_config& operator=(gui_config &&     other) NOEXP = default;
};

#endif // ! ENGINE_GUI