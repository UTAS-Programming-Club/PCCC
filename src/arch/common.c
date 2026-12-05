#include "arch/common.h"

#define simple_int_type(pname, pnum_bits, pis_signed) { \
	.name = pname, \
	.kind = TY_KIND_INT, \
	.is_atomic = false, \
	.as_int = { \
		.num_bits = pnum_bits, \
		.is_signed = pis_signed, \
		.is_soft = false, \
	}, \
}

const type_t i8_type = simple_int_type("signed char", 8, true);
const type_t u8_type = simple_int_type("unsigned char", 8, false);

const type_t i16_type = simple_int_type("signed short int", 16, true);
const type_t u16_type = simple_int_type("unsigned short int", 16, false);
