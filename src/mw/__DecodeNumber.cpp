#include "ExceptionHandler.h"

char* __DecodeSignedNumber(char* stream, int* result)
{
    int first = stream[0];

    if (!(first & 1)) {
        *result = first >> 1;
        return stream + 1;
    }

    unsigned int second = (unsigned char)stream[1];
    if (!(first & 2)) {
        *result = ((first >> 2) << 8) | second;
        return stream + 2;
    }

    unsigned int third = (unsigned char)stream[2];
    if (!(first & 4)) {
        *result = ((first >> 3) << 16) | (second << 8) | third;
        return stream + 3;
    }

    *result = ((first >> 3) << 24) | (second << 16) | (third << 8) | (unsigned char)stream[3];
    return stream + 4;
}

char* __DecodeUnsignedNumber(char* stream, unsigned int* result)
{
    // Low bits select a 1- to 4-byte encoding
    unsigned int first = (unsigned char)stream[0];
    if (!(first & 1)) {
        *result = first >> 1;
        return stream + 1;
    }

    unsigned int second = (unsigned char)stream[1];
    if (!(first & 2)) {
        *result = ((first >> 2) << 8) | second;
        return stream + 2;
    }

    unsigned int third = (unsigned char)stream[2];
    if (!(first & 4)) {
        *result = ((first >> 3) << 16) | (second << 8) | third;
        return stream + 3;
    }

    *result = ((first >> 3) << 24) | (second << 16) | (third << 8) | (unsigned char)stream[3];
    return stream + 4;
}
