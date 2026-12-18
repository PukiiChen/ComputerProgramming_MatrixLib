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

float* matrixMultiply3x3(float* A, float* B)
{
    if (A == NULL || B == NULL)
        return NULL;

    float* C = (float*)malloc(9 * sizeof(float));
    if (C == NULL)
        return NULL;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            float sum = 0.0f;
            for (int k = 0; k < 3; k++)
                sum += A[i * 3 + k] * B[k * 3 + j];
            C[i * 3 + j] = sum;
        }
    }

    return C;
}

float* transpose(float* A, int rows, int cols)
{
    if (A == NULL || rows <= 0 || cols <= 0)
        return NULL;

    float* T = (float*)malloc((size_t)rows * cols * sizeof(float));
    if (T == NULL)
        return NULL;

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            T[j * rows + i] = A[i * cols + j];

    return T;
}