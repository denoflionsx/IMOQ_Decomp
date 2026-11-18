#line 2 "C:\\CodeWarrior\\PS2 Support\\gcc_wrapper.c"
// Adapted from recvx-decomp. Copyright (c) 2024-2026 AshfordFamily.
// MIT license: licenses/recvx-MIT.txt.

#ifdef __cplusplus
extern "C" {
#endif

// CodeWarrior calls this bridge when it links against the GCC runtime.
// Its exported conversion entry points take unsigned inputs, while the
// corresponding GCC routines convert signed integers.

// Conversion and comparison entry points

float _f_ulltof(unsigned long long ul);
double _d_utod(unsigned int ui);

int _dpfeq(double left, double right);
int _dpfne(double left, double right);
int _dpflt(double left, double right);
int _dpfle(double left, double right);
int _dpfgt(double left, double right);
int _dpfge(double left, double right);


// GCC runtime entry points

// __floatdisf and __floatdidf take the same 64-bit register value. Their
// results have single and double precision, respectively.

extern float __floatdisf(unsigned long long ul);

extern double __floatdidf(unsigned long long ul);
extern int dpcmp(double left, double right);

float _f_ulltof(unsigned long long ul)
{
    signed long long sl = (signed long long)ul;

    if (sl > 0) {
        return __floatdisf(ul);
    }
    float f = __floatdisf((ul >> 1) | (ul & 1));
    return f + f;

}


double _d_ulltod(unsigned long long ul)
{
    signed long long sl = (signed long long)ul;

    if (sl > 0) {
        return __floatdidf(ul);
    }
    double d = __floatdidf((ul >> 1) | (ul & 1));
    return d + d;

}

double _d_utod(unsigned int ui)
{
    return _d_ulltod(ui);
}


// dpcmp returns the signed ordering of the two double operands.
// CodeWarrior generates a call to a separate predicate for each relation.
// Each predicate returns 0 or 1 in an integer register.

// A direct C comparison of the doubles here would call the predicate
// again. The comparison must operate on the integer result of dpcmp.


int _dpfeq(double left, double right)
{
    return dpcmp(left, right) == 0;
}


int _dpfne(double left, double right)
{
    return dpcmp(left, right) != 0;
}


int _dpflt(double left, double right)
{
    return dpcmp(left, right) < 0;
}


int _dpfle(double left, double right)
{
    return dpcmp(left, right) <= 0;
}


int _dpfgt(double left, double right)
{
    return dpcmp(left, right) > 0;
}


int _dpfge(double left, double right)
{
    return dpcmp(left, right) >= 0;
}

#ifdef __cplusplus
}
#endif
