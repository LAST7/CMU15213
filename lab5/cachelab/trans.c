/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

// TODO: optimize this
void transpose_diagonal(int M, int N, int A[N][M], int B[M][N], int ii,
                        int jj) {
    int a1, a2, a3, a4, a5, a6, a7, a8;
    a1 = A[ii][jj];
    a2 = A[ii][jj + 1];
    a3 = A[ii][jj + 2];
    a4 = A[ii][jj + 3];

    a5 = A[ii + 1][jj];
    a6 = A[ii + 1][jj + 1];
    a7 = A[ii + 1][jj + 2];
    a8 = A[ii + 1][jj + 3];

    B[jj][ii] = a1;
    B[jj][ii + 1] = a5;
    B[jj + 1][ii] = a2;
    B[jj + 1][ii + 1] = a6;
    B[jj + 2][ii] = a3;
    B[jj + 2][ii + 1] = a7;
    B[jj + 3][ii] = a4;
    B[jj + 3][ii + 1] = a8;

    a1 = A[ii + 2][jj];
    a2 = A[ii + 2][jj + 1];
    a3 = A[ii + 2][jj + 2];
    a4 = A[ii + 2][jj + 3];

    a5 = A[ii + 3][jj];
    a6 = A[ii + 3][jj + 1];
    a7 = A[ii + 3][jj + 2];
    a8 = A[ii + 3][jj + 3];

    B[jj][ii + 2] = a1;
    B[jj][ii + 3] = a5;
    B[jj + 1][ii + 2] = a2;
    B[jj + 1][ii + 3] = a6;
    B[jj + 2][ii + 2] = a3;
    B[jj + 2][ii + 3] = a7;
    B[jj + 3][ii + 2] = a4;
    B[jj + 3][ii + 3] = a8;
}

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N]) {
    int ii, jj, i, j;

    // int b_size = 8;
    for (jj = 0; jj < M; jj += 8) {
        for (ii = 0; ii < N; ii += 8) {
            // TODO: handle diagonal
            // if (ii == jj) {
            //     transpose_diagonal(M, N, A, B, ii, jj);
            //     continue;
            // }

            for (i = ii; i < ii + 8; i++) {
                for (j = jj; j < jj + 8; j++)
                    B[j][i] = A[i][j];
            }
        }
    }
    // TODO: non square matrix situation
}

/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N]) {
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions() {
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);
}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N]) {
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}
