#pragma once
#ifndef ENGINE_GUI_CPP
#define ENGINE_GUI_CPP

#include "gui.hpp"

// private internal variables for gui
namespace gui {
	static gui_config config;
	static bool is_init = false;
	static window_internal_object winobj;
};

// todo: add support for gui config
engine_response gui::init(window_internal_object obj) NOEXP {
	
	if (!gui::is_init) {
		
		if(obj.window) winobj = obj;
		else engine_response::failed;

		// get context
		ImFontAtlas font;
		IMGUI_CHECKVERSION();
		ImGuiContext* guicontext = ImGui::CreateContext();

		ImGuiIO& io = ImGui::GetIO(); (void)io;
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard; // Enable Keyboard Controls
		io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;  // Enable Gamepad  Controls
	
		// Setup Dear ImGui style
		ImGuiStyle& style = ImGui::GetStyle();
		ImGui::StyleColorsDark();
		// ImGui::StyleColorsLight();
		// style.FontSizeBase = 16.0f;      
		style.FrameRounding = 3.0f;
		style.GrabRounding = 3.0f;

		// init imgui glfw
		ImGui_ImplGlfw_InitForOpenGL(obj.window , true);

		// init opengl
		ImGui_ImplOpenGL3_Init(nullptr);

		gui::is_init = true;
		return engine_response::success;
	}
	return engine_response::already_init;
}

void gui::new_frame() NOEXP {
	// start imgui new frame
    ImGui_ImplGlfw_NewFrame();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();	
}

void gui::render() NOEXP {

	// render what requested
	ImGui::Render();

	// render that to framebuffer using opengl
	int display_w, display_h;
    glfwGetFramebufferSize(gui::winobj.window, &display_w, &display_h);

	// setup view port for gui
	glViewport(0, 0, display_w, display_h);

	// render gui using graphics api
	ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

#endif