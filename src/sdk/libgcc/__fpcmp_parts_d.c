/* This is a software floating point library which can be used instead of
   the floating point routines in libgcc1.c for targets without hardware
   floating point. 
 Copyright (C) 1994, 1995, 1996, 1997, 1998 Free Software Foundation, Inc.

This file is free software; you can redistribute it and/or modify it
under the terms of the GNU General Public License as published by the
Free Software Foundation; either version 2, or (at your option) any
later version.

In addition to the permissions in the GNU General Public License, the
Free Software Foundation gives you unlimited permission to link the
compiled version of this file with other programs, and to distribute
those programs without any restriction coming from the use of this
file.  (The General Public License restrictions do apply in other
respects; for example, they cover modification of the file, and
distribution when not linked into another program.)

This file is distributed in the hope that it will be useful, but
WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; see the file COPYING.  If not, write to
the Free Software Foundation, 59 Temple Place - Suite 330,
Boston, MA 02111-1307, USA.  */

/* As a special exception, if you link this library with other files,
   some of which are compiled with GCC, to produce an executable,
   this library does not by itself cause the resulting executable
   to be covered by the GNU General Public License.
   This exception does not however invalidate any other reasons why
   the executable file might be covered by the GNU General Public License.  */

#include "libgcc_fp.h"

int __fpcmp_parts_d(fp_number_type* a, fp_number_type* b)
{
    if (isnan(a) || isnan(b)) {
        return 1;
    }

    if (isinf(a) && isinf(b)) {
        return b->sign - a->sign;
    }

    if (isinf(a)) {
        return a->sign ? -1 : 1;
    }

    if (isinf(b)) {
        return b->sign ? 1 : -1;
    }

    if (iszero(a) && iszero(b)) {
        return 0;
    }

    if (iszero(a)) {
        return b->sign ? 1 : -1;
    }

    if (iszero(b)) {
        return a->sign ? -1 : 1;
    }

    if (a->sign != b->sign) {
        return a->sign ? -1 : 1;
    }

    if (a->normal_exp > b->normal_exp) {
        return a->sign ? -1 : 1;
    }

    if (a->normal_exp < b->normal_exp) {
        return a->sign ? 1 : -1;
    }

    if (a->fraction.ll > b->fraction.ll) {
        return a->sign ? -1 : 1;
    }

    if (a->fraction.ll < b->fraction.ll) {
        return a->sign ? 1 : -1;
    }

    return 0;
}
