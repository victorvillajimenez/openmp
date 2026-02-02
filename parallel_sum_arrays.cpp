/*
    Coding a parallel solution: sum two arrays, using OpenMP.

    Author: Jose Victor Villa Jimenez
    Date: Feb/01/2026
*/
#include <iostream>
#include <stdio.h>
#include <chrono>
#include <omp.h>

using namespace std;

int main () {
    const size_t N = 1000000;
    const int TWO_THREADS = 2;
    int* a = new int[N];
    int* b = new int[N];
    int* r = new int[N];

    int threads, tid;

    printf("Initialization: A and B arrays with %d records each.\n", N);
    auto s = std::chrono::high_resolution_clock::now();
    for (size_t i = 0; i < N; i++) a[i] = i + 1;
    for (size_t i = 0; i < N; i++) b[i] = i + 101;
    auto e = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> duration = e - s;
    printf("For A, values at first: %d and last: %d\n", a[0], a[N - 1]);
    printf("For B, values at first: %d and last: %d\n", b[0], b[N - 1]);
    std::cout << "\t\t\t\t\t\t\tExecution time: " << duration.count() << " milliseconds" << std::endl;

    printf("Sum A + B, sequential operation.\n");
    s = std::chrono::high_resolution_clock::now();
    for (size_t i =  0; i < N; i++) r[i] = a[i] + b[i];
    e = std::chrono::high_resolution_clock::now();
    duration = e - s;
    printf("For R, values at first: %d and last: %d\n", r[0], r[N - 1]);
    std::cout << "\t\t\t\t\t\t\tExecution time: " << duration.count() << " milliseconds\n" << std::endl;

    printf("Sum A + B, parallel operations with multithreads (default).\n");
    double start = omp_get_wtime();
    // Fork-join parallel region
    #pragma omp parallel private(tid, threads)
    {
        bool firstIndex = true;
        tid = omp_get_thread_num();
        threads = omp_get_num_threads();
        #pragma omp for
        for (size_t i = 0; i < N; i++) {
            r[i] = a[i] + b[i];
            if (firstIndex == true) {
                printf("Current thread: %d of %d. Index starts with: %d.\n", tid, threads, i);
                firstIndex = false;
            }
        }
    }
    // Implicit barrier here (All threads join back to master)
    double end = omp_get_wtime();
    printf("For R, values at first: %d and last: %d\n", r[0], r[N - 1]);
    printf("\t\t\t\t\t\t\tExecution time: %f milliseconds\n\n", (end - start) * 1000.0);

    printf("Sum A + B, parallel operations with %d threads.\n", TWO_THREADS);
    omp_set_num_threads(TWO_THREADS);
    start = omp_get_wtime();
    // Fork-join parallel region
    #pragma omp parallel private(tid)
    {
        tid = omp_get_thread_num();
        bool firstIndex = true;
        #pragma omp for
        for (size_t i = 0; i < N; i++) {
            r[i] = a[i] + b[i];
            if (firstIndex) {
                printf("Current thread: %d. Index starts with: %d.\n", tid, i);
                firstIndex = false;
            }
        }
    }
    // Implicit barrier here (All threads join back to master)
    end = omp_get_wtime();
    printf("For R, values at first: %d and last: %d\n", r[0], r[N - 1]);
    printf("\t\t\t\t\t\t\tExecution time: %f milliseconds\n\n", (end - start) * 1000.0);

    // Cleanup
    delete[] a;
    delete[] b;
    delete[] r;
    a = nullptr;
    b = nullptr;
    r = nullptr;

    // exit
    return 0;
}
