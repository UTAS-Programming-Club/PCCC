#ifndef TYPE_H
#define TYPE_H

#include <stddef.h>
#include <stdint.h>

typedef struct PtrType {
	const struct Type *const pointee;

	const enum {
		PTR_TY_UNKNOWN,	 // Unspecified
		PTR_TY_NONNULL,	 // _Nonnull
		PTR_TY_NULLABLE, // _Nullable
	} nullability;
} ptr_type_t;

typedef struct IntegerType {
	const int16_t num_bits;
	const bool is_signed;
	const bool is_soft;
} int_type_t;

typedef struct FloatType {
	const enum {
		FLOAT_TY_IEEE754,
		FLOAT_TY_COMPLEX,
		FLOAT_TY_IMAGINARY,
		FLOAT_TY_DECIMAL,
	} kind;

	const int16_t num_bits;
	const bool is_soft;
} float_type_t;

typedef struct Type {
	const char *const name;

	const enum {
		TY_KIND_VOID,
		TY_KIND_PTR,
		TY_KIND_INT,
		TY_KIND_FLOAT,
		TY_KIND_STRUCT,
		TY_KIND_UNION,
	} kind;

	const bool is_atomic;

	const union {
		const nullptr_t as_void;
		const ptr_type_t as_ptr;
		const int_type_t as_int;
		const float_type_t as_float;
	};
} type_t;

type_t type_dup_atomic(const type_t *src);

extern const type_t void_type;

#endif
