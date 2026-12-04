#ifndef MATRIX_H
#define MATRIX_H


float* matrixAddition(float* A, float* B, int rows, int cols);
float* elementWiseMultiplication(float* A, float* B, int rows, int cols);
float* transpose(float* A, int rows, int cols);
float* matrixMultiply3x3(float* A, float* B);
float* determinant2x2(float* A);
float* determinant3x3(float* A);
float* adjoiont(float* A, int rows, int cols);
float* inverseMatrix3x3(float* A, int rows, int cols);
float* pseudoInverse(float* A, int rows, int cols);


#endif // MATRIX_H