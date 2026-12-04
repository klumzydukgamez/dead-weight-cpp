/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined DW_NAME_IPP
#define DW_NAME_IPP

#include "name.h"

namespace dw {

constexpr uint64_t name::hash(const char* str) {
	if (!str || str[0] == '\0')
		return 0;
	uint64_t hash = 14695981039346656037ULL;
	while (*str != '\0') {
		hash ^= static_cast<uint64_t>(*str);
		hash *= 1099511628211ULL;
		++str;
	}
	return hash;
}

} /* namespace dw */

#endif /* DW_NAME_IPP */
