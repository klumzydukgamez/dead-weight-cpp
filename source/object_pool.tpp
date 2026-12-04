/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined DW_OBJECT_POOL_TPP
#define DW_OBJECT_POOL_TPP

#include "object_pool.h"

namespace dw {

template <uint32_t tm_MAX_OBJECTS>
object_pool<tm_MAX_OBJECTS>::object_pool(arena* const (&arenas)[DW_OBJECT_LIFETIME_COUNT]) {
	for (size_t i = 0; i < DW_OBJECT_LIFETIME_COUNT; i++) {
		assert(arenas[i] != nullptr && "Arena pointer cannot be null.");
		m_arenas[i] = arenas[i];
		m_lifetimeHeads[i] = s_INVALID_INDEX;
	}
}

template <uint32_t tm_MAX_OBJECTS>
object_pool<tm_MAX_OBJECTS>::~object_pool() {
	flush();
}

template <uint32_t tm_MAX_OBJECTS>
template <typename tm_t, typename... tm_args>
object_handle object_pool<tm_MAX_OBJECTS>::create(const name& name, tm_args&&... args) {
	DW_MUST_BE_OBJECT(tm_t);
	return create<tm_t>(tm_t::s_DEFAULT_LIFETIME, name, std::forward<tm_args>(args)...);
}

template <uint32_t tm_MAX_OBJECTS>
template <typename tm_t, typename... tm_args>
object_handle object_pool<tm_MAX_OBJECTS>::create(object_lifetime lifetime, const name& name, tm_args&&... args) {
	DW_MUST_BE_OBJECT(tm_t);

	const size_t lifetimeIndex = static_cast<size_t>(lifetime);
	if (lifetimeIndex >= DW_OBJECT_LIFETIME_COUNT) {
		/* invalid lifetime */
		return {};
	}

	if (name.is_empty()) {
		/* empty name */
		return {};
	}

	const uint32_t slot = f_pop_slot();
	if (slot == s_INVALID_INDEX) {
		/* no free slots */
		return {};
	}

	void* mem = m_arenas[lifetimeIndex]->allocate<tm_t>();
	if (!mem) {
		/* failed to allocate memory */
		f_push_slot(slot);
		return {};
	}

	auto* instance = new (mem) tm_t(std::forward<tm_args>(args)...);

	m_instances[slot] = instance;

	uint32_t& generation = m_generations[slot];
	if (generation == 0)
		generation = 1;

	m_hashes[slot] = name.get_hash();
	m_lifetimes[slot] = lifetime;
	m_alive[slot] = 1;

	f_link_lifetime(slot, lifetimeIndex);

	const object_handle handle = {slot, generation};
	instance->m_pool = this;
	instance->m_handle = handle;
	instance->m_lifetime = lifetime;
	instance->set_name(name);

	m_activeCount++;

	instance->on_create();

	return handle;
}

template <uint32_t tm_MAX_OBJECTS>
void object_pool<tm_MAX_OBJECTS>::destroy(object_handle handle) {
	if (!handle || handle.m_index >= m_next) {
		/* invalid handle */
		return;
	}

	const uint32_t index = handle.m_index;
	if (!m_alive[index] || (m_generations[index] != handle.m_generation)) {
		/* dead handle */
		return;
	}

	f_unlink_lifetime(index, static_cast<size_t>(m_lifetimes[index]));
	f_destroy_slot(index);
}

template <uint32_t tm_MAX_OBJECTS>
void object_pool<tm_MAX_OBJECTS>::flush() {
	for (uint32_t i = 0; i < m_next; i++) {
		if (m_alive[i]) {
			f_destroy_slot(i);
		}
	}

	for (size_t i = 0; i < DW_OBJECT_LIFETIME_COUNT; i++) {
		m_lifetimeHeads[i] = s_INVALID_INDEX;
		m_arenas[i]->reset();
	}
}

template <uint32_t tm_MAX_OBJECTS>
void object_pool<tm_MAX_OBJECTS>::flush(object_lifetime lifetime) {
	const size_t lifetimeIndex = static_cast<size_t>(lifetime);
	if (lifetimeIndex >= DW_OBJECT_LIFETIME_COUNT) {
		/* invalid lifetime */
		return;
	}

	uint32_t current = m_lifetimeHeads[lifetimeIndex];
	while (current != s_INVALID_INDEX) {
		const uint32_t next = m_lifetimeNodes[current].next;
		m_lifetimeNodes[current] = {s_INVALID_INDEX, s_INVALID_INDEX};
		f_destroy_slot(current);
		current = next;
	}

	m_lifetimeHeads[lifetimeIndex] = s_INVALID_INDEX;
	m_arenas[lifetimeIndex]->reset();
}

template <uint32_t tm_MAX_OBJECTS>
template <typename tm_t>
tm_t* object_pool<tm_MAX_OBJECTS>::get(object_handle handle) {
	DW_MUST_BE_OBJECT(tm_t);

	if (!handle || handle.m_index >= m_next) {
		/* invalid handle */
		return nullptr;
	}

	const uint32_t index = handle.m_index;
	if (!m_alive[index] || (m_generations[index] != handle.m_generation)) {
		/* dead handle */
		return nullptr;
	}

	if constexpr (std::is_same_v<tm_t, object>)
		return m_instances[index];
	else
		return cast<tm_t>(m_instances[index]);
}

template <uint32_t tm_MAX_OBJECTS>
template <typename tm_t>
const tm_t* object_pool<tm_MAX_OBJECTS>::get(object_handle handle) const {
	DW_MUST_BE_OBJECT(tm_t);

	if (!handle || handle.m_index >= m_next) {
		/* invalid handle */
		return nullptr;
	}

	const uint32_t index = handle.m_index;
	if (!m_alive[index] || (m_generations[index] != handle.m_generation)) {
		/* dead handle */
		return nullptr;
	}

	if constexpr (std::is_same_v<tm_t, object>)
		return m_instances[index];
	else
		return cast<tm_t>(m_instances[index]);
}

template <uint32_t tm_MAX_OBJECTS>
object_handle object_pool<tm_MAX_OBJECTS>::find(const name& name) const {
	if (name.is_empty()) {
		/* empty name */
		return {};
	}

	const uint64_t hash = name.get_hash();

	for (uint32_t i = 0; i < m_next; i++) {
		if (m_hashes[i] == hash && m_alive[i]) {
			if (m_instances[i]->get_name() == name) {
				return object_handle(i, m_generations[i]);
			}
		}
	}

	/* failed to find */
	return {};
}

template <uint32_t tm_MAX_OBJECTS>
uint32_t object_pool<tm_MAX_OBJECTS>::f_pop_slot() {
	if (m_head != s_INVALID_INDEX) {
		const uint32_t index = m_head;
		m_head = m_nextFree[index];
		m_nextFree[index] = s_INVALID_INDEX;
		return index;
	}
	if (m_next < tm_MAX_OBJECTS)
		return m_next++;
	return s_INVALID_INDEX;
}

template <uint32_t tm_MAX_OBJECTS>
void object_pool<tm_MAX_OBJECTS>::f_push_slot(uint32_t index) {
	m_nextFree[index] = m_head;
	m_head = index;
}

template <uint32_t tm_MAX_OBJECTS>
void object_pool<tm_MAX_OBJECTS>::f_link_lifetime(uint32_t index, size_t lifetime) {
	const uint32_t head = m_lifetimeHeads[lifetime];
	m_lifetimeNodes[index].prev = s_INVALID_INDEX;
	m_lifetimeNodes[index].next = head;
	if (head != s_INVALID_INDEX)
		m_lifetimeNodes[head].prev = index;
	m_lifetimeHeads[lifetime] = index;
}

template <uint32_t tm_MAX_OBJECTS>
void object_pool<tm_MAX_OBJECTS>::f_unlink_lifetime(uint32_t index, size_t lifetime) {
	const t_node node = m_lifetimeNodes[index];

	if (node.prev != s_INVALID_INDEX)
		m_lifetimeNodes[node.prev].next = node.next;
	else
		m_lifetimeHeads[lifetime] = node.next;

	if (node.next != s_INVALID_INDEX)
		m_lifetimeNodes[node.next].prev = node.prev;

	m_lifetimeNodes[index] = {s_INVALID_INDEX, s_INVALID_INDEX};
}

template <uint32_t tm_MAX_OBJECTS>
void object_pool<tm_MAX_OBJECTS>::f_destroy_slot(uint32_t index) {
	object* obj = m_instances[index];

	m_instances[index] = nullptr;

	uint32_t& generation = m_generations[index];
	generation++;
	if (generation == 0)
		generation = 1;

	m_hashes[index] = 0;
	m_alive[index] = 0;

	m_activeCount--;
	f_push_slot(index);

	obj->on_destroy();
	obj->~object();
}

} /* namespace dw */

#endif /* DW_OBJECT_POOL_TPP */
