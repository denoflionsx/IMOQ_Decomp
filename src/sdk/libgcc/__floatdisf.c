float __floatdisf(long long value)
{
    double result;

    if (value <= -(1LL << 53) || value >= (1LL << 53)) {
        if (value & 0x7FF) {
            value |= 0x800;
        }
    }

    result = (int)(value >> 32);
    result *= 65536.0;
    result *= 65536.0;
    result += (unsigned int)(value & 0xFFFFFFFFULL);
    return result;
}
