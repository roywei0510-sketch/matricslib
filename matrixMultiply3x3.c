#include <stdlib.h>
#include "matrix.h"

float* matrixMultiply3x3(float* A, float* B, int rows_A, int cols_A, int cols_B) {
   
    float* C = (float*)malloc(rows_A * cols_B * sizeof(float));
    if (C == NULL) {
        return NULL;
    }

    
    for (int i = 0; i < rows_A; i++) {
        for (int j = 0; j < cols_B; j++) {
            float sum = 0.0f;
            for (int k = 0; k < cols_A; k++) {
                sum += A[i * cols_A + k] * B[k * cols_B + j];
            }
            C[i * cols_B + j] = sum;
        }
    }

    return C;
}