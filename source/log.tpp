/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined DW_LOG_TPP
#define DW_LOG_TPP

#include "log.h"

#include <SDL3/SDL_stdinc.h>

#include <emscripten/console.h>

#include <utility>

namespace dw::log {

template <typename... tm_args>
void log(level lvl, const char* fmt, tm_args&&... args) {
	if constexpr (sizeof...(tm_args) == 0)
		log(lvl, fmt);
	else {
		char buffer[1024];
		SDL_snprintf(buffer, sizeof(buffer), fmt, std::forward<tm_args>(args)...);
		log(lvl, buffer);
	}
}

template <typename... tm_args>
void trace(const char* fmt, tm_args&&... args) {
	log(level::trace, fmt, std::forward<tm_args>(args)...);
}

template <typename... tm_args>
void info(const char* fmt, tm_args&&... args) {
	log(level::info, fmt, std::forward<tm_args>(args)...);
}

template <typename... tm_args>
void warning(const char* fmt, tm_args&&... args) {
	log(level::warning, fmt, std::forward<tm_args>(args)...);
}

template <typename... tm_args>
void error(const char* fmt, tm_args&&... args) {
	log(level::error, fmt, std::forward<tm_args>(args)...);
}

} /* namespace dw::log */

#endif /* DW_LOG_TPP */
