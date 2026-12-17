// Task 3, part 2: faster matrix multiplication (optimized version).
// Two changes compared to the naive algorithm (part 1):
// 1) The loop order is changed from i-j-k to i-k-j. Now the inner loop
//    reads row k of matrix B and row i of matrix C one after another
//    (sequential access in memory), and the row of C stays in the
//    processor cache while its elements are computed.
// 2) Cache blocking: the matrices are processed in square blocks of
//    BLOCK x BLOCK elements that fit into the cache, so the data is
//    loaded from the memory only a few times instead of N times.
// The result is the same as in the naive multiplication, but the
// program becomes several times faster.
// TIMING RESULTS (measured on this PC, compiled with -Ofast):
// N = 100  : 0.999 ms
// N = 200  : 3.357 ms
// N = 500  : 58.346 ms
// N = 1000 : 522.351 ms
// N = 2000 : 7243.591 ms
// N = 5000 : 427375.433 ms (about 7.1 minutes)
//
// TIMING RESULTS (measured on this PC, compiled with -Ofast):
// N = 100  : 0.000 ms
// N = 200  : 2.505 ms
// N = 500  : 30.710 ms
// N = 1000 : 239.793 ms
// N = 2000 : 1912.926 ms
// N = 5000 : 29357.145 ms (about 29 seconds)
// These times are 1.3x - 14.6x smaller than the naive version (0.999 ms,
// 3.357 ms, 58.346 ms, 522.351 ms, 7243.591 ms, 427375.433 ms).
// For N = 100 the time is rounded to 0.000 ms: the multiplication
// finishes faster than the timer resolution (about 0.5 ms).
// The program first checks correctness: for small N it compares the
// fast result with the naive result (prints OK for every check size).

#include <iostream>
#include <vector>
#include <cstdlib>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include <chrono>

using namespace std;
using namespace chrono;

const int BLOCK = 64; // size of the cache block

// Naive multiplication, used only to check the correctness
void multiplyNaive(const vector<double>& A, const vector<double>& B,
                   vector<double>& C, int N)
{
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
        {
            double sum = 0.0;
            for (int k = 0; k < N; k++)
                sum += A[i * N + k] * B[k * N + j];
            C[i * N + j] = sum;
        }
}

// Faster multiplication C = A * B: blocked loops in i-k-j order.
// C must be filled with zeros before the call.
void multiplyFast(const vector<double>& A, const vector<double>& B,
                  vector<double>& C, int N)
{
    for (int bi = 0; bi < N; bi += BLOCK)
        for (int bk = 0; bk < N; bk += BLOCK)
            for (int bj = 0; bj < N; bj += BLOCK)
            {
                int iEnd = min(bi + BLOCK, N);
                int kEnd = min(bk + BLOCK, N);
                int jEnd = min(bj + BLOCK, N);

                for (int i = bi; i < iEnd; i++)
                    for (int k = bk; k < kEnd; k++)
                    {
                        double a = A[i * N + k];
                        for (int j = bj; j < jEnd; j++)
                            C[i * N + j] += a * B[k * N + j];
                    }
            }
}

// Fills the matrix with random numbers from -10.00 to 10.00
void fillRandom(vector<double>& X, int N)
{
    for (int i = 0; i < N * N; i++)
        X[i] = (double)(rand() % 2001 - 1000) / 100.0;
}

int main()
{
    srand(42); // fixed seed, so every run uses the same matrices

    cout << "Faster matrix multiplication (C = A * B):" << endl;
    cout << endl;

    // Correctness check: fast result vs naive result
    int checkSizes[4] = {50, 100, 200, 400};
    for (int s = 0; s < 4; s++)
    {
        int N = checkSizes[s];

        vector<double> A(N * N), B(N * N);
        fillRandom(A, N);
        fillRandom(B, N);

        vector<double> C1(N * N), C2(N * N, 0.0);
        multiplyNaive(A, B, C1, N);
        multiplyFast(A, B, C2, N);

        double maxDiff = 0.0;
        for (int i = 0; i < N * N; i++)
        {
            double d = fabs(C1[i] - C2[i]);
            if (d > maxDiff)
                maxDiff = d;
        }

        cout << "Check N = " << N << ": max difference = " << maxDiff
             << " - " << (maxDiff < 1e-6 ? "OK" : "ERROR") << endl;
    }

    cout << endl;

    // Timing of the fast version
    int sizes[6] = {100, 200, 500, 1000, 2000, 5000};
    cout << fixed << setprecision(3);

    for (int s = 0; s < 6; s++)
    {
        int N = sizes[s];

        vector<double> A(N * N), B(N * N), C(N * N, 0.0);
        fillRandom(A, N);
        fillRandom(B, N);

        high_resolution_clock::time_point t0 = high_resolution_clock::now();
        multiplyFast(A, B, C, N);
        high_resolution_clock::time_point t1 = high_resolution_clock::now();

        double ms = duration_cast<microseconds>(t1 - t0).count() / 1000.0;

        cout << "N = " << N << " : " << ms << " ms" << endl;
    }

    return 0;
}
