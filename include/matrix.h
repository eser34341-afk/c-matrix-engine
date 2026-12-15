#ifndef MATRIX_H
#define MATRIX_H

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

typedef struct
{
    int rows;
    int cols;
    double *data;
} Matrix;

Matrix matrix_create(int rows, int cols);
void matrix_free(Matrix *m);
void matrix_set(Matrix *m, int row, int col, double value);
double matrix_get(const Matrix *m, int row, int col);
void matrix_print(const Matrix *m);
Matrix matrix_multiply_naive(const Matrix *A, const Matrix *B);
Matrix matrix_multiply_cache_friendly(const Matrix *A, const Matrix *B);
void matrix_fill_random(Matrix *m);
Matrix matrix_multiply_tiled(const Matrix *A, const Matrix *B, int block_size);
Matrix matrix_copy(const Matrix *src);
Matrix matrix_solve_gauss(const Matrix *A, const Matrix *b);

#endif