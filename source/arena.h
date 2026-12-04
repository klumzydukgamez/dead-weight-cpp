/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined DW_ARENA_H
#define DW_ARENA_H

#include <cstdint>
#include <cstddef>

#define DW_MEGABYTES_TO_BYTES(mb) mb * 1024 * 1024

namespace dw {

class arena {
public:
	arena(void* buffer, size_t capacity);

	arena(const arena&) = delete;
	arena(arena&&) = delete;

	~arena() = default;

	arena& operator=(const arena&) = delete;
	arena& operator=(arena&&) = delete;

	void* allocate(size_t size, size_t alignment = 16);

	template <typename tm_t>
	void* allocate(size_t size = sizeof(tm_t), size_t alignment = alignof(tm_t));

	void reset();

	size_t get_usage() const;
	size_t get_capacity() const;

private:
	uint8_t* m_buffer = nullptr;
	size_t m_capacity = 0;
	size_t m_offset = 0;
};

template <size_t tm_capacity>
class fixed_arena : public arena {
public:
	fixed_arena() : arena(m_storage, tm_capacity) {}

private:
	alignas(16) uint8_t m_storage[tm_capacity];
};

} /* namespace dw */

#if !defined DW_ARENA_TPP
#include "arena.tpp"
#endif /* DW_ARENA_TPP */

#endif /* DW_ARENA_H */
