unsigned long long __fixunssfdi(float original_a)
{
    double a = original_a;
    double b;
    unsigned long long v;

    if (a < 0) {
        return 0;
    }

    b = a / 4294967296.0;
    v = (unsigned int)b;
    v <<= 32;
    a -= (double)v;
    if (a < 0) {
        v -= (unsigned int)(-a);
    }
    else {
        v += (unsigned int)a;
    }

    return v;
}
