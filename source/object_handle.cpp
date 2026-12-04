/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "object_handle.h"

namespace dw {

object_handle::operator bool() const {
	return !is_null();
}

bool object_handle::operator!() const {
	return is_null();
}

bool object_handle::operator==(const object_handle& other) const {
	return m_index == other.m_index && m_generation == other.m_generation;
}

bool object_handle::operator!=(const object_handle& other) const {
	return !(*this == other);
}

uint32_t object_handle::get_index() const {
	return m_index;
}

uint32_t object_handle::get_generation() const {
	return m_generation;
}

bool object_handle::is_null() const {
	return m_generation == 0;
}

object_handle::object_handle(uint32_t index, uint32_t generation) {
	m_index = index;
	m_generation = generation;
}

} /* namespace dw */
