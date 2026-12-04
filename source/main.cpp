/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include <emscripten/console.h>
#include <emscripten/emscripten.h>

#include "object.h"
#include "object_pool.h"

#include <stdio.h>
#include <new>

class test_object : public dw::object {
	DW_MAKE_OBJECT(test_object, dw::object, dw::object_lifetime::frame);

public:
	int a = 2;
};

struct state {
	dw::fixed_arena<1 * 1024 * 1024> frameArena;
	dw::fixed_arena<1 * 1024 * 1024> multiFrameArena;
	dw::fixed_arena<1 * 1024 * 1024> levelArena;
	dw::fixed_arena<1 * 1024 * 1024> instanceArena;
	dw::fixed_arena<1 * 1024 * 1024> diskArena;
	dw::object_pool<> objects{{&frameArena, &multiFrameArena, &levelArena, &instanceArena, &diskArena}};
};

int main(int argc, char* argv[]) {
	void* mem = malloc(sizeof(state));
	if (!mem) {
		emscripten_force_exit(1);
		return 1;
	}

	state* st = new (mem) state();

	dw::object_handle testHandle = st->objects.create<test_object>("test-obj");
	test_object* testObj = st->objects.get<test_object>(testHandle);

	char buf[256];
	snprintf(buf, sizeof(buf), "%d", testObj->a);
	emscripten_console_log(buf);

	st->objects.flush(dw::object_lifetime::frame);

	testObj = st->objects.get<test_object>(testHandle);
	snprintf(buf, sizeof(buf), "%d", testObj->a);
	emscripten_console_log(buf);

	st->~state();
	free(st);

	emscripten_force_exit(0);
	return 0;
}
