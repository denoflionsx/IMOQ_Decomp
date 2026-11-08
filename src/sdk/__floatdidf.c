double __floatdidf(long long value)
{
    double result;

    result = (int)(value >> 32);
    result *= 65536.0;
    result *= 65536.0;
    result += (unsigned int)(value & 0xFFFFFFFFULL);
    return result;
}
