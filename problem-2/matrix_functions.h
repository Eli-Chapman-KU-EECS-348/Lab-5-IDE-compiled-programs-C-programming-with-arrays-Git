#ifndef MATRIX_FUNCTIONS_H
#define MATRIX_FUNCTIONS_H

#include <stdbool.h>

#define SIZE 5

void printMatrix(int matrix[SIZE][SIZE]);

bool addMatrices(int m1[SIZE][SIZE], int m2[SIZE][SIZE], int result[SIZE][SIZE]);

bool multiplyMatrices(int m1[SIZE][SIZE], int m2[SIZE][SIZE], int result[SIZE][SIZE]);

void transposeMatrix(int matrix[SIZE][SIZE], int result[SIZE][SIZE]);

#endif
