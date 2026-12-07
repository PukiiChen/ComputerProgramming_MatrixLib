#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>
float* determinant2x2(float* A)
{
    float* det = (float*)malloc(sizeof(float));
    *det = A[0] * A[3] - A[1] * A[2];
    return det;
}
float* determinant3x3(float* A)
{
    float* det = (float*)malloc(sizeof(float));
    *det = A[0] * (A[4] * A[8] - A[5] * A[7]) - A[1] * (A[3] * A[8] - A[5] * A[6]) + A[2] * (A[3] * A[7] - A[4] * A[6]);
    return det;
}
float* adjoint(float* A, int rows, int cols)
{
    if (A == NULL || rows != cols || rows <= 0)
        return NULL;

    int n = rows;

    if ((size_t)n > SIZE_MAX / sizeof(float) / (size_t)n)
        return NULL;

    float* adj = malloc((size_t)n * n * sizeof(float));

    if (adj == NULL)
        return NULL;

    if (n == 1)
    {
        adj[0] = 1.0f;
        return adj;
    }

    int m = n - 1;

    if ((size_t)m > SIZE_MAX / sizeof(float) / (size_t)m)
    {
        free(adj);
        return NULL;
    }

    float* minor = malloc((size_t)m * m * sizeof(float));

    if (minor == NULL)
    {
        free(adj);
        return NULL;
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            double det;

            // 取得子矩陣
            getMinor(A, minor, n, i, j);

            // 計算 Cofactor
            if (!determinant(minor, m, &det))
            {
                free(minor);
                free(adj);
                return NULL;
            }

            if ((i + j) % 2 != 0)
                det = -det;

            // Cofactor Matrix 的轉置
            adj[j * n + i] = (float)det;
        }
    }

    free(minor);

    return adj;
}
float* inverseMatrix3x3(float* A, int rows, int cols)
{
    if (rows != 3 || cols != 3)
        return NULL;

    float* det = determinant3x3(A);
    if (det == NULL)
        return NULL;

    if (*det == 0)
    {
        free(det);
        return NULL;
    }

    float* adj = adjoint(A, rows, cols);
    if (adj == NULL)
    {
        free(det);
        return NULL;
    }

    float* inv = malloc(rows * cols * sizeof(float));
    if (inv == NULL)
    {
        free(det);
        free(adj);
        return NULL;
    }

    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            inv[i * cols + j] = adj[i * cols + j] / *det;
        }
    }

    free(det);
    free(adj);

    return inv;
}