/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k;
    int v00, v01, v02, v03, v10, v11, v12, v13, v20, v21, v22, v23, a0, a1, a2, value;
    if (M == 32 && N == 32) {
        /* 12 partial sums + 3 source values + 1 B value = 16 ints.
           Preload A before B to avoid repeated A/B conflict reloads. */
        for (i = 0; i < N; i += 3)
            for (j = 0; j < N; j += 4) {
                v00 = v01 = v02 = v03 = v10 = v11 = v12 = v13 = v20 = v21 = v22 = v23 = 0;
                for (k = 0; k < M; ++k) {
                    a0 = A[i][k];
                    a1 = A[i+1][k];
                    a2 = i+2 < N ? A[i+2][k] : 0;
                    value = B[k][j+0];
                    v00 += a0 * value;
                    v10 += a1 * value;
                    v20 += a2 * value;
                    value = B[k][j+1];
                    v01 += a0 * value;
                    v11 += a1 * value;
                    v21 += a2 * value;
                    value = B[k][j+2];
                    v02 += a0 * value;
                    v12 += a1 * value;
                    v22 += a2 * value;
                    value = B[k][j+3];
                    v03 += a0 * value;
                    v13 += a1 * value;
                    v23 += a2 * value;
                }
                C[i+0][j+0] = v00;
                C[i+0][j+1] = v01;
                C[i+0][j+2] = v02;
                C[i+0][j+3] = v03;
                C[i+1][j+0] = v10;
                C[i+1][j+1] = v11;
                C[i+1][j+2] = v12;
                C[i+1][j+3] = v13;
                if (i+2 < N) C[i+2][j+0] = v20;
                if (i+2 < N) C[i+2][j+1] = v21;
                if (i+2 < N) C[i+2][j+2] = v22;
                if (i+2 < N) C[i+2][j+3] = v23;
            }
    } else {
        for (i = 0; i < N; ++i)
            for (j = 0; j < N; ++j) {
                v00 = 0;
                for (k = 0; k < M; ++k) v00 += A[i][k] * B[k][j];
                C[i][j] = v00;
            }
    }
}

/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
