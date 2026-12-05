#include "cpp/feature_detection.h"

#include <string.h>

#define offset(num) { slice += num; len -= num; }
#define slice_ends_with(str, expected_len) (len == expected_len && strncmp(slice, str, expected_len) == 0)

bool cpp_has_builtin(const char *slice, size_t len) {
	if (strncmp(slice, "__builtin_", 10) == 0) {
		offset(10);
		if (strncmp(slice, "va_", 3) == 0) {
			offset(3);
			return slice_ends_with("arg", 3) || slice_ends_with("end", 3) ||
						 slice_ends_with("copy", 4) || slice_ends_with("list", 4) ||
						 slice_ends_with("start", 5);
		}
		if (slice_ends_with("inff", 4)) {
			return true;
		}
		if (slice_ends_with("LINE", 4)) {
			return true;
		}
		if (strncmp(slice, "FUNC", 4) == 0) {
			offset(4);
			return slice_ends_with("SIG", 3) || slice_ends_with("TION", 4);
		}
		if (strncmp(slice, "FILE", 4) == 0) {
			offset(4);
			return len == 0 || slice_ends_with("_NAME", 5);
		}
		if (slice_ends_with("typeck", 6)) {
			return true;
		}
		if (strncmp(slice, "huge_val", 8) == 0) {
			offset(8);
			return len == 0 || (len == 1 && (*slice == 'f' || *slice == 'l'));
		}
		if (slice_ends_with("offsetof", 8)) {
			return true;
		}
		return false;
	}
	return false;
}
