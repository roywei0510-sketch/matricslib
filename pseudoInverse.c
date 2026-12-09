#include <float.h>
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include "matrix.h"

static void diagonalize_symmetric(double* A, double* eigenvectors, int n) {
    for (int i = 0; i < n; i++) {
        eigenvectors[i * n + i] = 1.0;
    }

    for (int iteration = 0; iteration < 50 * n * n; iteration++) {
        int p = 0;
        int q = 0;
        double max_off_diagonal = 0.0;
        double max_diagonal = 0.0;

        for (int r = 0; r < n; r++) {
            double diagonal = fabs(A[r * n + r]);
            if (diagonal > max_diagonal) {
                max_diagonal = diagonal;
            }

            for (int c = r + 1; c < n; c++) {
                double value = fabs(A[r * n + c]);
                if (value > max_off_diagonal) {
                    max_off_diagonal = value;
                    p = r;
                    q = c;
                }
            }
        }

        if (max_off_diagonal <= DBL_EPSILON * max_diagonal) {
            break;
        }

        double apq = A[p * n + q];
        double tau = (A[q * n + q] - A[p * n + p]) / (2.0 * apq);
        double t = (tau >= 0.0 ? 1.0 : -1.0) /
            (fabs(tau) + sqrt(1.0 + tau * tau));
        double cosine = 1.0 / sqrt(1.0 + t * t);
        double sine = t * cosine;
        double app = A[p * n + p];
        double aqq = A[q * n + q];

        A[p * n + p] = app - t * apq;
        A[q * n + q] = aqq + t * apq;
        A[p * n + q] = 0.0;
        A[q * n + p] = 0.0;

        for (int k = 0; k < n; k++) {
            if (k != p && k != q) {
                double akp = A[k * n + p];
                double akq = A[k * n + q];
                A[k * n + p] = cosine * akp - sine * akq;
                A[p * n + k] = A[k * n + p];
                A[k * n + q] = sine * akp + cosine * akq;
                A[q * n + k] = A[k * n + q];
            }

            double vkp = eigenvectors[k * n + p];
            double vkq = eigenvectors[k * n + q];
            eigenvectors[k * n + p] = cosine * vkp - sine * vkq;
            eigenvectors[k * n + q] = sine * vkp + cosine * vkq;
        }
    }
}

float* pseudoInverse(float* A, int rows, int cols) {
    if (A == NULL || rows <= 0 || cols <= 0 ||
        (size_t)rows > SIZE_MAX / (size_t)cols) {
        return NULL;
    }

    int dimension = rows < cols ? rows : cols;
    size_t matrix_size = (size_t)dimension * (size_t)dimension;
    size_t result_size = (size_t)rows * (size_t)cols;
    if (matrix_size > SIZE_MAX / sizeof(double) ||
        result_size > SIZE_MAX / sizeof(float)) {
        return NULL;
    }

    double* gram = (double*)calloc(matrix_size, sizeof(double));
    double* eigenvectors = (double*)calloc(matrix_size, sizeof(double));
    float* result = (float*)calloc(result_size, sizeof(float));
    if (gram == NULL || eigenvectors == NULL || result == NULL) {
        free(gram);
        free(eigenvectors);
        free(result);
        return NULL;
    }

    if (rows >= cols) {
        for (int r = 0; r < cols; r++) {
            for (int c = r; c < cols; c++) {
                double sum = 0.0;
                for (int k = 0; k < rows; k++) {
                    sum += (double)A[k * cols + r] * A[k * cols + c];
                }
                gram[r * cols + c] = sum;
                gram[c * cols + r] = sum;
            }
        }
    } else {
        for (int r = 0; r < rows; r++) {
            for (int c = r; c < rows; c++) {
                double sum = 0.0;
                for (int k = 0; k < cols; k++) {
                    sum += (double)A[r * cols + k] * A[c * cols + k];
                }
                gram[r * rows + c] = sum;
                gram[c * rows + r] = sum;
            }
        }
    }

    diagonalize_symmetric(gram, eigenvectors, dimension);

    double max_eigenvalue = 0.0;
    for (int i = 0; i < dimension; i++) {
        if (gram[i * dimension + i] > max_eigenvalue) {
            max_eigenvalue = gram[i * dimension + i];
        }
    }
    double eigenvalue_threshold =
        max_eigenvalue * FLT_EPSILON * (rows > cols ? rows : cols);

    if (rows >= cols) {
        for (int r = 0; r < cols; r++) {
            for (int c = 0; c < rows; c++) {
                double sum = 0.0;
                for (int eigen = 0; eigen < cols; eigen++) {
                    double eigenvalue = gram[eigen * cols + eigen];
                    if (eigenvalue > eigenvalue_threshold) {
                        double projection = 0.0;
                        for (int k = 0; k < cols; k++) {
                            projection += eigenvectors[k * cols + eigen] *
                                A[c * cols + k];
                        }
                        sum += eigenvectors[r * cols + eigen] *
                            projection / eigenvalue;
                    }
                }
                result[r * rows + c] = (float)sum;
            }
        }
    } else {
        for (int r = 0; r < cols; r++) {
            for (int c = 0; c < rows; c++) {
                double sum = 0.0;
                for (int eigen = 0; eigen < rows; eigen++) {
                    double eigenvalue = gram[eigen * rows + eigen];
                    if (eigenvalue > eigenvalue_threshold) {
                        double projection = 0.0;
                        for (int k = 0; k < rows; k++) {
                            projection += eigenvectors[k * rows + eigen] *
                                A[k * cols + r];
                        }
                        sum += projection * eigenvectors[c * rows + eigen] /
                            eigenvalue;
                    }
                }
                result[r * rows + c] = (float)sum;
            }
        }
    }

    free(gram);
    free(eigenvectors);
    return result;
}