"""Strassen's matrix multiplication in Python (pure Python, no libraries).
Works for any n x n matrices (padded internally to a power of 2).
Run: python3 strassen.py
"""
import random

CUTOFF = 2  # below this size, use the normal O(n^3) method


def add(A, B):
    return [[a + b for a, b in zip(ra, rb)] for ra, rb in zip(A, B)]


def sub(A, B):
    return [[a - b for a, b in zip(ra, rb)] for ra, rb in zip(A, B)]


def naive(A, B):
    n = len(A)
    return [[sum(A[i][k] * B[k][j] for k in range(n)) for j in range(n)]
            for i in range(n)]


def split(M):
    h = len(M) // 2
    return ([r[:h] for r in M[:h]], [r[h:] for r in M[:h]],
            [r[:h] for r in M[h:]], [r[h:] for r in M[h:]])


def join(c11, c12, c21, c22):
    top = [r1 + r2 for r1, r2 in zip(c11, c12)]
    bottom = [r1 + r2 for r1, r2 in zip(c21, c22)]
    return top + bottom


def strassen(A, B):
    """A and B must be n x n with n a power of 2."""
    n = len(A)
    if n <= CUTOFF:
        return naive(A, B)

    a11, a12, a21, a22 = split(A)
    b11, b12, b21, b22 = split(B)

    m1 = strassen(add(a11, a22), add(b11, b22))
    m2 = strassen(add(a21, a22), b11)
    m3 = strassen(a11, sub(b12, b22))
    m4 = strassen(a22, sub(b21, b11))
    m5 = strassen(add(a11, a12), b22)
    m6 = strassen(sub(a21, a11), add(b11, b12))
    m7 = strassen(sub(a12, a22), add(b21, b22))

    c11 = add(sub(add(m1, m4), m5), m7)
    c12 = add(m3, m5)
    c21 = add(m2, m4)
    c22 = add(add(sub(m1, m2), m3), m6)
    return join(c11, c12, c21, c22)


def next_pow2(n):
    p = 1
    while p < n:
        p *= 2
    return p


def strassen_multiply(A, B):
    """Multiply two n x n matrices of any size n."""
    n = len(A)
    m = next_pow2(n)
    pad = lambda M: [row + [0] * (m - n) for row in M] + [[0] * m for _ in range(m - n)]
    C = strassen(pad(A), pad(B))
    return [row[:n] for row in C[:n]]


if __name__ == "__main__":
    A = [[1, 2, 3, 4], [5, 6, 7, 8], [9, 10, 11, 12], [13, 14, 15, 16]]
    B = [[16, 15, 14, 13], [12, 11, 10, 9], [8, 7, 6, 5], [4, 3, 2, 1]]
    print("A x B (Strassen):")
    for row in strassen_multiply(A, B):
        print(row)

    for n in (3, 5, 8, 13, 32):
        X = [[random.randint(0, 9) for _ in range(n)] for _ in range(n)]
        Y = [[random.randint(0, 9) for _ in range(n)] for _ in range(n)]
        ok = strassen_multiply(X, Y) == naive(X, Y)
        print(f"n = {n:2d}: {'matches standard multiplication' if ok else 'MISMATCH'}")
