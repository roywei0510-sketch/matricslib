#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include "matrix.h"

float* matrixINV3x3(float* A, int n) {
    // 1. 呼叫前面寫好的 matrixDET3x3 計算行列式
    float* det_ptr = matrixDET3x3(A, 3);
    if (det_ptr == NULL) {
        return NULL;
    }

    float det = *det_ptr;
    free(det_ptr); // 取得數值後立即釋放暫存指標

    // 2. 檢查行列式是否為 0（不可逆矩陣，浮點數用極小值判斷避免誤差）
    if (fabs(det) < 1e-6) {
        return NULL;
    }

    // 3. 呼叫前面寫好的 adjoint 計算伴隨矩陣
    float* adj = adjoint(A, 3);
    if (adj == NULL) {
        return NULL;
    }

    // 4. 動態配置 3x3 空間存放反矩陣結果
    float* inv = (float*)malloc(9 * sizeof(float));
    if (inv == NULL) {
        free(adj);
        return NULL;
    }

    // 5. 公式：A^(-1) = (1 / det(A)) * Adj(A)
    for (int i = 0; i < 9; i++) {
        inv[i] = adj[i] / det;
    }

    // 6. 釋放伴隨矩陣的暫存記憶體
    free(adj);

    return inv;
}