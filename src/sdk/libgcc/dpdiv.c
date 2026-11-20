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

extern const fp_number_type __thenan_df;
extern void __unpack_d(double* src, fp_number_type* dst);
extern double __pack_d(fp_number_type* src);

static inline fp_number_type* nan(void)
{
    return (fp_number_type*)&__thenan_df;
}

static inline fp_number_type* _fpdiv_parts(fp_number_type* a, fp_number_type* b)
{
    fractype bit;
    fractype numerator;
    fractype denominator;
    fractype quotient;

    if (isnan(a)) {
        return a;
    }

    if (isnan(b)) {
        return b;
    }

    a->sign ^= b->sign;
    if (isinf(a) || iszero(a)) {
        if (a->class == b->class) {
            return nan();
        }

        return a;
    }

    if (isinf(b)) {
        a->fraction.ll = 0;
        a->normal_exp = 0;
        return a;
    }

    if (iszero(b)) {
        a->class = CLASS_INFINITY;
        return a;
    }

    a->normal_exp -= b->normal_exp;
    numerator = a->fraction.ll;
    denominator = b->fraction.ll;
    if (numerator < denominator) {
        numerator *= 2;
        a->normal_exp--;
    }

    bit = 1ULL << 60;
    quotient = 0;
    while (bit) {
        if (numerator >= denominator) {
            quotient |= bit;
            numerator -= denominator;
        }

        bit >>= 1;
        numerator *= 2;
    }

    // Nonzero remainder breaks an exact tie
    if ((quotient & 0xFF) == 0x80) {
        if (quotient & 0x100) {
            quotient += 0x80;
        }
        else if (numerator) {
            quotient += 0x80;
        }
    }

    a->fraction.ll = quotient;
    return a;
}

double dpdiv(double arg_a, double arg_b)
{
    fp_number_type a;
    fp_number_type b;
    fp_number_type* res;

    __unpack_d(&arg_a, &a);
    __unpack_d(&arg_b, &b);
    res = _fpdiv_parts(&a, &b);
    return __pack_d(res);
}
