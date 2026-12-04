/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined DW_OBJECT_H
#define DW_OBJECT_H

#include "name.h"
#include "object_handle.h"
#include "object_lifetime.h"

#include <cassert>
#include <type_traits>

#define DW_MUST_BE_OBJECT(type) static_assert(std::is_base_of_v<dw::object, type>, "type must inherit from object.")

#define DW_MAKE_OBJECT(child, parent, lifetime)                 \
public:                                                         \
	using super = parent;                                       \
                                                                \
	static uint64_t get_static_type() {                         \
		static const uint64_t type = dw::name::hash(#child);    \
		return type;                                            \
	}                                                           \
	uint64_t get_type() const override {                        \
		return get_static_type();                               \
	}                                                           \
	bool is_a(uint64_t type) const override {                   \
		return type == get_static_type() || parent::is_a(type); \
	}                                                           \
	dw::object_lifetime get_default_lifetime() const override { \
		return lifetime;                                        \
	}                                                           \
                                                                \
private:                                                        \
	template <uint32_t>                                         \
	friend class dw::object_pool;

namespace dw {

template <uint32_t>
class object_pool;

class object {
public:
	object() = default;

	object(const object& other) = delete;
	object(object&& other) = delete;

	virtual ~object() = default;

	object& operator=(const object& other) = delete;
	object& operator=(object&& other) = delete;

	/* rtti and casting */
	static uint64_t get_static_type();
	virtual uint64_t get_type() const;
	virtual bool is_a(uint64_t type) const;

	/* identity */
	template <uint32_t tm_MAX_OBJECTS>
	object_pool<tm_MAX_OBJECTS> get_pool() const;

	object_handle get_handle() const;

	object_lifetime get_lifetime() const;
	virtual object_lifetime get_default_lifetime() const;

	/* attributes */
	const name& get_name() const;
	void set_name(const name& name);

	/* interface */
	virtual void on_create() {};
	virtual void on_destroy() {};

private:
	template <uint32_t>
	friend class object_pool;

	void* m_pool = nullptr;
	object_handle m_handle = {};
	object_lifetime m_lifetime = object_lifetime::frame;
	name m_name = {};
};

template <typename tm_t>
tm_t* cast(object* obj);

template <typename tm_t>
const tm_t* cast(const object* obj);

} /* namespace dw */

#if !defined DW_OBJECT_TPP
#include "object.tpp"
#endif /* DW_OBJECT_TPP */

#endif /* DW_OBJECT_H */
