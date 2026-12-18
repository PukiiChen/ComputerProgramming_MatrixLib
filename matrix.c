#include "matrix.h"
#include <stdlib.h>

float* matrixAddition(float* A, float* B, int rows, int cols)
{
    if (A == NULL || B == NULL || rows <= 0 || cols <= 0)
        return NULL;

    float* C = (float*)malloc((size_t)rows * cols * sizeof(float));
    if (C == NULL)
        return NULL;

    for (int i = 0; i < rows * cols; i++)
        C[i] = A[i] + B[i];

    return C;
}

float* elementWiseMultiplication(float* A, float* B, int rows, int cols)
{
    if (A == NULL || B == NULL || rows <= 0 || cols <= 0)
        return NULL;

    float* C = (float*)malloc((size_t)rows * cols * sizeof(float));
    if (C == NULL)
        return NULL;

    for (int i = 0; i < rows * cols; i++)
        C[i] = A[i] * B[i];

    return C;
}