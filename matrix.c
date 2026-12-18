#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

/* 取得扣除第 row 列、第 col 行後的 (n-1)x(n-1) 子矩陣 */
static void getMinor(float* A, float* minor, int n, int row, int col)
{
    int k = 0;

    for (int i = 0; i < n; i++)
    {
        if (i == row)
            continue;
        for (int j = 0; j < n; j++)
        {
            if (j == col)
                continue;
            minor[k++] = A[i * n + j];
        }
    }
}

/* 計算 n x n 矩陣的行列式（遞迴，以第一列展開） */
static int determinant(float* A, int n, double* det)
{
    if (A == NULL || n <= 0 || det == NULL)
        return 0;

    if (n == 1)
    {
        *det = A[0];
        return 1;
    }

    if (n == 2)
    {
        *det = (double)A[0] * A[3] - (double)A[1] * A[2];
        return 1;
    }

    int m = n - 1;
    float* minor = (float*)malloc((size_t)m * m * sizeof(float));
    if (minor == NULL)
        return 0;

    *det = 0.0;
    for (int j = 0; j < n; j++)
    {
        getMinor(A, minor, n, 0, j);
        double subDet;
        if (!determinant(minor, m, &subDet))
        {
            free(minor);
            return 0;
        }
        *det += ((j % 2 == 0) ? 1.0 : -1.0) * (double)A[j] * subDet;
    }

    free(minor);
    return 1;
}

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
    if (A == NULL || rows != 3 || cols != 3)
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

/* 簡易版 pseudo-inverse：
 * 對可逆的方陣，Moore-Penrose 逆矩陣即為其一般逆矩陣，
 * 因此直接以 inverseMatrix3x3 計算；奇異矩陣或非 3x3 則回傳 NULL。
 * （完整 SVD 版可留待後續擴充。） */
float* pseudoInverse(float* A, int rows, int cols)
{
    if (A == NULL || rows != cols || rows != 3)
        return NULL;

    return inverseMatrix3x3(A, rows, cols);
}