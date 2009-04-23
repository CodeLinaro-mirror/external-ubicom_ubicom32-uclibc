/* vi: set sw=4 ts=4: */
/* syscall for ubicom32/uClibc
 *
 * Copyright (C) 2008 by Ubicom Inc.
 * Copyright (C) 2002 by Erik Andersen <andersen@uclibc.org>
 *
 * This program is free software; you can redistribute it and/or modify it
 * under the terms of the GNU Library General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or (at your
 * option) any later version.
 *
 * This program is distributed in the hope that it will be useful, but WITHOUT
 * ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
 * FITNESS FOR A PARTICULAR PURPOSE. See the GNU Library General Public License
 * for more details.
 *
 * You should have received a copy of the GNU Library General Public License
 * along with this program; if not, write to the Free Software Foundation,
 * Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

#include <features.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/syscall.h>

long syscall(long sysnum, long a, long b, long c, long d, long e, long f)
{
	long __res;
	__asm__ __volatile__ (
		"move.4	d8, %1\n\t"
		"move.4	d0, %2\n\t"
		"move.4	d1, %3\n\t"
		"move.4	d2, %4\n\t"
		"move.4	d3, %5\n\t"
		"move.4	d4, %6\n\t"
		"move.4	d5, %7\n\t"
		"move.4	-4(sp)++, a5\n\t"
		"moveai a5, #%%hi(0x40400000)\n\t"
		"calli a5, 16(a5)\n\t"
		"move.4	a5, (sp)4++\n\t"
		"move.4	%0, d0"
		: "=r" (__res)
		: "r" (sysnum),
		  "r" ((long)a),
		  "r" ((long)b),
		  "r" ((long)c),
		  "r" ((long)d),
		  "r" ((long)e),
		  "r" ((long)f)
		: "memory", "cc", "d8", "d0", "d1", "d2",
		  "d3", "d4", "d5", "a3", "a4");
	__syscall_return(long, __res);
}
