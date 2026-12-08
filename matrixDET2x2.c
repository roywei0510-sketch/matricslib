//生成2x2矩阵的行列式
#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"

float* matrixDET2x2(float* A, int n) {
    // 1. 動態配置 1 個 float 的空間來存結果（配合 matrix.h 的 float* 回傳型別）
    float* result = (float*)malloc(sizeof(float));
    if (result == NULL) {
        return NULL;
    }

    // 2. 計算 2x2 行列式：A 是一維陣列，對應位置為 [0][0]=A[0], [0][1]=A[1], [1][0]=A[2], [1][1]=A[3]
    *result = A[0] * A[3] - A[1] * A[2];

    return result;
}