#pragma once
#ifndef ENGINE_GUI_CPP
#define ENGINE_GUI_CPP

#include "gui.hpp"

// private internal variables for gui
namespace gui {
	gui_config config; // used to control gui
	ImFont* fixed_text_font = nullptr;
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
		style.FrameRounding = 3.0f;
		style.GrabRounding = 3.0f;
	
		// config font size
		ImFontConfig config;
		config.SizePixels = float(gui::config.fixed_text_size);
		ImFont* fixed_text_font = io.Fonts->AddFontDefault(&config);
	
		// init imgui glfw
		ImGui_ImplGlfw_InitForOpenGL(obj.window , true);

		// init opengl
		ImGui_ImplOpenGL3_Init(nullptr);

		gui::is_init = true;
		return engine_response::success;
	}
	return engine_response::already_init;
}

void gui::frame_begin() NOEXP {
	// start imgui new frame
    ImGui_ImplGlfw_NewFrame();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();	
}

void gui::frame_end(bool render_using_graphics_api) NOEXP {

	// render what requested
	ImGui::Render();
	
	switch(render_using_graphics_api) {
		case true: {
			// render that to framebuffer using opengl
			int display_w, display_h;
			glfwGetFramebufferSize(gui::winobj.window, &display_w, &display_h);

			// setup view port for gui
			glViewport(0, 0, display_w, display_h);

			// render gui using graphics api
			ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
		} break;
		case false : { return; };
	}

}

void gui::fixed_text(string const& text, u16 font_size, u16 x, u16 y) NOEXP {

	ImGuiWindowFlags flags = 
						ImGuiWindowFlags_NoDecoration | 
						ImGuiWindowFlags_AlwaysAutoResize | 
						ImGuiWindowFlags_NoSavedSettings | 
						ImGuiWindowFlags_NoFocusOnAppearing | 
						ImGuiWindowFlags_NoNav | 
						ImGuiWindowFlags_NoMove |
						ImGuiWindowFlags_NoBackground | 
						ImGuiWindowFlags_NoInputs;

	ImGui::SetNextWindowPos(ImVec2(float(x) , float(y)), ImGuiCond_Always);

	if (ImGui::Begin("text_only_begin", nullptr, flags)){
		ImGui::PushFont(gui::fixed_text_font);
		ImGui::Text(text.c_str());
		ImGui::PopFont();
	}
	ImGui::End();

}

#endif