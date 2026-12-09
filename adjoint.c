#include <stdlib.h>
#include <stdio.h>
#include "matrix.h"

// 內部輔助函式：提取去掉第 skip_row 列與 skip_col 行後的 2x2 子矩陣並計算行列式
static float get_minor_det(float* A, int skip_row, int skip_col) {
    float sub[4];
    int idx = 0;

    for (int r = 0; r < 3; r++) {
        if (r == skip_row) continue;
        for (int c = 0; c < 3; c++) {
            if (c == skip_col) continue;
            sub[idx++] = A[r * 3 + c];
        }
    }

    // 呼叫你前面寫好的 matrixDET2x2
    float* det_ptr = matrixDET2x2(sub, 2);
    float val = 0.0f;
    if (det_ptr != NULL) {
        val = *det_ptr;
        free(det_ptr); // 記得釋放暫存記憶體，避免 Memory Leak
    }
    return val;
}

float* adjoint(float* A, int n) {
    // 動態配置 3x3 (9個 float) 的空間來存放伴隨矩陣
    float* adj = (float*)malloc(9 * sizeof(float));
    if (adj == NULL) {
        return NULL;
    }

    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            // 1. 計算子行列式
            float minor = get_minor_det(A, r, c);

            // 2. 乘上正負號 (-1)^(r + c) 得到餘因子 (Cofactor)
            float sign = ((r + c) % 2 == 0) ? 1.0f : -1.0f;
            float cofactor = sign * minor;

            // 3. 轉置存入：原本 (r, c) 的餘因子，要放到伴隨矩陣的 (c, r) 位置
            adj[c * 3 + r] = cofactor;
        }
    }

    return adj;
}