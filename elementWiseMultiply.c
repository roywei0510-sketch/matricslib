#include <stddef.h>
#include <stdlib.h>

#include "matrix.h"

float* elementWiseMultiply(float* A, float* B, int rows, int cols)
{
    size_t element_count;
    float* result;
    size_t i;

    if (A == NULL || B == NULL || rows <= 0 || cols <= 0) {
        return NULL;
    }

    if ((size_t)rows > (size_t)-1 / (size_t)cols) {
        return NULL;
    }

    element_count = (size_t)rows * (size_t)cols;
    if (element_count > (size_t)-1 / sizeof(float)) {
        return NULL;
    }

    result = (float*)malloc(element_count * sizeof(float));
    if (result == NULL) {
        return NULL;
    }

    for (i = 0; i < element_count; ++i) {
        result[i] = A[i] * B[i];
    }

    return result;
}