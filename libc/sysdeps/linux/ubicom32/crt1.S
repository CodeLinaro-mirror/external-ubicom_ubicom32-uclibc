/* Startup code compliant to the ELF m68k ABI.
   Copyright (C) 1996, 1997, 1998, 2001, 2002 Free Software Foundation, Inc.
   This file is part of the GNU C Library.

   The GNU C Library is free software; you can redistribute it and/or
   modify it under the terms of the GNU Lesser General Public
   License as published by the Free Software Foundation; either
   version 2.1 of the License, or (at your option) any later version.

   In addition to the permissions in the GNU Lesser General Public
   License, the Free Software Foundation gives you unlimited
   permission to link the compiled version of this file with other
   programs, and to distribute those programs without any restriction
   coming from the use of this file. (The GNU Lesser General Public
   License restrictions do apply in other respects; for example, they
   cover modification of the file, and distribution when not linked
   into another program.)

   Note that people who make modified versions of this file are not
   obligated to grant this special exception for their modified
   versions; it is their choice whether to do so. The GNU Lesser
   General Public License gives permission to release a modified
   version without this exception; this exception also makes it
   possible to release a modified version which carries forward this
   exception.

   The GNU C Library is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
   Lesser General Public License for more details.

   You should have received a copy of the GNU Lesser General Public
   License along with the GNU C Library; if not, write to the Free
   Software Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA
   02111-1307 USA.  */

#include <features.h>

/* This is the canonical entry point, usually the first thing in the text
   segment.  The SVR4/m68k ABI says that when the entry point runs,
   most registers' values are unspecified, except for:

   %a1		Contains a function pointer to be registered with `atexit'.
		This is how the dynamic linker arranges to have DT_FINI
		functions called for shared libraries that have been loaded
		before this code runs.

   %sp		The stack contains the arguments and environment:
		0(%sp)			argc
		4(%sp)			argv[0]
		...
		(4*argc)(%sp)		NULL
		(4*(argc+1))(%sp)	envp[0]
		...
					NULL

   The uclinux conventions are different.  %a1 is not defined on entry
   and the stack is laid out as follows:

		0(%sp)			argc
		4(%sp)			argv
		8(%sp)			envp
*/


	.text
	.type   main,@function
	.type	_init,%function
	.type	_fini,%function
#ifndef __UCLIBC_CTOR_DTOR__
	.weak	_init
	.weak	_fini
#endif
	.globl	_start
	.global __uClibc_main;
	.type	__uClibc_main,@function;
	.type	_start,@function
_start:
	/*
	 * For PIC images we are changing the default linker script back to use
	 * _start, until the transition complete keep start around
	 */
	.globl	start
	.set 	start,_start

#if defined(__UBICOM32_FDPIC__) && !defined(L_Scrt1)
	/* P0 contains a pointer to the program's load map.  */
	call	a3, .Lcall;
.Lcall:
	move.4	d4,a5
	moveai	a3, #%hi(.Lcall)
	lea.1	d0, %lo(.Lcall)(a3)
	sub.4	d0, d4, d0
	moveai	a3, #%hi(__ROFIXUP_LIST__)
	lea.1	d1, %lo(__ROFIXUP_LIST__)(a3)
	moveai	a3, #%hi(__ROFIXUP_END__)
	lea.1	d2, %lo(__ROFIXUP_END__)(a3)
	add.4	d1, d1, d0
	add.4	d2, d2, d0
	move.4	d0, d8 ; load exec_map_addr
	call	a5, ___self_reloc	; returns GOT in d0
	move.4	a0, d0	; set GOT

#if 0
	R4 = RETS
	SP += -12;
	R0.L = .Lcall;
	R0.H = .Lcall;
	R1.L = __ROFIXUP_LIST__;
	R1.H = __ROFIXUP_LIST__;
	R2.L = __ROFIXUP_END__;
	R2.H = __ROFIXUP_END__;
	R1 = R1 - R0;
	R1 = R1 + R4;
	R2 = R2 - R0;
	R2 = R2 + R4;
	R0 = P0;
	CALL	___self_reloc;
	SP += 12;
	P3 = R0;
#endif
#endif

/*
	all this is setup to make the following call.

	void __uClibc_main(
		d0 - int (*main)(int, char **, char **),
		d1 - int argc, (d1)
		d2 - char **argv,
		d3 - void (*app_init)(void),
		d4 - void (*app_fini)(void),
		d5 - void (*rtld_fini)(void),
		d6 - void *stack_end
	);
 */

	/*
	 * Grab the environment stuff from stack and set up d1, d2 with it.
	 */
	move.4	d1, (sp)
	move.4	d2, 4(sp)

	/*
	 * Load pointer to main into d0
	 */
#ifdef __BFIN_FDPIC__
	moveai	a3, #%funcdesc_got_hi(main)
	lea.1	d0, %funcdesc_got_lo(main)(a3)
#else
	moveai	a3, #%hi(main)
	lea.1	d0, %lo(main)(a3)
#endif

#if defined __UCLIBC_CTOR_DTOR__
	/*
	 * Load pointer to _init into d3
	 */
#ifdef __UBICOM32_FDPIC__
	moveai	a3, #%funcdesc_got_hi(_init)
	lea.1	d3, %funcdesc_got_lo(_init)(a3)
#else
	moveai	a3, #%hi(_init)
	lea.1	d3, %lo(_init)(a3)
#endif

	/*
	 * Load pointer to _fini into d4
	 */
#ifdef __UBICOM32_FDPIC__
	moveai	a3, #%funcdesc_got_hi(_fini)
	lea.1	a4, %funcdesc_got_lo(_fini)(a3)
#else
	moveai	a3, #%hi(_fini)
	lea.1	a4, %lo(_fini)(a3)
#endif

#else	/* !__UCLIBC_CTOR_DTOR__ */
	move.4	d3, #0		; _init
	move.4	d4, #0		; _fini
#endif

#ifdef __UBICOM32_FDPIC__
	move.4	d5, d11		; ldso _fini funcdesc (see dl-startup.h)
#else
	movei	d5, #0		; rtld_fini (not used)
#endif

	move.4	d6, sp		; Stack End. (blackfin uses d10, ldso only)

	/* Call the user's main function, and exit with its value.  But
	   let the libc call main.  */
	call	a5, __uClibc_main

	bkpt #-1		; Crash if somehow `exit' does return.

#if 0
	.globl ___h_errno_location
	.type ___h_errno_location,@function
___h_errno_location:
	moveai	a3, #%hi(h_errno)
	lea.1	d0, %lo (h_errno)(a3)
	calli	a5, 0(a5)

/* Define a symbol for the first piece of initialized data.  */
	.data
	.globl ___data_start
___data_start:
	.align 8
	.long 0
	.weak data_start
	data_start = __data_start
#endif
