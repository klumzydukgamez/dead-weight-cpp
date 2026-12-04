/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined DW_OBJECT_POOL_H
#define DW_OBJECT_POOL_H

#include "arena.h"
#include "object.h"

namespace dw {

template <uint32_t tm_MAX_OBJECTS = 4096>
class object_pool {
public:
	object_pool(arena* const (&arenas)[DW_OBJECT_LIFETIME_COUNT]);

	object_pool(const object_pool& other) = delete;
	object_pool(object_pool&& other) = delete;

	~object_pool();

	object_pool& operator=(const object_pool& other) = delete;
	object_pool& operator=(object_pool&& other) = delete;

	template <typename tm_t = object, typename... tm_args>
	object_handle create(const name& name, tm_args&&... args);

	template <typename tm_t = object, typename... tm_args>
	object_handle create(object_lifetime lifetime, const name& name, tm_args&&... args);

	void destroy(object_handle handle);

	void flush();
	void flush(object_lifetime lifetime);

	template <typename tm_t = object>
	tm_t* get(object_handle handle);

	template <typename tm_t = object>
	const tm_t* get(object_handle handle) const;

	object_handle find(const name& name) const;

private:
	static constexpr uint32_t s_INVALID_INDEX = UINT32_MAX;

	struct t_node {
		uint32_t next = s_INVALID_INDEX;
		uint32_t prev = s_INVALID_INDEX;
	};

	uint32_t f_pop_slot();
	void f_push_slot(uint32_t index);
	void f_link_lifetime(uint32_t index, size_t lifetime);
	void f_unlink_lifetime(uint32_t index, size_t lifetime);
	void f_destroy_slot(uint32_t index);

	arena* m_arenas[DW_OBJECT_LIFETIME_COUNT] = {};

	object* m_instances[tm_MAX_OBJECTS] = {};
	uint32_t m_generations[tm_MAX_OBJECTS] = {};
	uint64_t m_hashes[tm_MAX_OBJECTS] = {};
	object_lifetime m_lifetimes[tm_MAX_OBJECTS] = {};
	uint8_t m_alive[tm_MAX_OBJECTS] = {};

	uint32_t m_nextFree[tm_MAX_OBJECTS] = {};

	t_node m_lifetimeNodes[tm_MAX_OBJECTS] = {};
	uint32_t m_lifetimeHeads[DW_OBJECT_LIFETIME_COUNT] = {};

	uint32_t m_head = s_INVALID_INDEX;
	uint32_t m_next = 0;
	uint32_t m_activeCount = 0;
};

} /* namespace dw */

#if !defined DW_OBJECT_POOL_TPP
#include "object_pool.tpp"
#endif /* DW_OBJECT_POOL_TPP */

#endif /* DW_OBJECT_POOL_H */
