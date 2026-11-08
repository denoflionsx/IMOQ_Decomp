float fabsf(float x)
{
    union {
        float value;
        unsigned int word;
    } shape;

    shape.value = x;
    shape.word &= 0x7FFFFFFF;
    x = shape.value;
    return x;
}
