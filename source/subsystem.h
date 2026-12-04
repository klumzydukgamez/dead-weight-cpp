/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined DW_SUBSYSTEM_H
#define DW_SUBSYSTEM_H

#include "object.h"

#include <SDL3/SDL_events.h>

#define DW_MAKE_SUBSYSTEM(name, ...)

namespace dw {

class engine;

class subsystem : public object {
	DW_MAKE_OBJECT(subsystem, object, object_lifetime::instance)

public:
	virtual void on_init() {};
	virtual void on_cleanup() {};
};

} /* namespace dw */

#endif /* DW_SUBSYSTEM_H */
