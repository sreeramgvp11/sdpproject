#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <omp.h>
using namespace std;

// Function to find next power of 2
int nextpowerof2(int k) {
    return pow(2, int(ceil(log2(k))));
}

// Function to display matrix
void display(const vector< vector<int>> &matrix, int m, int n) {
    
    for (int i = 0; i < m; i++){
        for (int j = 0; j < n; j++){
            if (j != 0) cout << "\t";
            cout << matrix[i][j];
        }
        cout << endl;
    }
}

// Matrix addition
void add(const vector<vector<int>> &A, const vector<vector<int>> &B, vector<vector<int>> &C, int size){
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            C[i][j] = A[i][j] + B[i][j];
}

// Matrix subtraction
void sub(const vector<vector<int>> &A, const vector<vector<int>> &B, vector<vector<int>> &C, int size){
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            C[i][j] = A[i][j] - B[i][j];
}

// Recursive Strassen implementation
void Strassen_algorithmA(const vector<vector<int>> &A, const vector<vector<int>> &B, vector<vector<int>> &C, int size) {
    if (size == 1) {
        C[0][0] = A[0][0] * B[0][0];
        return;
    }

    int new_size = size / 2;
    vector<int> z(new_size);
    vector<vector<int>>
        a11(new_size, z), a12(new_size, z), a21(new_size, z), a22(new_size, z),
        b11(new_size, z), b12(new_size, z), b21(new_size, z), b22(new_size, z),
        c11(new_size, z), c12(new_size, z), c21(new_size, z), c22(new_size, z),
        p1(new_size, z), p2(new_size, z), p3(new_size, z), p4(new_size, z),
        p5(new_size, z), p6(new_size, z), p7(new_size, z),
        aResult(new_size, z), bResult(new_size, z);

    for (int i = 0; i < new_size; i++) {
        for (int j = 0; j < new_size; j++) {
            a11[i][j] = A[i][j];
            a12[i][j] = A[i][j + new_size];
            a21[i][j] = A[i + new_size][j];
            a22[i][j] = A[i + new_size][j + new_size];

            b11[i][j] = B[i][j];
            b12[i][j] = B[i][j + new_size];
            b21[i][j] = B[i + new_size][j];
            b22[i][j] = B[i + new_size][j + new_size];
        }
    }

    add(a11, a22, aResult, new_size);    add(b11, b22, bResult, new_size);    Strassen_algorithmA(aResult, bResult, p1, new_size);
    add(a21, a22, aResult, new_size);    Strassen_algorithmA(aResult, b11, p2, new_size);
    sub(b12, b22, bResult, new_size);    Strassen_algorithmA(a11, bResult, p3, new_size);
    sub(b21, b11, bResult, new_size);    Strassen_algorithmA(a22, bResult, p4, new_size);
    add(a11, a12, aResult, new_size);    Strassen_algorithmA(aResult, b22, p5, new_size);
    sub(a21, a11, aResult, new_size);    add(b11, b12, bResult, new_size);    Strassen_algorithmA(aResult, bResult, p6, new_size);
    sub(a12, a22, aResult, new_size);    add(b21, b22, bResult, new_size);    Strassen_algorithmA(aResult, bResult, p7, new_size);

    add(p3, p5, c12, new_size);
    add(p2, p4, c21, new_size);
    add(p1, p4, aResult, new_size); add(aResult, p7, bResult, new_size); sub(bResult, p5, c11, new_size);
    add(p1, p3, aResult, new_size); add(aResult, p6, bResult, new_size); sub(bResult, p2, c22, new_size);

    for (int i = 0; i < new_size; i++) {
        for (int j = 0; j < new_size; j++) {
            C[i][j] = c11[i][j];
            C[i][j + new_size] = c12[i][j];
            C[i + new_size][j] = c21[i][j];
            C[i + new_size][j + new_size] = c22[i][j];
        }
    }
}

// Wrapper for Strassen
vector<vector<int>> Strassen_algorithm(const vector<vector<int>> &A, const vector<vector<int>> &B, int m, int n, int a, int b) {
    int k = max({m, n, a, b});
    int s = nextpowerof2(k);

    vector<int> z(s);
    vector<vector<int>> Aa(s, z), Bb(s, z), Cc(s, z);

    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++)
            Aa[i][j] = A[i][j];

    for (int i = 0; i < a; i++)
        for (int j = 0; j < b; j++)
            Bb[i][j] = B[i][j];

    Strassen_algorithmA(Aa, Bb, Cc, s);

    vector<vector<int>> C(m, vector<int>(b));
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < m; i++)
        for (int j = 0; j < b; j++)
            C[i][j] = Cc[i][j];

    return C;
}

int main() {
    const int N = 128;
    
    double start = omp_get_wtime();
    // Generate random 128x128 matrices
    vector<vector<int>> A(N, vector<int>(N));
    vector<vector<int>> B(N, vector<int>(N));

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) {
            A[i][j] = rand() % 10;
            B[i][j] = rand() % 10;
        }

   

    vector<vector<int>> C = Strassen_algorithm(A, B, N, N, N, N);

        double end = omp_get_wtime();
        cout<<"Execution time :"<<end -start<<"seconds"<<endl;
    //cout << "Matrix multiplication (Strassen) completed in " << diff.count() << " seconds.\n";
    // display(C, N, N);  // Uncomment to view result matrix

}
