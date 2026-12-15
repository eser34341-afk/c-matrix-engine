#include "matrix.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

Matrix matrix_create(int rows, int cols)
{
    Matrix m;
    m.cols = cols;
    m.rows = rows;
    m.data = (double *)malloc(rows * cols * sizeof(double));
    return m;
}

void matrix_free(Matrix *m)
{
    if (m == NULL)
        return;
    free(m->data);
    m->data = NULL;
    m->rows = 0;
    m->cols = 0;
}

void matrix_set(Matrix *m, int row, int col, double value)
{
    if (m == NULL || m->data == NULL)
    {
        printf("This value is not exist\n");
        return;
    }
    if (col >= m->cols || col < 0)
    {
        printf("The column is wrong\n");
        return;
    }
    if (row >= m->rows || row < 0)
    {
        printf("The row is wrong\n");
        return;
    }
    m->data[row * m->cols + col] = value;
}

double matrix_get(const Matrix *m, int row, int col)
{
    if (m == NULL || m->data == NULL)
    {
        printf("This value is not exist\n");
        return 0.0;
    }
    if (col >= m->cols || col < 0)
    {
        printf("The column is wrong\n");
        return 0.0;
    }
    if (row >= m->rows || row < 0)
    {
        printf("The row is wrong\n");
        return 0.0;
    }
    return m->data[row * m->cols + col];
}

void matrix_print(const Matrix *m)
{
    if (m == NULL || m->data == NULL)
    {
        printf("This value is not exist\n");
        return;
    }
    int i, j;
    for (i = 0; i < m->rows; i++)
    {
        for (j = 0; j < m->cols; j++)
        {

            printf("%8.2f", matrix_get(m, i, j));
        }
        printf("\n");
    }
}

Matrix matrix_multiply_naive(const Matrix *A, const Matrix *B)
{
    if (A == NULL || B == NULL || A->cols != B->rows)
    {
        printf("Matrices are not suitable for multiplication\n");
        Matrix m = {0, 0, NULL};
        return m;
    }
    Matrix C = matrix_create(A->rows, B->cols);
    int i, j, k;
    for (i = 0; i < A->rows * B->cols; i++)
    {
        C.data[i] = 0.0;
    }
    for (i = 0; i < A->rows; i++)
    {
        for (j = 0; j < B->cols; j++)
        {
            for (k = 0; k < A->cols; k++)
            {
                C.data[B->cols * i + j] += A->data[A->cols * i + k] * B->data[B->cols * k + j];
            }
        }
    }

    return C;
}

Matrix matrix_multiply_cache_friendly(const Matrix *A, const Matrix *B)
{
    if (A == NULL || B == NULL || A->cols != B->rows)
    {
        printf("Matrices are not suitable for multiplication\n");
        Matrix m = {0, 0, NULL};
        return m;
    }
    Matrix C = matrix_create(A->rows, B->cols);
    int i, j, k;
    for (i = 0; i < A->rows * B->cols; i++)
    {
        C.data[i] = 0.0;
    }

    for (i = 0; i < A->rows; i++)
    {
        for (k = 0; k < A->cols; k++)
        {
            double a_ik = A->data[A->cols * i + k];
            for (j = 0; j < B->cols; j++)
            {
                C.data[B->cols * i + j] += a_ik * B->data[B->cols * k + j];
            }
        }
    }

    return C;
}

void matrix_fill_random(Matrix *m)
{
    if (m == NULL || m->data == NULL)
    {
        printf("This value is not exist\n");
        return;
    }
    int i;

    for (i = 0; i < m->rows * m->cols; i++)
    {
        double random_value = ((double)rand() / RAND_MAX);
        m->data[i] = random_value;
    }
}

Matrix matrix_multiply_tiled(const Matrix *A, const Matrix *B, int block_size)
{
    if (A == NULL || B == NULL || A->cols != B->rows || block_size <= 0)
    {
        printf("Matrices are not suitable for multiplication\n");
        Matrix m = {0, 0, NULL};
        return m;
    }
    int i, ii, j, jj, k, kk;
    Matrix C = matrix_create(A->rows, B->cols);
    for (i = 0; i < A->rows * B->cols; i++)
    {
        C.data[i] = 0.0;
    }
    for (ii = 0; A->rows > ii; ii += block_size)
    {
        int i_max = (ii + block_size < A->rows) ? (ii + block_size) : A->rows;
        for (kk = 0; A->cols > kk; kk += block_size)
        {
            int k_max = (kk + block_size < A->cols) ? (kk + block_size) : A->cols;
            for (jj = 0; B->cols > jj; jj += block_size)
            {
                int j_max = (jj + block_size < B->cols) ? (jj + block_size) : B->cols;
                for (i = ii; i < i_max; i++)
                {

                    for (k = kk; k < k_max; k++)
                    {
                        double a_ik = A->data[A->cols * i + k];
                        for (j = jj; j < j_max; j++)
                        {
                            C.data[B->cols * i + j] += a_ik * B->data[B->cols * k + j];
                        }
                    }
                }
            }
        }
    }

    return C;
}
Matrix matrix_copy(const Matrix *src)
{
    if (src == NULL || src->data == NULL)
    {
        Matrix m = {0, 0, NULL};
        return m;
    }
    int i;
    Matrix m = matrix_create(src->rows, src->cols);
    for (i = 0; i < (src->cols * src->rows); i++)
    {
        m.data[i] = src->data[i];
    }
    return m;
}

Matrix matrix_solve_gauss(const Matrix *A, const Matrix *b)
{
    if (A == NULL || b == NULL || b->data == NULL || A->cols != A->rows || A->rows != b->rows || A->data == NULL || b->cols != 1)
    {
        Matrix m = {0, 0, NULL};
        return m;
    }
    Matrix U = matrix_copy(A);
    Matrix rhs = matrix_copy(b);
    int i, j;

    for (j = 0; j < U.cols; j++)
    {
        int max_row = j;
        for (i = j; i < U.rows; i++)
        {
            max_row = (fabs(U.data[max_row * U.cols + j]) < fabs(U.data[i * U.cols + j])) ? i : max_row;
        }
        if (fabs(U.data[max_row * U.cols + j]) < 0.000000000001)
        {
            Matrix m = {0, 0, NULL};
            matrix_free(&U);
            matrix_free(&rhs);
            return m;
        }
        if (max_row != j)
        {
            int k;
            for (k = j; k < U.cols; k++)
            {
                double swap = U.data[j * U.cols + k];
                U.data[j * U.cols + k] = U.data[U.cols * max_row + k];
                U.data[U.cols * max_row + k] = swap;
            }
            double swap = rhs.data[max_row];
            rhs.data[max_row] = rhs.data[j];
            rhs.data[j] = swap;
        }

        for (i = j + 1; i < U.rows; i++)
        {
            int k;
            double factor = U.data[i * U.cols + j] / U.data[j * U.cols + j];
            for (k = j; k < U.cols; k++)
            {
                U.data[i * U.cols + k] -= factor * U.data[j * U.cols + k];
            }
            rhs.data[i] -= factor * rhs.data[j];
        }
    }
    Matrix x = matrix_create(U.rows, 1);
    for (i = U.rows - 1; i >= 0; i--)
    {
        double sum = rhs.data[i];
        int k;
        for (k = i + 1; k < U.cols; k++)
        {
            sum -= U.data[i * U.cols + k] * x.data[k];
        }
        x.data[i] = sum / U.data[i * U.cols + i];
    }
    matrix_free(&U);
    matrix_free(&rhs);
    return x;
}