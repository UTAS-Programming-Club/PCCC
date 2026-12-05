#include "ice.h"

#include <stdio.h>
#include <unistd.h>

// NOTE: This is a nonstandard extension.
extern const char *__progname;

[[noreturn]]
void report_ice(const char *const desc, const stage_t stage) {
	const char *stage_name;
	switch (stage) {
		case STAGE_CLI:
			stage_name = "cli";
			break;
		case STAGE_PREPROCESS:
			stage_name = "preprocess";
			break;
		case STAGE_LEX:
			stage_name = "lex";
			break;
		case STAGE_PARSE:
			stage_name = "parse";
			break;
		case STAGE_SEMANTIC_ANALYSIS:
			stage_name = "semantic-analysis";
			break;
		case STAGE_CODEGEN:
			stage_name = "codegen";
			break;
	}
	fprintf(stderr, "%s [%s]: ice: %s\n", __progname, stage_name, desc);
	_exit(101);
}
