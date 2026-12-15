#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include "matrix.h"

int main()
{
    srand(42);
    int N = 1000;

    Matrix A = matrix_create(N, N);
    Matrix B = matrix_create(N, N);
    matrix_fill_random(&A);
    matrix_fill_random(&B);

    printf("=== 1. Matrix Multiplication Benchmark (%dx%d) ===\n", N, N);

    clock_t start = clock();
    Matrix C_naive = matrix_multiply_naive(&A, &B);
    clock_t end = clock();
    double time_naive = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Naive (i-j-k):          %.4f s (check: %.4f)\n", time_naive, C_naive.data[0]);

    start = clock();
    Matrix C_fast = matrix_multiply_cache_friendly(&A, &B);
    end = clock();
    double time_fast = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Cache-Friendly (i-k-j): %.4f s (check: %.4f)\n", time_fast, C_fast.data[0]);

    start = clock();
    Matrix C_tiled = matrix_multiply_tiled(&A, &B, 64);
    end = clock();
    double time_tiled = (double)(end - start) / CLOCKS_PER_SEC;
    printf("Tiled (block=64):       %.4f s (check: %.4f)\n", time_tiled, C_tiled.data[0]);

    printf("Speedup (Naive / Cache-Friendly): %.2fx\n", time_naive / time_fast);
    printf("Speedup (Naive / Tiled):          %.2fx\n\n", time_naive / time_tiled);

    printf("=== 2. Gaussian Elimination Verification (%dx%d) ===\n", N, N);
    Matrix b = matrix_create(N, 1);
    matrix_fill_random(&b);

    start = clock();
    Matrix x = matrix_solve_gauss(&A, &b);
    end = clock();
    double time_gauss = (double)(end - start) / CLOCKS_PER_SEC;

    if (x.data != NULL)
    {
        Matrix Ax = matrix_multiply_cache_friendly(&A, &x);
        double max_error = 0.0;
        for (int i = 0; i < N; i++)
        {
            double err = fabs(Ax.data[i] - b.data[i]);
            if (err > max_error)
            {
                max_error = err;
            }
        }
        printf("Solve Time:              %.4f s\n", time_gauss);
        printf("Max Residual ||Ax - b||: %.3e\n", max_error);
        matrix_free(&Ax);
    }

    matrix_free(&A);
    matrix_free(&B);
    matrix_free(&C_naive);
    matrix_free(&C_fast);
    matrix_free(&C_tiled);
    matrix_free(&b);
    matrix_free(&x);

    return 0;
}