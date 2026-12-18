#include "matrix.h"
#include <stdlib.h>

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