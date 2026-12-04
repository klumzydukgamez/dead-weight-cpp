/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined DW_OBJECT_LIFETIME_H
#define DW_OBJECT_LIFETIME_H

#define DW_OBJECT_LIFETIME_COUNT static_cast<size_t>(dw::object_lifetime::count)

namespace dw {

enum class object_lifetime {
	frame = 0,
	multi_frame = 1,
	level = 2,
	instance = 3,
	count = 4
};

} /* namespace dw */

#endif /* DW_OBJECT_LIFETIME_H */
