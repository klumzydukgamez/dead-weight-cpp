/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "object.h"

namespace dw {

uint64_t object::get_static_type() {
	static const uint64_t type = name::hash("object");
	return type;
}

uint64_t object::get_type() const {
	return get_static_type();
}

bool object::is_a(uint64_t type) const {
	return type == get_static_type();
}

object_handle object::get_handle() const {
	return m_handle;
}

object_lifetime object::get_lifetime() const {
	return m_lifetime;
}

object_lifetime object::get_default_lifetime() const {
	return object_lifetime::frame;
}

const name& object::get_name() const {
	return m_name;
}

void object::set_name(const name& name) {
	m_name = name;
}

} /* namespace dw */
