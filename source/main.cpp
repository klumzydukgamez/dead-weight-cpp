/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include <emscripten/console.h>
#include <emscripten/emscripten.h>

int main(int argc, char *argv[]) {
	emscripten_console_log("Hello world");
	emscripten_force_exit(0);
	return 0;
}
