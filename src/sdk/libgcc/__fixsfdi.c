extern unsigned long long __fixunssfdi(float a);

long long __fixsfdi(float a)
{
    if (a < 0) {
        return -__fixunssfdi(-a);
    }

    return __fixunssfdi(a);
}
