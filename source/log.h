/* Copyright (c) 2026 Klumzy Duk Gamez
 * See LICENSE.md for terms. */

#if !defined DW_LOG_H
#define DW_LOG_H

namespace dw::log {

enum class level {
	trace,
	info,
	warning,
	error
};

void log(level lvl, const char* msg);

template <typename... tm_args>
void log(level lvl, const char* fmt, tm_args&&... args);

template <typename... tm_args>
void trace(const char* fmt, tm_args&&... args);

template <typename... tm_args>
void info(const char* fmt, tm_args&&... args);

template <typename... tm_args>
void warning(const char* fmt, tm_args&&... args);

template <typename... tm_args>
void error(const char* fmt, tm_args&&... args);

} /* namespace dw::log */

#if !defined DW_LOG_TPP
#include "log.tpp"
#endif /* DW_LOG_TPP */

#endif /* DW_LOG_H */
