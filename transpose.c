#include <stddef.h>
#include <stdlib.h>

#include "matrix.h"

float* transpose(float* A, int rows, int cols)
{
    size_t element_count;
    float* result;
    int row;
    int col;

    if (A == NULL || rows <= 0 || cols <= 0) {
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

    for (row = 0; row < rows; ++row) {
        for (col = 0; col < cols; ++col) {
            result[(size_t)col * (size_t)rows + (size_t)row] =
                A[(size_t)row * (size_t)cols + (size_t)col];
        }
    }

    return result;
}