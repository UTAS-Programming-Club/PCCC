#!/usr/bin/env sh
set -eu

if [ -z "${CC:-}" ]; then
	for __CC__ in "cc" "$(uname -m)-linux-"{gnu,musl}"-cc" "clang" "gcc"; do
		if command -v "$__CC__" >/dev/null 2>&1; then
			CC="$__CC__"
			break
		fi
	done
	unset __CC__
	if [ -z "${CC:-}" ]; then
		echo "Couldn't find C compiler; terminating..."
		exit 1
	fi
fi

# doing this to preserve fbuild cache, as that is the primary build script
mkdir -p "build" && rm -f build/docgen

# note: optimisations will likely not end up here, because I will forget
"$CC" -Wall -Wextra -Wpedantic      \
	-std=c23 -g -Iinclude ${CFLAGS:-} \
	src/main.c                        \
	-o build/docgen
