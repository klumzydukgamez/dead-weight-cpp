/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#include "name.h"

#include <cstring>

namespace dw {

name::name() {
	m_str[0] = '\0';
}

name::name(const char* str) {
	set_str(str);
}

name& name::operator=(const char* str) {
	set_str(str);
	return *this;
}

bool name::operator==(const name& other) const {
	return m_hash == other.m_hash;
}

bool name::operator!=(const name& other) const {
	return m_hash != other.m_hash;
}

bool name::operator==(const char* str) const {
	return m_hash == hash(str);
}

bool name::operator!=(const char* str) const {
	return m_hash != hash(str);
}

const char* name::get_str() const {
	return m_str;
}

void name::set_str(const char* str) {
	if (!str || str[0] == '\0') {
		m_hash = 0;
		m_str[0] = '\0';
		return;
	}
	size_t len = strlen(str);
	if (len >= s_MAX_LENGTH)
		len = s_MAX_LENGTH - 1;

	memcpy(m_str, str, len);
	m_str[len] = '\0';
	m_hash = hash(m_str);
}

uint64_t name::get_hash() const {
	return m_hash;
}

bool name::is_empty() const {
	return m_hash == 0;
}

} /* namespace dw */
