/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "log.h"
#include "video_subsystem.h"

#include <SDL3/SDL_init.h>

namespace dw {

void video_subsystem::on_init() {
	if (!SDL_InitSubSystem(SDL_INIT_VIDEO)) {
		log::error("Failed to initialize SDL video: %s.", SDL_GetError());
	}

	if (!SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3)) {
		log::error("Failed to set SDL GL major version: %s.", SDL_GetError());
	}
	if (!SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0)) {
		log::error("Failed to set SDL GL minor version: %s.", SDL_GetError());
	}
	if (!SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES)) {
		log::error("Failed to set SDL GL profile: %s.", SDL_GetError());
	}
	if (!SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1)) {
		log::error("Failed to set SDL GL double buffer: %s.", SDL_GetError());
	}

	m_window = SDL_CreateWindow(
		"dead-weight",
		640, 360,
		SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
	);
	if (!m_window) {
		log::error("Failed to create SDL window: %s.", SDL_GetError());
	}

	m_glContext = SDL_GL_CreateContext(m_window);
	if (!m_glContext) {
		log::error("Failed to create SDL GL context: %s.", SDL_GetError());
	}

	log::info("Initialized video subsystem.");
}

void video_subsystem::on_cleanup() {
	if (m_glContext)
		SDL_GL_DestroyContext(m_glContext);

	if (m_window)
		SDL_DestroyWindow(m_window);

	SDL_QuitSubSystem(SDL_INIT_VIDEO);

	log::info("Cleaned up video subsystem.");
}

void video_subsystem::swap_buffers() const {
	if (!SDL_GL_SwapWindow(m_window)) {
		log::warning("Failed to swap SDL GL window buffers.");
	}
}

} /* namespace dw */
