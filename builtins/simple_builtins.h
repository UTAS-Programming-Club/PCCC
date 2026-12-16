/*
The code in this file is based upon mavitix-libc.  A copy of their licence has
been attached below.  This licence does not affect other files in this project.
-------------------------------------------------------------------------------
MIT Licence

Copyright (c) 2026 Mavity the Madity

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
-------------------------------------------------------------------------------
 */

#if __x86_64__
/* System V x86-64 ABI */
typedef struct {
	unsigned int gp_offset;
	unsigned int fp_offset;
	void *overflow_arg_area;
	void *reg_save_area;
} __builtin_va_list[1];
#elif __aarch64__
/*
 * AArch64 Procedure Call Standard
 * https://developer.arm.com/Additional%20Resources/ABI-Procedure%20Call%20Standard%20for%20the%20Arm%2064-bit%20Architecture
 * https://github.com/ARM-software/abi-aa/blob/main/aapcs64/aapcs64.rst#1015definition-of-va_list
 */
typedef struct __va_list {
	void *__stack;
	void *__gr_top;
	void *__vr_top;
	int __gr_offs;
	int __vr_offs;
} __builtin_va_list;
#elif __arm__
/*
 * AArch32 Procedure Call Standard
 * https://github.com/ARM-software/abi-aa/blob/main/aapcs32/aapcs32.rst#814additional-types
 */
typedef struct __va_list {
	void *__ap;
} __builtin_va_list;
#elif __riscv64__ || __riscv32__ || __i386__
/*
 * RISC-V ABIs Specification
 * https://riscv-non-isa.github.io/riscv-elf-psabi-doc/
 *
 * System V i386 ABI
 * https://www.sco.com/developers/devspecs/abi386-4.pdf
 */
typedef void *__builtin_va_list;
#endif

#if __i386__
#define __builtin_va_start(ap, name) ((void) (ap = ((void *) &name + sizeof(name))))
#endif

#if __i386__
#define __builtin_va_arg(ap, type) ((type *) (ap = (void *) ap + sizeof(mode)))[-1]
#endif

#if __x86_64__
#define __builtin_va_copy(dst, src) ((void) ((dst)[0] = (src)[0]))
#else
#define __builtin_va_copy(dst, src) ((void) ((dst) = (src)))
#endif

#define __builtin_va_end(ap) ((void) 0)

/* SysV i386 doc says this is fine :) */
#define __builtin_offsetof(type, member_designator) ((__SIZE_TYPE__) &(((type *) 0)->member_designator))

#define __builtin_inff() (1.0f / 0.0f)
#define __builtin_huge_val() (1.0 / 0.0)
#define __builtin_huge_valf() (1.0f / 0.0f)
#define __builtin_huge_vall() (1.0L / 0.0L)

#define __builtin_LINE() __LINE__
#define __builtin_FUNCTION() __FUNCTION__
#define __builtin_FUNCSIG() __FUNCSIG__
#define __builtin_FILE_NAME() __FILE_NAME__
#define __builtin_FILE() __FILE__

#if __x86_64__ || __i386__
/* Intel apparently says not to use the hardware debugtrap "int1" instruction */
#define __builtin_debugtrap() __asm__("int3")
#define __builtin_trap() __asm__("ud2")
#elif __aarch64__
#define __builtin_debugtrap() __asm__("brk #0xF000")
#define __builtin_trap() __asm__("udf #0")
#elif __arm__
#define __builtin_debugtrap() __asm__("bkpt #0")
#elif __riscv32__ || __riscv64__
#define __builtin_debugtrap() __asm__("ebreak")
#define __builtin_trap() __asm__("unimp")
#endif
