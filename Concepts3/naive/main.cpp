// Task 3, part 1: naive matrix multiplication (triple loop i-j-k).
// Matrices are stored as one-dimensional arrays of N*N elements,
// element (i, j) of matrix X is at index X[i*N + j].
// The inner loop reads column j of matrix B with a step of N elements,
// this is the main reason why the naive algorithm is slow.
//
// TIMING RESULTS (measured on this PC, compiled with -Ofast):
// N = 100  : 0.999 ms
// N = 200  : 3.357 ms
// N = 500  : 58.346 ms
// N = 1000 : 522.351 ms
// N = 2000 : 7243.591 ms
// N = 5000 : 427375.433 ms (about 7.1 minutes)
// Expected: the time grows as N^3, when N doubles the time grows
// about 8 times. For N = 5000 the counting may take several minutes,
// this is normal for the naive algorithm.

#include <iostream>
#include <vector>
#include <cstdlib>
#include <iomanip>
#include <chrono>

using namespace std;
using namespace chrono;

// Naive multiplication C = A * B, all matrices are N x N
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

// Fills the matrix with random numbers from -10.00 to 10.00
void fillRandom(vector<double>& X, int N)
{
    for (int i = 0; i < N * N; i++)
        X[i] = (double)(rand() % 2001 - 1000) / 100.0;
}

// Sum of all elements of C, a control value of the result
double controlSum(const vector<double>& C)
{
    double s = 0.0;
    for (int i = 0; i < (int)C.size(); i++)
        s += C[i];
    return s;
}

int main()
{
    srand(42); // fixed seed, so every run uses the same matrices

    int sizes[6] = {100, 200, 500, 1000, 2000, 5000};

    cout << "Naive matrix multiplication (C = A * B):" << endl;
    cout << fixed << setprecision(3);
    cout << endl;

    for (int s = 0; s < 6; s++)
    {
        int N = sizes[s];

        vector<double> A(N * N), B(N * N), C(N * N);
        fillRandom(A, N);
        fillRandom(B, N);

        long long ops = (long long)N * N * N;
        cout << "N = " << N << ": counting " << ops << " multiplications..." << endl;
        cout.flush();

        high_resolution_clock::time_point t0 = high_resolution_clock::now();
        multiplyNaive(A, B, C, N);
        high_resolution_clock::time_point t1 = high_resolution_clock::now();

        double ms = duration_cast<microseconds>(t1 - t0).count() / 1000.0;

        cout << "N = " << N << " : " << ms << " ms  (control sum: "
             << controlSum(C) << ")" << endl;
    }

    return 0;
}
