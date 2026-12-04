/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "log.h"

#include <SDL3/SDL_time.h>

namespace dw::log {

void log(level lvl, const char* msg) {
	const char* prefix = nullptr;
	void (*func)(const char*) = nullptr;
	switch (lvl) {
		case level::trace:
			prefix = "TRACE";
			func = emscripten_console_trace;
			break;
		case level::info:
			prefix = "INFO";
			func = emscripten_console_log;
			break;
		case level::warning:
			prefix = "WARNING";
			func = emscripten_console_warn;
			break;
		case level::error:
			prefix = "ERROR";
			func = emscripten_console_error;
			break;
	}
	SDL_Time ticks;
	SDL_DateTime dateTime;
	SDL_GetCurrentTime(&ticks);
	SDL_TimeToDateTime(ticks, &dateTime, true);
	char buffer[1024 + 20];
	SDL_snprintf(
		buffer, sizeof(buffer),
		"%02d:%02d:%02d [%s] %s",
		dateTime.hour, dateTime.minute, dateTime.second,
		prefix, msg
	);
	if (func)
		func(buffer);
}

} /* namespace dw::log */
