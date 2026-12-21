#pragma once 

#ifndef ENGINE_CPP
#define ENGINE_CPP

#include "core/logger/logger.hpp"
#include "core/window/window.hpp"

#include "engine.hpp"

#ifdef DEBUG
	static auto _engine_logger_cpp_ = CORE_GET_LOGGER(ENGINE_LOGGER);
#else
	static auto _engine_logger_cpp_ = nullptr;
#endif

#define _LOGGER_ _engine_logger_cpp_ 
#define MS

/*
	engine private variables
*/
namespace engine {
	static engine_config config{};
	static core::window window{};
	static bool is_init = false;
	static bool running = false;
}

// few private function's
static engine_response init_glew();

/*
	engine function's
*/ 
DLL_API engine_response engine::init(engine_config const& config_) NOEXP {
	
	if (! engine::is_init) {
		core::logger::init("engine", core::logger::verbosity_level::debug);

		// set config's
		engine::config = config_;
		
		// init glfw
		if ( !glfwInit() ) return engine_response::failed;

		// config glfw for opengl 3.3
		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
				
		// create window
		new (&engine::window) core::window(
			config_.window_title,
			window_size{ .width = config_.width , .height = config_.height },
			window_position{32,32},
			config_.window_mode,
			config_.window_resize
		);

		// get context for window 
		GLFWwindow* window_ = engine::window.get_internal_object().window;

		if(window_) glfwMakeContextCurrent(window_);
		else return engine_response::failed;

		// init glew
		if(init_glew() != engine_response::success) return engine_response::failed;

		// get graphics api info
		engine::config.graphics_api_info = string((const char*)glGetString(GL_VERSION));

		engine::is_init = true;
		return engine_response::success;
	}
	
	return engine_response::already_init;
}

// todo: load engine configs from .ini file
engine_response engine::init(string const& config_file_path) NOEXP {
	CORE_FATAL(CORE_LOG_CONFIG_ALL,CORE_TODO);
	return engine_response::failed;
}

DLL_API engine_status engine::run() NOEXP {
	// todo: add time api in core library
	std::chrono::milliseconds sleep_time(15 MS);
	
	window_internal_object winobj = engine::window.get_internal_object();
	GLFWwindow* window_ = winobj.window;

	if(window_) engine::running = true;

	/*
		ENGINE MAIN LOOP
	*/
	while (engine::running) {
		// process events
		glfwPollEvents();

		// rendering
		// GL_CHECK(glClear(GL_COLOR_BUFFER_BIT));


		glfwSwapBuffers(window_);

		if(glfwWindowShouldClose(window_)) engine::running = false;

		// fps controll
		// TODO: make it calculated instead of hard-coded 15ms
		std::this_thread::sleep_for(sleep_time);
	}

	return engine_status::stoped;
}


// todo: save what need to save
DLL_API engine_response engine::shutdown() NOEXP {

	return engine_response::success;
}

/*
	engine private functions
*/

static engine_response init_glew() {

	GLenum ginit = glewInit();
	if (GLEW_OK != ginit) return engine_response::failed;
	else {
		glClearColor(0, 0, 0, 1.0f); 
		return engine_response::success; 
	}
}
#endif