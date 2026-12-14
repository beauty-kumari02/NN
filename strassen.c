/* Strassen's matrix multiplication in C.
 * Works for any n x n matrices (padded internally to a power of 2).
 * Compile: gcc -O2 -o strassen strassen.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CUTOFF 2  /* below this size, use the normal O(n^3) method */

static int *alloc_mat(int n) { return calloc((size_t)n * n, sizeof(int)); }

static void add(const int *A, const int *B, int *C, int n) {
    for (int i = 0; i < n * n; i++) C[i] = A[i] + B[i];
}

static void sub(const int *A, const int *B, int *C, int n) {
    for (int i = 0; i < n * n; i++) C[i] = A[i] - B[i];
}

static void naive(const int *A, const int *B, int *C, int n) {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int s = 0;
            for (int k = 0; k < n; k++) s += A[i * n + k] * B[k * n + j];
            C[i * n + j] = s;
        }
}

/* copy the h x h block at (r, c) of M (size n) into blk, or the reverse */
static void get_block(const int *M, int *blk, int n, int r, int c, int h) {
    for (int i = 0; i < h; i++)
        for (int j = 0; j < h; j++) blk[i * h + j] = M[(r + i) * n + (c + j)];
}

static void put_block(int *M, const int *blk, int n, int r, int c, int h) {
    for (int i = 0; i < h; i++)
        for (int j = 0; j < h; j++) M[(r + i) * n + (c + j)] = blk[i * h + j];
}

/* n must be a power of 2 */
static void strassen(const int *A, const int *B, int *C, int n) {
    if (n <= CUTOFF) { naive(A, B, C, n); return; }

    int h = n / 2;
    int *a11 = alloc_mat(h), *a12 = alloc_mat(h), *a21 = alloc_mat(h), *a22 = alloc_mat(h);
    int *b11 = alloc_mat(h), *b12 = alloc_mat(h), *b21 = alloc_mat(h), *b22 = alloc_mat(h);
    int *m1 = alloc_mat(h), *m2 = alloc_mat(h), *m3 = alloc_mat(h), *m4 = alloc_mat(h);
    int *m5 = alloc_mat(h), *m6 = alloc_mat(h), *m7 = alloc_mat(h);
    int *t1 = alloc_mat(h), *t2 = alloc_mat(h);

    get_block(A, a11, n, 0, 0, h); get_block(A, a12, n, 0, h, h);
    get_block(A, a21, n, h, 0, h); get_block(A, a22, n, h, h, h);
    get_block(B, b11, n, 0, 0, h); get_block(B, b12, n, 0, h, h);
    get_block(B, b21, n, h, 0, h); get_block(B, b22, n, h, h, h);

    /* M1 = (A11 + A22)(B11 + B22) */
    add(a11, a22, t1, h); add(b11, b22, t2, h); strassen(t1, t2, m1, h);
    /* M2 = (A21 + A22) B11 */
    add(a21, a22, t1, h); strassen(t1, b11, m2, h);
    /* M3 = A11 (B12 - B22) */
    sub(b12, b22, t2, h); strassen(a11, t2, m3, h);
    /* M4 = A22 (B21 - B11) */
    sub(b21, b11, t2, h); strassen(a22, t2, m4, h);
    /* M5 = (A11 + A12) B22 */
    add(a11, a12, t1, h); strassen(t1, b22, m5, h);
    /* M6 = (A21 - A11)(B11 + B12) */
    sub(a21, a11, t1, h); add(b11, b12, t2, h); strassen(t1, t2, m6, h);
    /* M7 = (A12 - A22)(B21 + B22) */
    sub(a12, a22, t1, h); add(b21, b22, t2, h); strassen(t1, t2, m7, h);

    /* C11 = M1 + M4 - M5 + M7 */
    add(m1, m4, t1, h); sub(t1, m5, t1, h); add(t1, m7, t1, h);
    put_block(C, t1, n, 0, 0, h);
    /* C12 = M3 + M5 */
    add(m3, m5, t1, h); put_block(C, t1, n, 0, h, h);
    /* C21 = M2 + M4 */
    add(m2, m4, t1, h); put_block(C, t1, n, h, 0, h);
    /* C22 = M1 - M2 + M3 + M6 */
    sub(m1, m2, t1, h); add(t1, m3, t1, h); add(t1, m6, t1, h);
    put_block(C, t1, n, h, h, h);

    free(a11); free(a12); free(a21); free(a22);
    free(b11); free(b12); free(b21); free(b22);
    free(m1); free(m2); free(m3); free(m4); free(m5); free(m6); free(m7);
    free(t1); free(t2);
}

static int next_pow2(int n) { int p = 1; while (p < n) p <<= 1; return p; }

/* multiply two n x n matrices (any n), result in C */
static void strassen_multiply(const int *A, const int *B, int *C, int n) {
    int m = next_pow2(n);
    int *PA = alloc_mat(m), *PB = alloc_mat(m), *PC = alloc_mat(m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            PA[i * m + j] = A[i * n + j];
            PB[i * m + j] = B[i * n + j];
        }
    strassen(PA, PB, PC, m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) C[i * n + j] = PC[i * m + j];
    free(PA); free(PB); free(PC);
}

static void print_matrix(const char *name, const int *M, int n) {
    printf("%s:\n", name);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) printf("%6d ", M[i * n + j]);
        printf("\n");
    }
}

int main(void) {
    /* Small demo (n = 4) */
    int A[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16};
    int B[16] = {16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1};
    int C[16];
    strassen_multiply(A, B, C, 4);
    print_matrix("A", A, 4);
    print_matrix("B", B, 4);
    print_matrix("A x B (Strassen)", C, 4);

    /* Random test, including a non power-of-2 size, checked against naive */
    srand((unsigned)time(NULL));
    int sizes[] = {3, 5, 8, 13, 32};
    for (int s = 0; s < 5; s++) {
        int n = sizes[s];
        int *X = alloc_mat(n), *Y = alloc_mat(n), *S = alloc_mat(n), *N = alloc_mat(n);
        for (int i = 0; i < n * n; i++) { X[i] = rand() % 10; Y[i] = rand() % 10; }
        strassen_multiply(X, Y, S, n);
        naive(X, Y, N, n);
        int ok = 1;
        for (int i = 0; i < n * n; i++) if (S[i] != N[i]) ok = 0;
        printf("n = %2d: %s\n", n, ok ? "matches standard multiplication" : "MISMATCH");
        free(X); free(Y); free(S); free(N);
    }
    return 0;
}
