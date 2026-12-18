#include "args.h"

/* TODO: see if this can be cleaned up, kinda ugly */

#if defined __hasinclude
#	if __has_include (<sysexits.h>)
		#include <sysexits.h>
		const int arg_fail = EX_USAGE;
#	else
		const int arg_fail = 64;
#	endif
#else
		const int arg_fail = 64;
#endif

/* doesn't need to be a macro */
#define ENFORCE_SINGULAR(arg) do {                      \
	if (arg[2] != '\0')                                   \
	{                                                     \
		fprintf(stderr, "invalid argument: got %s\n", arg); \
		return arg_fail;                                    \
	}                                                     \
} while (0)

#include <stdio.h>
#include <inttypes.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>

#include "debug.h"
#include "config.h"

t_args args = {
	.defines = nullptr,
	.n_defines = 0,
	.__alloc_define_size = 1,
	.process_only = false,
	.pool_level = 1,
};

int parse_args(const int argv,
							 const char *const argc[const static argv + 1]) {

	for (int offset = 1; offset < argv; offset++) {
		if (argc[offset][0] != '-') {
			fprintf(stderr, "invalid argument: got %s\n", argc[offset]);
			return arg_fail;
		}

		switch (argc[offset][1]) {
			case 'D':
				ENFORCE_SINGULAR(argc[offset]);
				{
					if (++offset >= argv) {
						fprintf(stderr, "no argument after -D\n");
						return arg_fail;
					} else if (argc[offset][0] == '-') {
						fprintf(stderr, "define cannot be an operand: got %s\n", argc[offset]);
						return arg_fail;
					}

					if (++args.n_defines >= args.__alloc_define_size) {
						args.__alloc_define_size *= 2;
						args.defines = realloc((void*)args.defines, args.__alloc_define_size);
					}

					args.defines[args.n_defines - 1] = argc[offset];
				}
				break;
			case 'E':
				ENFORCE_SINGULAR(argc[offset]);
				args.process_only = true;
				break;
			case 'j': {
					errno = 0; // just in case
					uintmax_t num = strtoumax(&argc[offset][2], nullptr, 10);

					/* error checking this really sucks */
					if (errno != 0 || num == 0 || (int)num <= 0) {
						if (errno != 0) { fprintf(stderr, "%s\n", strerror(errno)); }
						fprintf(stderr, "invalid number of threads: got %s\n", &argc[offset][2]);
						return arg_fail;
					}

					/* user can spawn 10m threads, that's okay */
					args.pool_level = (int)num;
				}
				break;
		}
	}

	/* quick test print */
	dbg_print("Process only?: %s\n", args.process_only ? "True" : "False");
	dbg_print("Pool level: %d\n", args.pool_level);
	dbg_print("Defines:\n");
	#ifdef DEBUG
	/* if a user breaks this in debug, why?? */
	for (int i = 0; i < (int)args.n_defines; i++) {
		dbg_print("\t%s\n", args.defines[i]);
	}
	#endif

	return get_config();
}
