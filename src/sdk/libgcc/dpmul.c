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

extern void __unpack_d(double* src, fp_number_type* dst);
extern double __pack_d(fp_number_type* src);

const fp_number_type __thenan_df = { CLASS_SNAN, 0, 0, { 0 } };

static inline fp_number_type* nan(void)
{
    return (fp_number_type*)&__thenan_df;
}

static inline fp_number_type* _fpmul_parts(fp_number_type* a, fp_number_type* b, fp_number_type* tmp)
{
    fractype low = 0;
    fractype high = 0;

    if (isnan(a)) {
        a->sign = a->sign != b->sign;
        return a;
    }
    if (isnan(b)) {
        b->sign = a->sign != b->sign;
        return b;
    }
    if (isinf(a)) {
        if (iszero(b)) {
            return nan();
        }
        a->sign = a->sign != b->sign;
        return a;
    }
    if (isinf(b)) {
        if (iszero(a)) {
            return nan();
        }
        b->sign = a->sign != b->sign;
        return b;
    }
    if (iszero(a)) {
        a->sign = a->sign != b->sign;
        return a;
    }
    if (iszero(b)) {
        b->sign = a->sign != b->sign;
        return b;
    }
    // Multiply the 32-bit halves and propagate carries into the high word.
    {
        fractype nl = a->fraction.ll & 0xFFFFFFFF;
        fractype nh = a->fraction.ll >> 32;
        fractype ml = b->fraction.ll & 0xFFFFFFFF;
        fractype mh = b->fraction.ll >> 32;
        fractype pp_ll = ml * nl;
        fractype pp_hl = mh * nl;
        fractype pp_lh = ml * nh;
        fractype pp_hh = mh * nh;
        fractype res2 = 0;
        fractype res0 = 0;
        fractype ps_hh__ = pp_hl + pp_lh;

        if (ps_hh__ < pp_hl) {
            res2 += 0x100000000ULL;
        }
        pp_hl = (ps_hh__ << 32) & 0xFFFFFFFF00000000ULL;
        res0 = pp_ll + pp_hl;
        if (res0 < pp_ll) {
            res2++;
        }
        res2 += ((ps_hh__ >> 32) & 0xFFFFFFFF) + pp_hh;
        high = res2;
        low = res0;
    }
    tmp->normal_exp = a->normal_exp + b->normal_exp;
    tmp->sign = a->sign != b->sign;
    tmp->normal_exp += 4;
    while (high >= (1ULL << 61)) {
        tmp->normal_exp++;
        if (high & 1) {
            low >>= 1;
            low |= 1ULL << 63;
        }
        high >>= 1;
    }
    while (high < (1ULL << 60)) {
        tmp->normal_exp--;
        high <<= 1;
        if (low & (1ULL << 63)) {
            high |= 1;
        }
        low <<= 1;
    }
    // Retain exact-tie information for the packer's final rounding step.
    if ((high & 0xFF) == 0x80) {
        if (high & 0x100) {
            high += 0x80;
        }
        else if (low) {
            high += 0x80;
        }
    }
    tmp->fraction.ll = high;
    tmp->class = CLASS_NUMBER;
    return tmp;
}

double dpmul(double arg_a, double arg_b)
{
    fp_number_type a;
    fp_number_type b;
    fp_number_type tmp;
    fp_number_type* res;

    __unpack_d(&arg_a, &a);
    __unpack_d(&arg_b, &b);
    res = _fpmul_parts(&a, &b, &tmp);
    return __pack_d(res);
}
