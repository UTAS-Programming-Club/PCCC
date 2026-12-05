#ifndef ICE_H
#define ICE_H

typedef enum Stage {
	STAGE_CLI,
	STAGE_PREPROCESS,
	STAGE_LEX,
	STAGE_PARSE,
	STAGE_SEMANTIC_ANALYSIS,
	STAGE_CODEGEN,
} stage_t;

[[noreturn]]
void report_ice(const char *desc, stage_t stage);

#endif
