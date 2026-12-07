#include "ice.h"
#include "type.h"

#define tydup_ice(desc) report_ice("[_Atomic tydup]: " desc, STAGE_SEMANTIC_ANALYSIS)

type_t type_dup_atomic(const type_t *const src) {
	switch (src->kind) {
		case TY_KIND_VOID:
			tydup_ice("invalid type kind 'void'");
		case TY_KIND_PTR:
			tydup_ice("invald type kind 'ptr'");
		case TY_KIND_INT:
			return (type_t) {
				.name = src->name,
				.kind = src->kind,
				.is_atomic = true,
				.as_int = src->as_int,
			};
		case TY_KIND_FLOAT:
			return (type_t) {
				.name = src->name,
				.kind = src->kind,
				.is_atomic = true,
				.as_float = src->as_float,
			};
		case TY_KIND_STRUCT:
			tydup_ice("unimplemented type kind 'struct'");
		case TY_KIND_UNION:
			tydup_ice("unimplemented type kind 'union'");
	}
}

const type_t void_type = {
	.name = "void",
	.kind = TY_KIND_VOID,
	.is_atomic = false,
	.as_void = nullptr,
};
