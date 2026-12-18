#ifndef DEBUG_H
#define DEBUG_H

// This should be private! Nothing should make it out of here.

#include <stdarg.h>
#include <stdio.h>

static inline void dbg_print(const char *const fmt, ...) {
#ifdef DEBUG
	va_list args;
	va_start(args);

	vprintf(fmt, args);

	va_end(args);
#endif
}

#endif
