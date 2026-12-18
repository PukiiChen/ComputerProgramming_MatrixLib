#include "matrix.h"
#include <stdlib.h>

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