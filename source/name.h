/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined DW_NAME_H
#define DW_NAME_H

#include <cstdint>
#include <cstddef>

namespace dw {

class name {
public:
	name();
	name(const char* str);

	name(const name& other) = default;
	name(name&& other) = default;

	~name() = default;

	name& operator=(const name& other) = default;
	name& operator=(name&& other) = default;
	name& operator=(const char* str);

	bool operator==(const name& other) const;
	bool operator!=(const name& other) const;
	bool operator==(const char* str) const;
	bool operator!=(const char* str) const;

	static constexpr uint64_t hash(const char* str);

	const char* get_str() const;
	void set_str(const char* str);

	uint64_t get_hash() const;

	bool is_empty() const;

private:
	static constexpr size_t s_MAX_LENGTH = 32;
	uint64_t m_hash = 0;
	char m_str[s_MAX_LENGTH];
};

} /* namespace dw */

#if !defined DW_NAME_IPP
#include "name.ipp"
#endif /* DW_NAME_IPP */

#endif /* DW_NAME_H */
