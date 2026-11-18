#line 2 "C:\\CodeWarrior\\PS2 Support\\gcc_wrapper.c"
// Adapted from recvx-decomp. Copyright (c) 2024-2026 AshfordFamily.
// MIT license: licenses/recvx-MIT.txt.

#ifdef __cplusplus
extern "C" {
#endif

extern float __floatdisf(unsigned long long ul);
extern int dpcmp(double left, double right);

float _f_ulltof(unsigned long long ul)
{
    signed long long sl = (signed long long)ul;

    if (sl > 0) {
        return __floatdisf(ul);
    }
    else {
        float f = __floatdisf((ul >> 1) | (ul & 1));

        return f + f;
    }
}

int _dpflt(double left, double right)
{
    return dpcmp(left, right) < 0;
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
