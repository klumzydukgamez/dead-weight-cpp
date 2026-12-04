/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined DW_OBJECT_TPP
#define DW_OBJECT_TPP

#include "log.h"
#include "object.h"

#include <type_traits>

namespace dw {

template <typename tm_t>
tm_t* cast(object* obj) {
	DW_MUST_BE_OBJECT(tm_t);
	if (obj && obj->is_a(tm_t::get_static_type()))
		return static_cast<tm_t*>(obj);
	log::warning("Attempt to cast unconnected object types.");
	return nullptr;
}

template <typename tm_t>
const tm_t* cast(const object* obj) {
	DW_MUST_BE_OBJECT(tm_t);
	if (obj && obj->is_a(tm_t::get_static_type()))
		return static_cast<const tm_t*>(obj);
	log::warning("Attempt to cast unconnected object types.");
	return nullptr;
}

} /* namespace dw */

#endif /* DW_OBJECT_TPP */
