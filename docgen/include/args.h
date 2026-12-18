#ifndef ARGS_H
#define ARGS_H

#include <stddef.h>

/** @page Arguments

<p>
This page lists all of the valid argument flags. Note that most customisation
should be in the <code>docgen.ini</code> file (see: TODO!!!!! YELL AT ME!!.)
</p>

<pre><code>
	-D <name>: Add define when preprocessing
	-E: Preprocess only (useful when testing for bugs)
	-j<N>: Set thread pool level (default: 1)
</code></pre>

*/

/**
@brief Parses arguments and passes into environment + ini parsing
Intro argument parser, required to match the above specification.
Moves into environment + config parsing after.
@updated 2026-12-12
*/
extern
int parse_args(const int argv,
							 const char *const argc[const static argv + 1]);

/**
@brief Argument holder. Has owned memory.
Basic argument struct, created as args and can be used as such globally,
however care must be taken to not modify the struct.
@updated 2026-12-12
*/
typedef struct Arguments {
	const char **defines;
	size_t n_defines;
	size_t __alloc_define_size;
	bool process_only;
	int pool_level;
} t_args;

// should this be documented?
// *not* per thread
extern t_args args;

#endif
