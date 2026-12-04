#ifndef matrix_h
#define matrix_h

float* matrixADD(float* A, float* B, int rows, int cols);
float* elementWiseMultiply(float* A, float* B, int rows, int cols);
float* transpose(float* A, int rows, int cols);
float* matrixMultiply3x3(float* A, float* B, int rows_A, int cols_A, int cols_B);
float* matrixDET2x2(float* A, int n);
float* matrixDET3x3(float* A, int n);
float* adjoint(float* A, int n);
float* matrixINV3x3(float* A, int n);
float* pseudoInverse(float* A, int rows, int cols);
float* matrixInverse(float* A, int n);





#endif // matrix_h