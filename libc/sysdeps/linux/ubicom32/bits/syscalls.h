#ifndef _BITS_SYSCALLS_H
#define _BITS_SYSCALLS_H
#ifndef _SYSCALL_H
# error "Never use <bits/syscalls.h> directly; include <sys/syscall.h> instead."
#endif

/* m68k headers does stupid stuff with __NR_iopl / __NR_vm86:
 * #define __NR_iopl   not supported
 * #define __NR_vm86   not supported
 */
#undef __NR_iopl
#undef __NR_vm86

#ifndef __ASSEMBLER__

#include <errno.h>

/* Linux takes system call arguments in registers:

	syscall number	%d8
	arg 1		%d0
	arg 2		%d1
	arg 3		%d2
	arg 4		%d3
	arg 5		%d4
*/

#define __syscall_return(type, res) \
do { \
	if ((unsigned long)(res) >= (unsigned long)(-125)) { \
		/* avoid using res which is declared to be in register d0; \
		   errno might expand to a function call and clobber it.  */ \
		int __err = -(res); \
		__set_errno(__err); \
		res = -1; \
	} \
	return (type) (res); \
} while (0)

#define _syscall0(type, name) \
type name(void) \
{ \
	long __res; \
	__asm__ __volatile__ ( \
		"movei	d8, %1\n\t" \
		"move.4	-4(sp)++, a5\n\t" \
		"moveai a5, #%%hi(0x40400000)\n\t" \
		"calli a5, 16(a5)\n\t" \
		"move.4	a5, (sp)4++\n\t" \
		"move.4	%0, d0" \
		: "=r" (__res) \
		: "i" (__NR_##name) \
		: "memory", "cc", "d8", "a3", "a4"); \
	__syscall_return(type, __res); \
}

#define _syscall1(type, name, atype, a) \
type name(atype a) \
{ \
	long __res; \
	__asm__ __volatile__ ( \
		"movei	d8, %1\n\t" \
		"move.4	d0, %2\n\t" \
		"move.4	-4(sp)++, a5\n\t" \
		"moveai a5, #%%hi(0x40400000)\n\t" \
		"calli a5, 16(a5)\n\t" \
		"move.4	a5, (sp)4++\n\t" \
		"move.4	%0, d0" \
		: "=r" (__res) \
		: "i" (__NR_##name), \
		  "r" ((long)a) \
		: "memory", "cc", "d8", "d0", "a3", "a4"); \
	__syscall_return(type, __res); \
}

#define _syscall2(type, name, atype, a, btype, b) \
type name(atype a, btype b) \
{ \
	long __res; \
	__asm__ __volatile__ ( \
		"movei	d8, %1\n\t" \
		"move.4	d0, %2\n\t" \
		"move.4	d1, %3\n\t" \
		"move.4	-4(sp)++, a5\n\t" \
		"moveai a5, #%%hi(0x40400000)\n\t" \
		"calli a5, 16(a5)\n\t" \
		"move.4	a5, (sp)4++\n\t" \
		"move.4	%0, d0" \
		: "=r" (__res) \
		: "i" (__NR_##name), \
		  "r" ((long)a), \
		  "r" ((long)b) \
		: "memory", "cc", "d8", "d0", "d1", "a3", "a4"); \
	__syscall_return(type, __res); \
}

#define _syscall3(type, name, atype, a, btype, b, ctype, c) \
type name(atype a, btype b, ctype c) \
{ \
	long __res; \
	__asm__ __volatile__ ( \
		"movei	d8, %1\n\t" \
		"move.4	d0, %2\n\t" \
		"move.4	d1, %3\n\t" \
		"move.4	d2, %4\n\t" \
		"move.4	-4(sp)++, a5\n\t" \
		"moveai a5, #%%hi(0x40400000)\n\t" \
		"calli a5, 16(a5)\n\t" \
		"move.4	a5, (sp)4++\n\t" \
		"move.4	%0, d0" \
		: "=r" (__res) \
		: "i" (__NR_##name), \
		  "r" ((long)a), \
		  "r" ((long)b), \
		  "r" ((long)c) \
		: "memory", "cc", "%d8", "%d0", "%d1", "%d2", "a3", "a4"); \
	__syscall_return(type, __res); \
}

#define _syscall4(type, name, atype, a, btype, b, ctype, c, dtype, d) \
type name(atype a, btype b, ctype c, dtype d) \
{ \
	long __res; \
	__asm__ __volatile__ ( \
		"movei	d8, %1\n\t" \
		"move.4	d0, %2\n\t" \
		"move.4	d1, %3\n\t" \
		"move.4	d2, %4\n\t" \
		"move.4	d3, %5\n\t" \
		"move.4	-4(sp)++, a5\n\t" \
		"moveai a5, #%%hi(0x40400000)\n\t" \
		"calli a5, 16(a5)\n\t" \
		"move.4	a5, (sp)4++\n\t" \
		"move.4	%0, d0" \
		: "=r" (__res) \
		: "i" (__NR_##name), \
		  "r" ((long)a), \
		  "r" ((long)b), \
		  "r" ((long)c), \
		  "r" ((long)d) \
		: "memory", "cc", "d8", "d0", "d1", "d2", \
		  "d3", "a3", "a4"); \
	__syscall_return(type, __res); \
}

#define _syscall5(type, name, atype, a, btype, b, ctype, c, dtype, d, etype, e) \
type name(atype a, btype b, ctype c, dtype d, etype e) \
{ \
	long __res; \
	__asm__ __volatile__ ( \
		"movei	d8, %1\n\t" \
		"move.4	d0, %2\n\t" \
		"move.4	d1, %3\n\t" \
		"move.4	d2, %4\n\t" \
		"move.4	d3, %5\n\t" \
		"move.4	d4, %6\n\t" \
		"move.4	-4(sp)++, a5\n\t" \
		"moveai a5, #%%hi(0x40400000)\n\t" \
		"calli a5, 16(a5)\n\t" \
		"move.4	a5, (sp)4++\n\t" \
		"move.4	%0, d0" \
		: "=r" (__res) \
		: "i" (__NR_##name), \
		  "r" ((long)a), \
		  "r" ((long)b), \
		  "r" ((long)c), \
		  "r" ((long)d), \
		  "r" ((long)e) \
		: "memory", "cc", "d8", "d0", "d1", "d2", \
		  "d3", "d4", "a3", "a4"); \
	__syscall_return(type, __res); \
}

#define _syscall6(type, name, atype, a, btype, b, ctype, c, dtype, d, etype, e, ftype, f) \
type name(atype a, btype b, ctype c, dtype d, etype e, ftype f) \
{ \
	long __res; \
	__asm__ __volatile__ ( \
		"movei	d8, %1\n\t" \
		"move.4	d0, %2\n\t" \
		"move.4	d1, %3\n\t" \
		"move.4	d2, %4\n\t" \
		"move.4	d3, %5\n\t" \
		"move.4	d4, %6\n\t" \
		"move.4	d5, %7\n\t" \
		"move.4	-4(sp)++, a5\n\t" \
		"moveai a5, #%%hi(0x40400000)\n\t" \
		"calli a5, 16(a5)\n\t" \
		"move.4	a5, (sp)4++\n\t" \
		"move.4	%0, d0" \
		: "=r" (__res) \
		: "i" (__NR_##name), \
		  "r" ((long)a), \
		  "r" ((long)b), \
		  "r" ((long)c), \
		  "r" ((long)d), \
		  "r" ((long)e), \
		  "r" ((long)f) \
		: "memory", "cc", "d8", "d0", "d1", "d2", \
		  "d3", "d4", "d5", "a3", "a4"); \
	__syscall_return(type, __res); \
}

#endif /* __ASSEMBLER__ */
#endif /* _BITS_SYSCALLS_H */
