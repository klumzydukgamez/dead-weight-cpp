/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "log.h"
#include "arena.h"

namespace dw {

arena::arena(void* buffer, size_t capacity) {
	m_buffer = static_cast<uint8_t*>(buffer);
	m_capacity = capacity;
}

void* arena::allocate(size_t size, size_t alignment) {
	if (!m_buffer) {
		log::warning("Arena not supplied memory.");
		return nullptr;
	}
	uintptr_t base = reinterpret_cast<uintptr_t>(m_buffer);
	uintptr_t current = base + m_offset;
	uintptr_t aligned = (current + (alignment - 1)) & ~(alignment - 1);
	size_t padding = aligned - current;
	if (m_offset + padding + size > m_capacity) {
		log::error("Arena out of memory.");
		return nullptr;
	}
	m_offset += padding + size;
	log::trace("Allocated memory from arena with size and alignment: %lu, %lu.", size, alignment);
	return reinterpret_cast<void*>(aligned);
}

void arena::reset() {
	m_offset = 0;
}

size_t arena::get_usage() const {
	return m_offset;
}

size_t arena::get_capacity() const {
	return m_capacity;
}

} /* namespace dw */
