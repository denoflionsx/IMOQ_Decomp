/*-
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * This code is derived from software contributed to Berkeley by
 * Chris Torek.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. All advertising materials mentioning features or use of this software
 *    must display the following acknowledgement:
 *	This product includes software developed by the University of
 *	California, Berkeley and its contributors.
 * 4. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */

#include "stdio.h"
#include "newlib_stdio.h"
#include "newlib_fvwrite.h"
#include "newlib_mprec.h"
#include "ee_stdarg.h"
#include "locale.h"
#include "math.h"
#include "newlib_string.h"

typedef struct __sFILE FILE;
typedef ulong u_long;
typedef unsigned short u_short;
typedef unsigned int u_int;
typedef int wchar_t;

#define NULL 0
#define MAXEXP 308
#define MAXFRACT 39
#define _LONG_DOUBLE double
#define _POINTER_INT long
#define Sign_bit ((__uint32_t)0x80000000)
#define MB_CUR_MAX __mb_cur_max
#define cantwrite(fp) (((fp)->_flags & __SWR) == 0 || (fp)->_bf._base == 0 ? __swsetup(fp) : 0)
#define __sferror(fp) ((fp)->_flags & __SERR)
// EE argument slots are 8 bytes
#define va_arg(ap, type) ({ char* __p = (char*)(ap); (ap) = __p + 8; *(type*)__p; })

extern int __mb_cur_max;
int _mbtowc_r(struct _reent*, wchar_t*, const char*, unsigned int, int*);
int vfprintf(FILE*, const char*, va_list);
int _vfprintf_r(struct _reent*, FILE*, const char*, va_list);

#define VFPRINTF vfprintf
#define _VFPRINTF_R _vfprintf_r

static int __sprint(FILE* fp, struct __suio* uio)
{
    int err;

    if (uio->uio_resid == 0) {
        uio->uio_iovcnt = 0;
        return (0);
    }

    err = __sfvwrite(fp, uio);
    uio->uio_resid = 0;
    uio->uio_iovcnt = 0;
    return (err);
}

static int __sbprintf(FILE* fp, const char* fmt, va_list ap)
{
    int ret;
    FILE fake;
    unsigned char buf[BUFSIZ];

    fake._data = fp->_data;
    fake._flags = fp->_flags & ~__SNBF;
    fake._file = fp->_file;
    fake._cookie = fp->_cookie;
    fake._write = fp->_write;

    fake._bf._base = fake._p = buf;
    fake._bf._size = fake._w = sizeof(buf);
    fake._lbfsize = 0;

    ret = VFPRINTF(&fake, fmt, ap);
    if (ret >= 0 && fflush(&fake)) {
        ret = EOF;
    }

    if (fake._flags & __SERR) {
        fp->_flags |= __SERR;
    }

    return (ret);
}

#define BUF (MAXEXP + MAXFRACT + 1)
#define DEFPREC 6

static char* cvt(struct _reent*, double, int, int, char*, int*, int, int*);

static int exponent(char*, int, int);

#define to_digit(c) ((c) - '0')
#define is_digit(c) ((unsigned)to_digit(c) <= 9)
#define to_char(n) ((n) + '0')

#define ALT 0x001
#define HEXPREFIX 0x002
#define LADJUST 0x004
#define LONGDBL 0x008
#define LONGINT 0x010
#define QUADINT 0x020
#define SHORTINT 0x040
#define ZEROPAD 0x080
#define FPT 0x100

int VFPRINTF(FILE* fp, const char* fmt0, va_list ap)
{
    CHECK_INIT(fp);
    return _VFPRINTF_R(fp->_data, fp, fmt0, ap);
}

int _VFPRINTF_R(struct _reent* data, FILE* fp, const char* fmt0, va_list ap)
{
    register char* fmt;
    register int ch;
    register int n, m;
    register char* cp;
    register struct __siov* iovp;
    register int flags;
    int ret;
    int width;
    int prec;
    char sign;
    wchar_t wc;
    char* decimal_point = localeconv()->decimal_point;
    char softsign;
    double _double;
#define _fpvalue _double
    int expt;
    int expsize;
    int ndig;
    char expstr[7];

    u_long _uquad;
    enum {
        OCT,
        DEC,
        HEX
    } base;
    int dprec;
    int realsz;
    int size;
    char* xdigs;
#define NIOV 8
    struct __suio uio;
    struct __siov iov[NIOV];
    char buf[BUF];
    char ox[2];
    int state = 0;

#define PADSIZE 16
    static const char blanks[PADSIZE] = { ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ' };
    static const char zeroes[PADSIZE] = { '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0', '0' };

#if defined(VERSION_KR) || defined(VERSION_PAL)
#define PRINT(ptr, len)                                                                                                                                                  \
    {                                                                                                                                                                    \
        iovp->iov_base = (ptr);                                                                                                                                          \
        iovp->iov_len = (len);                                                                                                                                           \
        uio.uio_resid += (len);                                                                                                                                          \
        iovp++;                                                                                                                                                          \
        if (++uio.uio_iovcnt >= NIOV) {                                                                                                                                  \
            if (__sprint(fp, &uio)) {                                                                                                                                    \
                goto error;                                                                                                                                              \
            }                                                                                                                                                            \
            iovp = iov;                                                                                                                                                  \
        }                                                                                                                                                                \
    }
#else
#define PRINT(ptr, len)                                                                                                                                                  \
    {                                                                                                                                                                    \
        iovp->iov_len = (len);                                                                                                                                           \
        iovp->iov_base = (ptr);                                                                                                                                          \
        uio.uio_resid += (len);                                                                                                                                          \
        iovp++;                                                                                                                                                          \
        if (++uio.uio_iovcnt >= NIOV) {                                                                                                                                  \
            if (__sprint(fp, &uio)) {                                                                                                                                    \
                goto error;                                                                                                                                              \
            }                                                                                                                                                            \
            iovp = iov;                                                                                                                                                  \
        }                                                                                                                                                                \
    }
#endif
#define PAD(howmany, with)                                                                                                                                               \
    {                                                                                                                                                                    \
        if ((n = (howmany)) > 0) {                                                                                                                                       \
            while (n > PADSIZE) {                                                                                                                                        \
                PRINT(with, PADSIZE);                                                                                                                                    \
                n -= PADSIZE;                                                                                                                                            \
            }                                                                                                                                                            \
            PRINT(with, n);                                                                                                                                              \
        }                                                                                                                                                                \
    }
#define FLUSH()                                                                                                                                                          \
    {                                                                                                                                                                    \
        if (uio.uio_resid && __sprint(fp, &uio)) {                                                                                                                       \
            goto error;                                                                                                                                                  \
        }                                                                                                                                                                \
        uio.uio_iovcnt = 0;                                                                                                                                              \
        iovp = iov;                                                                                                                                                      \
    }

#define SARG() (flags & LONGINT ? va_arg(ap, slong) : flags & SHORTINT ? (slong)(short)va_arg(ap, int) : (slong)va_arg(ap, int))
#define UARG() (flags & LONGINT ? va_arg(ap, u_long) : flags & SHORTINT ? (u_long)(u_short)va_arg(ap, int) : (u_long)va_arg(ap, u_int))

    if (cantwrite(fp)) {
        return (EOF);
    }

    if ((fp->_flags & (__SNBF | __SWR | __SRW)) == (__SNBF | __SWR) && fp->_file >= 0) {
        return (__sbprintf(fp, fmt0, ap));
    }

    fmt = (char*)fmt0;
    uio.uio_iov = iovp = iov;
    uio.uio_resid = 0;
    uio.uio_iovcnt = 0;
    ret = 0;

    for (;;) {
        cp = fmt;
        while ((n = _mbtowc_r(_REENT, &wc, fmt, MB_CUR_MAX, &state)) > 0) {
            fmt += n;
            if (wc == '%') {
                fmt--;
                break;
            }
        }

        if ((m = fmt - cp) != 0) {
            PRINT(cp, m);
            ret += m;
        }

        if (n <= 0) {
            goto done;
        }

        fmt++;

        flags = 0;
        dprec = 0;
        width = 0;
        prec = -1;
        sign = '\0';

    rflag:
        ch = *fmt++;
    reswitch:
        switch (ch) {
        case ' ':

            if (!sign) {
                sign = ' ';
            }

            goto rflag;
        case '#':
            flags |= ALT;
            goto rflag;
        case '*':

            if ((width = va_arg(ap, int)) >= 0) {
                goto rflag;
            }

            width = -width;

        case '-':
            flags |= LADJUST;
            goto rflag;
        case '+':
            sign = '+';
            goto rflag;
        case '.':
            if ((ch = *fmt++) == '*') {
                n = va_arg(ap, int);
                prec = n < 0 ? -1 : n;
                goto rflag;
            }

            n = 0;
            while (is_digit(ch)) {
                n = 10 * n + to_digit(ch);
                ch = *fmt++;
            }

            prec = n < 0 ? -1 : n;
            goto reswitch;
        case '0':

            flags |= ZEROPAD;
            goto rflag;
        case '1':
        case '2':
        case '3':
        case '4':
        case '5':
        case '6':
        case '7':
        case '8':
        case '9':
            n = 0;
            do {
                n = 10 * n + to_digit(ch);
                ch = *fmt++;
            } while (is_digit(ch));
            width = n;
            goto reswitch;
        case 'L':
            flags |= LONGDBL;
            goto rflag;
        case 'h':
            flags |= SHORTINT;
            goto rflag;
        case 'l':
            if (*fmt == 'l') {
                fmt++;
                flags |= QUADINT;
            }
            else {
                flags |= LONGINT;
            }

            goto rflag;
        case 'q':
            flags |= QUADINT;
            goto rflag;
        case 'c':
            *(cp = buf) = va_arg(ap, int);
            size = 1;
            sign = '\0';
            break;
        case 'D':
            flags |= LONGINT;

        case 'd':
        case 'i':
            _uquad = SARG();
            if ((slong)_uquad < 0) {
                _uquad = -_uquad;
                sign = '-';
            }

            base = DEC;
            goto number;
        case 'e':
        case 'E':
        case 'f':
        case 'g':
        case 'G':
            if (prec == -1) {
                prec = DEFPREC;
            }
            else if ((ch == 'g' || ch == 'G') && prec == 0) {
                prec = 1;
            }

            if (flags & LONGDBL) {
                _fpvalue = (double)va_arg(ap, _LONG_DOUBLE);
            }
            else {
                _fpvalue = va_arg(ap, double);
            }

            if (isinf(_fpvalue)) {
                if (_fpvalue < 0) {
                    sign = '-';
                }

                cp = "Inf";
                size = 3;
                break;
            }

            if (isnan(_fpvalue)) {
                cp = "NaN";
                size = 3;
                break;
            }

            flags |= FPT;

            cp = cvt(data, _fpvalue, prec, flags, &softsign, &expt, ch, &ndig);

            if (ch == 'g' || ch == 'G') {
                if (expt <= -4 || expt > prec) {
                    ch = (ch == 'g') ? 'e' : 'E';
                }
                else {
                    ch = 'g';
                }
            }

            if (ch <= 'e') {
                --expt;
                expsize = exponent(expstr, expt, ch);
                size = expsize + ndig;
                if (ndig > 1 || flags & ALT) {
                    ++size;
                }
            }
            else if (ch == 'f') {
                if (expt > 0) {
                    size = expt;
                    if (prec || flags & ALT) {
                        size += prec + 1;
                    }
                }
                else {
                    size = prec + 2;
                }
            }
            else if (expt >= ndig) {
                size = expt;
                if (flags & ALT) {
                    ++size;
                }
            }
            else {
                size = ndig + (expt > 0 ? 1 : 2 - expt);
            }

            if (softsign) {
                sign = '-';
            }
            break;
        case 'n':
            if (flags & LONGINT) {
                *va_arg(ap, slong*) = ret;
            }
            else if (flags & SHORTINT) {
                *va_arg(ap, short*) = ret;
            }
            else {
                *va_arg(ap, int*) = ret;
            }

            continue;
        case 'O':
            flags |= LONGINT;

        case 'o':
            _uquad = UARG();
            base = OCT;
            goto nosign;
        case 'p':

            _uquad = (u_long)(unsigned _POINTER_INT)va_arg(ap, void*);
            base = HEX;
            xdigs = "0123456789abcdef";
            flags |= HEXPREFIX;
            ch = 'x';
            goto nosign;
        case 's':
            if ((cp = va_arg(ap, char*)) == NULL) {
                cp = "(null)";
            }

            if (prec >= 0) {
                char* p = memchr(cp, 0, prec);

                if (p != NULL) {
                    size = p - cp;
                    if (size > prec) {
                        size = prec;
                    }
                }
                else {
                    size = prec;
                }
            }
            else {
                size = strlen(cp);
            }

            sign = '\0';
            break;
        case 'U':
            flags |= LONGINT;

        case 'u':
            _uquad = UARG();
            base = DEC;
            goto nosign;
        case 'X':
            xdigs = "0123456789ABCDEF";
            goto hex;
        case 'x':
            xdigs = "0123456789abcdef";
        hex:
            _uquad = UARG();
            base = HEX;

            if (flags & ALT && _uquad != 0) {
                flags |= HEXPREFIX;
            }

        nosign:
            sign = '\0';

        number:
            if ((dprec = prec) >= 0) {
                flags &= ~ZEROPAD;
            }

            cp = buf + BUF;
            if (_uquad != 0 || prec != 0) {
                switch (base) {
                case OCT:
                    do {
                        *--cp = to_char(_uquad & 7);
                        _uquad >>= 3;
                    } while (_uquad);

                    if (flags & ALT && *cp != '0') {
                        *--cp = '0';
                    }
                    break;

                case DEC:

                    while (_uquad >= 10) {
                        *--cp = to_char(_uquad % 10);
                        _uquad /= 10;
                    }

                    *--cp = to_char(_uquad);
                    break;

                case HEX:
                    do {
                        *--cp = xdigs[_uquad & 15];
                        _uquad >>= 4;
                    } while (_uquad);
                    break;

                default:
                    cp = "bug in vfprintf: bad base";
                    size = strlen(cp);
                    goto skipsize;
                }
            }

            size = buf + BUF - cp;
        skipsize:
            break;
        default:
            if (ch == '\0') {
                goto done;
            }

            cp = buf;
            *cp = ch;
            size = 1;
            sign = '\0';
            break;
        }

        realsz = dprec > size ? dprec : size;
        if (sign) {
            realsz++;
        }
        else if (flags & HEXPREFIX) {
            realsz += 2;
        }

        if ((flags & (LADJUST | ZEROPAD)) == 0) {
            PAD(width - realsz, blanks);
        }

        if (sign) {
            PRINT(&sign, 1);
        }
        else if (flags & HEXPREFIX) {
            ox[0] = '0';
            ox[1] = ch;
            PRINT(ox, 2);
        }

        if ((flags & (LADJUST | ZEROPAD)) == ZEROPAD) {
            PAD(width - realsz, zeroes);
        }

        PAD(dprec - size, zeroes);

        if ((flags & FPT) == 0) {
            PRINT(cp, size);
        }
        else {
            if (ch >= 'f') {
                if (_fpvalue == 0) {
                    PRINT("0", 1);
                    if (expt < ndig || (flags & ALT) != 0) {
                        PRINT(decimal_point, 1);
                        PAD(ndig - 1, zeroes);
                    }
                }
                else if (expt <= 0) {
                    PRINT("0", 1);
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    if (expt || ndig) {
                        PRINT(decimal_point, 1);
                        PAD(-expt, zeroes);
                        PRINT(cp, ndig);
                    }
#else
                    if (ndig) {
                        PRINT(decimal_point, 1);
                        PAD(-expt, zeroes);
                        PRINT(cp, ndig);
                    }
#endif
                }
                else if (expt >= ndig) {
                    PRINT(cp, ndig);
                    PAD(expt - ndig, zeroes);
                    if (flags & ALT) {
                        PRINT(".", 1);
                    }
                }
                else {
                    PRINT(cp, expt);
                    cp += expt;
                    PRINT(".", 1);
                    PRINT(cp, ndig - expt);
                }
            }
            else {
                if (ndig > 1 || flags & ALT) {
                    ox[0] = *cp++;
                    ox[1] = '.';
                    PRINT(ox, 2);
                    if (_fpvalue) {
                        PRINT(cp, ndig - 1);
                    }
                    else {
                        PAD(ndig - 1, zeroes);
                    }
                }
                else {
                    PRINT(cp, 1);
                }

                PRINT(expstr, expsize);
            }
        }

        if (flags & LADJUST) {
            PAD(width - realsz, blanks);
        }

        ret += width > realsz ? width : realsz;

        FLUSH();
    }
done:
    FLUSH();
error:
    return (__sferror(fp) ? EOF : ret);
}

extern char* _dtoa_r(struct _reent*, double, int, int, int*, int*, char**);

static char* cvt(struct _reent* data, double value, int ndigits, int flags, char* sign, int* decpt, int ch, int* length)
{
    int mode, dsgn;
    char* digits;
    char* bp;
    char* rve;
    union double_union tmp;

    if (ch == 'f') {
        mode = 3;
    }
    else {
        if (ch == 'e' || ch == 'E') {
            ndigits++;
        }

        mode = 2;
    }

    tmp.d = value;

    if (word0(tmp) & Sign_bit) {
        value = -value;
        *sign = '-';
    }
    else {
        *sign = '\000';
    }

    digits = _dtoa_r(data, value, mode, ndigits, decpt, &dsgn, &rve);

    if ((ch != 'g' && ch != 'G') || flags & ALT) {
        bp = digits + ndigits;
        if (ch == 'f') {
            if (*digits == '0' && value) {
                *decpt = -ndigits + 1;
            }

            bp += *decpt;
        }

        if (value == 0) {
            rve = bp;
        }

        while (rve < bp) {
            *rve++ = '0';
        }
    }

    *length = rve - digits;
    return (digits);
}

static int exponent(char* p0, int exp, int fmtch)
{
    char* p;
    char* t;
    char expbuf[MAXEXP];

    p = p0;
    *p++ = fmtch;
    if (exp < 0) {
        exp = -exp;
        *p++ = '-';
    }
    else {
        *p++ = '+';
    }

    t = expbuf + MAXEXP;
    if (exp > 9) {
        do {
            *--t = to_char(exp % 10);
        } while ((exp /= 10) > 9);
        *--t = to_char(exp);
        for (; t < expbuf + MAXEXP; *p++ = *t++) {
        }
    }
    else {
        *p++ = '0';
        *p++ = to_char(exp);
    }

    return (p - p0);
}
