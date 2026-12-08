#include <stdio.h>
#include <stdlib.h>
#include "matrix.h"

float* matrixDET3x3(float* A, int n) {
    // 1. 動態配置 1 個 float 的空間來存結果
    float* result = (float*)malloc(sizeof(float));
    if (result == NULL) {
        return NULL;
    }

    // 3x3 矩陣在一維陣列中的索引對應：
    // [ A[0], A[1], A[2] ]
    // [ A[3], A[4], A[5] ]
    // [ A[6], A[7], A[8] ]

    // 2. 拆解出三個 2x2 子矩陣（沿第一列展開）
    float sub1[4] = {A[4], A[5], A[7], A[8]};
    float sub2[4] = {A[3], A[5], A[6], A[8]};
    float sub3[4] = {A[3], A[4], A[6], A[7]};

    // 3. 呼叫上一步寫好的 matrixDET2x2 計算各子行列式
    float* det1 = matrixDET2x2(sub1, 2);
    float* det2 = matrixDET2x2(sub2, 2);
    float* det3 = matrixDET2x2(sub3, 2);

    // 4. 計算 3x3 行列式公式：+ A[0]*det1 - A[1]*det2 + A[2]*det3
    if (det1 != NULL && det2 != NULL && det3 != NULL) {
        *result = A[0] * (*det1) - A[1] * (*det2) + A[2] * (*det3);
    }

    // 5. 釋放剛才呼叫 matrixDET2x2 時動態配置的暫存記憶體（避免 Memory Leak）
    free(det1);
    free(det2);
    free(det3);

    return result;
}