#include "eekernel.h"
#include "deci2.h"
#include "ee_stdarg.h"
#include "types.h"

typedef void (*PutcharFn)(int c);

static char linebuf[128];
static int count __attribute__((section(".data"))) = 0;

void kprintf(char* fmt, ...);

static int kputchar(int c)
{
    upointer base;

    // Wait for UART transmit FIFO space
    do {
        base = 0x10000000;
    } while (*(volatile unsigned int*)(base | 0xF130) & 0x8000);

    *(volatile unsigned char*)(base | 0xF180) = c;
    return c;
}

static void deci2Putchar(int c)
{
    int n;

    if (count >= 0x7E) {
        count = 0;
        linebuf[0x7F] = 0;
        kputs(linebuf);
    }

    n = count;
    if (c == 0xA) {
        count = 0;
        linebuf[n] = c;
        linebuf[n + 1] = 0;
        kputs(linebuf);
    }
    else {
        count = n + 1;
        linebuf[n] = c;
    }
}

static void serialPutchar(int c)
{
    if (c == 0xA) {
        kputchar(0xD);
        kputchar(0xA);
    }
    else {
        kputchar(c);
    }
}

static PutcharFn _putchar = serialPutchar;

static int ftoi(unsigned long long a)
{
    unsigned long long m = a;
    long long e;

    e = (long long)((m << 1) >> 53);
    e -= 1075;
    if (e < -53) {
        return 0;
    }

    if (e >= 13) {
        return 9999;
    }

    m = (m << 12) >> 12;
    m |= (unsigned long long)1 << 52;
    if (e < 0) {
        int s;

        e = -e;
        s = e - 2;
        m >>= s;
        if ((m & 3) == 3) {
            m = (m >> 2) + 1;
        }
        else {
            m >>= 2;
        }
    }
    else {
        m <<= e;
    }

    return (int)m;
}

static void printfloat(double v)
{
    double zero = 0.0;
    int e = 0;
    int n;

    if (v < zero) {
        v = zero - v;
        _putchar('-');
    }

    if (v < 0.1) {
        while (v < 0.1) {
            v *= 10.0;
            e--;
        }
    }
    else if (v >= 1.0) {
        while (v >= 1.0) {
            v /= 10.0;
            e++;
        }
    }

    v *= 1000000.0;
    n = ftoi(v);
    kprintf("0.%d", n);
    if (e >= 0) {
        kprintf("e+%d", e);
    }
    else {
        kprintf("e%d", e);
    }
}

// All arguments, floats too, are in 8-byte slots
void _printf(const char* fmt, char* ap)
{
    char buf[32];
    char* digits;
    const char* p;
    char* pad;
    char* t;
    char* q;
    char c;
    int sz;
    int n;
    int m;
    long long val;
    unsigned long long uval;
    unsigned long long d;
    float f;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int intr = DIntr();
#endif

    while (*fmt) {
        c = *fmt;
        pad = 0;
        sz = 0;
        if (c == '%') {
            p = fmt + 1;
        next:
            fmt = p;
            switch (*fmt) {
            case '0':
                n = p[1] - '0';
                m = p[2];
                if ((unsigned char)n < 10) {
                    if ((unsigned int)(m - '0') < 10) {
                        n = n * 10 + (m - '0');
                        if (n >= 32) {
                            n = 31;
                        }

                        fmt = p + 2;
                    }
                    else {
                        fmt = p + 1;
                    }

                    pad = &buf[31 - n];
                    if (n > 0) {
                        p = fmt + 1;
                    fill:
                        buf[31 - n] = '0';
                        n--;
                        if (n > 0) {
                            goto fill;
                        }

                        goto next;
                    }

                    p = fmt + 1;
                    goto next;
                }

                p++;
                goto next;
            case 'l':
                sz = 'l';
                p++;
                goto next;
            case 'h':
                sz = 'h';
                p++;
                goto next;
            case 'o':
                if (sz == 'l') {
                    ap += 8;
                    uval = *(unsigned long long*)(ap - 8);
                }
                else if (sz == 'h') {
                    ap += 8;
                    uval = *(unsigned short*)(ap - 8);
                }
                else {
                    ap += 8;
                    uval = *(unsigned int*)(ap - 8);
                }

                digits = &buf[31];
                *digits = 0;
                if (uval == 0) {
                    *--digits = '0';
                    p++;
                }
                else {
                    p++;
                    do {
                        *--digits = (uval & 7) + '0';
                        uval >>= 3;
                    } while (uval != 0);
                }

                if (pad != 0 && pad < digits) {
                    digits = pad;
                }

                while (*digits) {
                    (*_putchar)(*digits++);
                }
                break;
            case 'x':
                if (sz == 'l') {
                    ap += 8;
                    uval = *(unsigned long long*)(ap - 8);
                }
                else if (sz == 'h') {
                    ap += 8;
                    uval = *(unsigned short*)(ap - 8);
                }
                else {
                    ap += 8;
                    uval = *(unsigned int*)(ap - 8);
                }

                digits = &buf[31];
                *digits = 0;
                if (uval == 0) {
                    *--digits = '0';
                    p++;
                }
                else {
                    p++;
                    do {
                        d = uval & 0xF;
                        if (d < 10) {
                            *--digits = d + '0';
                        }
                        else {
                            *--digits = d + 'a' - 10;
                        }

                        uval >>= 4;
                    } while (uval != 0);
                }

                if (pad != 0 && pad < digits) {
                    digits = pad;
                }

                while (*digits) {
                    (*_putchar)(*digits++);
                }
                break;
            case 'd':
                if (sz == 'l') {
                    ap += 8;
                    val = *(long long*)(ap - 8);
                }
                else if (sz == 'h') {
                    ap += 8;
                    val = *(short*)(ap - 8);
                }
                else {
                    ap += 8;
                    val = *(int*)(ap - 8);
                }

                digits = &buf[31];
                *digits = 0;
                if (val == 0) {
                    *--digits = '0';
                    p++;
                }
                else {
                    if (val < 0) {
                        val = -val;
                        (*_putchar)('-');
                    }

                    while (val != 0) {
                        *--digits = val % 10 + '0';
                        val /= 10;
                    }

                    p++;
                }

                if (pad != 0 && pad < digits) {
                    digits = pad;
                }

                while (*digits) {
                    (*_putchar)(*digits++);
                }
                break;
            case 'u':
                if (sz == 'l') {
                    ap += 8;
                    uval = *(unsigned long long*)(ap - 8);
                }
                else if (sz == 'h') {
                    ap += 8;
                    uval = *(unsigned short*)(ap - 8);
                }
                else {
                    ap += 8;
                    uval = *(unsigned int*)(ap - 8);
                }

                digits = &buf[31];
                *digits = 0;
                if (uval == 0) {
                    *--digits = '0';
                    p++;
                }
                else {
                    p++;
                    while (uval != 0) {
                        *--digits = uval % 10 + '0';
                        uval /= 10;
                    }
                }

                if (pad != 0 && pad < digits) {
                    digits = pad;
                }

                while (*digits) {
                    (*_putchar)(*digits++);
                }
                break;
            case 'e':
            case 'f': {
                ap += 8;
                f = *(float*)(ap - 8);
                if (f == 0.0f) {
                    (*_putchar)('0');
                }
                else {
                    printfloat(f);
                }

                goto skip;
            }
            case 's':
                ap += 8;
                t = *(char**)(ap - 8);
                if (*t == 0) {
                    (*_putchar)('(');
                    (*_putchar)('n');
                    (*_putchar)('u');
                    (*_putchar)('l');
                    (*_putchar)('l');
                    (*_putchar)(')');
                }
                else {
                    q = t;
                    while (*q) {
                        (*_putchar)(*q);
                        q++;
                    }
                }

                goto skip;
            case 'c':
                ap += 8;
                val = *(char*)(ap - 8);
                (*_putchar)(val);
                goto skip;
            default:
                goto skip;
            }
        }
        else {
            p = fmt;
            (*_putchar)(c);
        skip:
            p++;
        }

        fmt = p;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (intr) {
        EIntr();
    }
#endif
}

void kprintf(char* fmt, ...)
{
    va_list va;

    va_start(va, fmt);
    _printf(fmt, va);
    va_end(va);
}

void scePrintf(const char* fmt, ...)
{
    va_list va;
    PutcharFn save = _putchar;

    va_start(va, fmt);

    _putchar = deci2Putchar;
    _printf(fmt, va);
    va_end(va);
    _putchar = save;
}
