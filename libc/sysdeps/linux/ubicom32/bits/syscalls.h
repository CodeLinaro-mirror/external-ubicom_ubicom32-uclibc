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
	arg 6		%d5
*/

#define __syscall_return(type, res)					\
	do {								\
		if (likely((unsigned long)(res) < (unsigned long)(-125))) { \
			return (type) (res);				\
		} else {						\
			/* avoid using res which is declared to be in register d0; \
			   errno might expand to a function call and clobber it.  */ \
			int __err = -(res);				\
			__set_errno(__err);				\
			return (type) -1;				\
		}							\
	} while (0)

extern void __illegally_sized_syscall_arg1 (void);
extern void __illegally_sized_syscall_arg2 (void);
extern void __illegally_sized_syscall_arg3 (void);
extern void __illegally_sized_syscall_arg4 (void);
extern void __illegally_sized_syscall_arg5 (void);
extern void __illegally_sized_syscall_arg6 (void);

#define __loadargs_0(name, dummy)					      \
	d8 = name

#define __loadargs_1(name, __arg1)					\
	__loadargs_0(name, 0);						\
	if (__builtin_classify_type (__arg1) != 5 && sizeof (__arg1) > 4) \
		__illegally_sized_syscall_arg1 ();			\
	d0_retval = (long int) __arg1
#define __loadargs_2(name, __arg1, __arg2)    \
	__loadargs_1(name, __arg1);			   \
	if (__builtin_classify_type (__arg2) != 5 && sizeof (__arg2) > 4) \
	  __illegally_sized_syscall_arg2 (); \
	d1 = (long int) __arg2

#define __loadargs_3(name, __arg1, __arg2, __arg3) \
	__loadargs_2(name, __arg1, __arg2); \
	if (__builtin_classify_type (__arg3) != 5 && sizeof (__arg3) > 4) \
	  __illegally_sized_syscall_arg3 (); \
	d2 = (long int) __arg3

#define __loadargs_4(name, __arg1, __arg2, __arg3, __arg4)	\
	__loadargs_3(name, __arg1, __arg2, __arg3); \
	if (__builtin_classify_type (__arg4) != 5 && sizeof (__arg4) > 4) \
	  __illegally_sized_syscall_arg4 (); \
	d3 = (long int)__arg4

#define __loadargs_5(name, __arg1, __arg2, __arg3, __arg4, __arg5) \
	__loadargs_4(name, __arg1, __arg2, __arg3, __arg4); \
	if (__builtin_classify_type (__arg5) != 5 && sizeof (__arg5) > 4) \
	  __illegally_sized_syscall_arg5 (); \
	d4 = (long int)__arg5

#define __loadargs_6(name, __arg1, __arg2, __arg3, __arg4, __arg5, __arg6) \
	__loadargs_5(name, __arg1, __arg2, __arg3, __arg4, __arg5); \
	if (__builtin_classify_type (__arg6) != 5 && sizeof (__arg6) > 4) \
	  __illegally_sized_syscall_arg6 (); \
	d5 = (long int)__arg6

#define __internal_syscall_body(name, nr, args...)			\
	register long int d0_retval  __asm__ ("d0");			\
	register long int d1  __asm__ ("d1");				\
	register long int d2  __asm__ ("d2");				\
	register long int d3  __asm__ ("d3");				\
	register long int d4  __asm__ ("d4");				\
	register long int d5  __asm__ ("d5");				\
	register long int d8  __asm__ ("d8");				\
	__loadargs_##nr (__NR_##name, args);				\
	__asm__ __volatile__ (						\
	"	moveai a5, #%%hi(0x40400000)\n\t"			\
	"	calli a5, 16(a5)\n\t"					\
		: "+r" (d0_retval), "+r" (d1), "+r" (d2), "+r" (d3),	\
		  "+r" (d4), "+r" (d5),  "+r" (d8) :			\
		: "cc", "memory",					\
		  "acc0_lo", "acc0_hi", "acc1_lo", "acc1_hi",		\
		  "source3", "a3", "a4", "a5",				\
		  "d15", "d14", "d13", "d12", "d11",			\
		  "d10", "d9", "d7", "d6");				\

#define INLINE_SYSCALL(name, nr, args...)				\
	({								\
		__internal_syscall_body(name, nr, args);		\
		if (unlikely((unsigned long)(d0_retval) >= (unsigned long)(-125))) { \
			__set_errno (-d0_retval);			\
			d0_retval = -1L;				\
		}							\
		d0_retval;						\
	})


#undef _syscall0
#define _syscall0(type,name) \
type name(void){ \
	__internal_syscall_body(name, 0); \
	__syscall_return(type, d0_retval); \
}

#undef _syscall1
#define _syscall1(type,name,type1,arg1) \
type name(type1 arg1){ \
	__internal_syscall_body(name, 1, arg1); \
	__syscall_return(type, d0_retval); \
}

#undef _syscall2
#define _syscall2(type,name,type1,arg1,type2,arg2) \
type name(type1 arg1, type2 arg2){ \
	__internal_syscall_body(name, 2, arg1, arg2); \
	__syscall_return(type, d0_retval); \
}

#undef _syscall3
#define _syscall3(type,name,type1,arg1,type2,arg2,type3,arg3) \
type name(type1 arg1, type2 arg2, type3 arg3){ \
	__internal_syscall_body(name, 3, arg1, arg2, arg3); \
	__syscall_return(type, d0_retval); \
}

#undef _syscall4
#define _syscall4(type,name,type1,arg1,type2,arg2,type3,arg3,type4,arg4) \
type name(type1 arg1, type2 arg2, type3 arg3, type4 arg4){ \
	__internal_syscall_body(name, 4, arg1, arg2, arg3, arg4); \
	__syscall_return(type, d0_retval);			  \
}

#undef _syscall5
#define _syscall5(type,name,type1,arg1,type2,arg2,type3,arg3,type4,arg4,type5,arg5) \
type name(type1 arg1, type2 arg2, type3 arg3, type4 arg4, type5 arg5){  \
	__internal_syscall_body(name, 5, arg1, arg2, arg3, arg4, arg5); \
	__syscall_return(type, d0_retval); \
}

#undef _syscall6
#define _syscall6(type,name,type1,arg1,type2,arg2,type3,arg3,type4,arg4,type5,arg5,type6,arg6) \
type name(type1 arg1, type2 arg2, type3 arg3, type4 arg4, type5 arg5, type6 arg6){ \
	__internal_syscall_body(name, 6, arg1, arg2, arg3, arg4, arg5, arg6); \
	__syscall_return(type, d0_retval); \
}

#endif /* __ASSEMBLER__ */
#endif /* _BITS_SYSCALLS_H */
