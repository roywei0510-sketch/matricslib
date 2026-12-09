#include "matrix.h"

#include <stdlib.h>

float* matrixADD(float* A, float* B, int rows, int cols)
{
    if (A == NULL || B == NULL || rows <= 0 || cols <= 0)
    {
        return NULL;
    }

    float* result = (float*)malloc((size_t)rows * (size_t)cols * sizeof(float));
    if (result == NULL)
    {
        return NULL;
    }

    for (int i = 0; i < rows * cols; i++)
    {
        result[i] = A[i] + B[i];
    }

    return result;
}