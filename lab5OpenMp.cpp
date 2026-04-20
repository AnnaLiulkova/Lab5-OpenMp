#include <iostream>
#include <vector>
#include "omp.h"
#include <limits>

using namespace std;

const int ROWS = 15000;
const int COLS = 15000;

int matrix[ROWS][COLS]; //vector<vector<int>> matrix;

void init_matrix();
long long part_sum(int num_threads);
long long part_min_row(int num_threads, int& min_row_index);

int main() {
    cout << "Initializing matrix... Please wait.\n";
    init_matrix();

    omp_set_nested(1);
    
    cout << "\nStarting tests with different thread counts...\n\n";
    double t1 = omp_get_wtime();

#pragma omp parallel sections
    {
#pragma omp section
        {
            int row_idx;
            long long res;

            res = part_min_row(1, row_idx);
            #pragma omp critical
            cout << "min row sum (1 thread) = " << res << " (in row " << row_idx << ")\n";

            res = part_min_row(2, row_idx);
            #pragma omp critical
            cout << "min row sum (2 threads) = " << res << " (in row " << row_idx << ")\n";

            res = part_min_row(3, row_idx);
            #pragma omp critical
            cout << "min row sum (3 threads) = " << res << " (in row " << row_idx << ")\n";

            res = part_min_row(4, row_idx);
            #pragma omp critical
            cout << "min row sum (4 threads) = " << res << " (in row " << row_idx << ")\n";

            res = part_min_row(8, row_idx);
            #pragma omp critical
            cout << "min row sum (8 threads) = " << res << " (in row " << row_idx << ")\n";

            res = part_min_row(10, row_idx);
            #pragma omp critical
            cout << "min row sum (10 threads) = " << res << " (in row " << row_idx << ")\n";

            res = part_min_row(16, row_idx);
            #pragma omp critical
            cout << "min row sum (16 threads) = " << res << " (in row " << row_idx << ")\n";

            res = part_min_row(32, row_idx);
            #pragma omp critical
            cout << "min row sum (32 threads) = " << res << " (in row " << row_idx << ")\n";
        }
        
        // {
        //     int row_idx;
        //     cout << "min row sum (1 thread) = " << part_min_row(1, row_idx) << " (in row " << row_idx << ")\n";
        //     cout << "min row sum (2 threads) = " << part_min_row(2, row_idx) << " (in row " << row_idx << ")\n";
        //     cout << "min row sum (3 threads) = " << part_min_row(3, row_idx) << " (in row " << row_idx << ")\n";
        //     cout << "min row sum (4 threads) = " << part_min_row(4, row_idx) << " (in row " << row_idx << ")\n";
        //     cout << "min row sum (8 threads) = " << part_min_row(8, row_idx) << " (in row " << row_idx << ")\n";
        //     cout << "min row sum (10 threads) = " << part_min_row(10, row_idx) << " (in row " << row_idx << ")\n";
        //     cout << "min row sum (16 threads) = " << part_min_row(16, row_idx) << " (in row " << row_idx << ")\n";
        //     cout << "min row sum (32 threads) = " << part_min_row(32, row_idx) << " (in row " << row_idx << ")\n";
        // }
#pragma omp section
        {
            long long res;

            res = part_sum(1);
            #pragma omp critical
            cout << "total sum (1 thread) = " << res << "\n";

            res = part_sum(2);
            #pragma omp critical
            cout << "total sum (2 threads) = " << res << "\n";

            res = part_sum(3);
            #pragma omp critical
            cout << "total sum (3 threads) = " << res << "\n";

            res = part_sum(4);
            #pragma omp critical
            cout << "total sum (4 threads) = " << res << "\n";

            res = part_sum(8);
            #pragma omp critical
            cout << "total sum (8 threads) = " << res << "\n";

            res = part_sum(10);
            #pragma omp critical
            cout << "total sum (10 threads) = " << res << "\n";

            res = part_sum(16);
            #pragma omp critical
            cout << "total sum (16 threads) = " << res << "\n";

            res = part_sum(32);
            #pragma omp critical
            cout << "total sum (32 threads) = " << res << "\n";
        }

        // {
        //     cout << "total sum (1 thread) = " << part_sum(1) << endl;
        //     cout << "total sum (2 threads) = " << part_sum(2) << endl;
        //     cout << "total sum (3 threads) = " << part_sum(3) << endl;
        //     cout << "total sum (4 threads) = " << part_sum(4) << endl;
        //     cout << "total sum (8 threads) = " << part_sum(8) << endl;
        //     cout << "total sum (10 threads) = " << part_sum(10) << endl;
        //     cout << "total sum (16 threads) = " << part_sum(16) << endl;
        //     cout << "total sum (32 threads) = " << part_sum(32) << endl;
        // }
    }
    double t2 = omp_get_wtime();
    
    cout << "\nTotal time - " << t2 - t1 << " seconds\n";
    return 0;
}

void init_matrix() {
    //matrix.resize(ROWS, vector<int>(COLS, 1)); 
    
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            matrix[i][j] = (i * COLS + j) % 1000 - 500;
        }
    }
    
    for (int j = 0; j < COLS; j++) {
        matrix[ROWS / 2][j] = -2000; 
    }
}

long long part_sum(int num_threads) {
    long long sum = 0;
    double t1 = omp_get_wtime();

    #pragma omp parallel for reduction(+:sum) num_threads(num_threads)    
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            sum += matrix[i][j];
        }
    }

    double t2 = omp_get_wtime();
    
    #pragma omp critical
    {
        cout << "sum " << num_threads << " threads worked - " << t2 - t1 << " seconds\n";
    }

    return sum;
}

long long part_min_row(int num_threads, int& min_row_index) {
    long long global_min_sum = numeric_limits<long long>::max();
    int global_min_idx = -1;

    double t1 = omp_get_wtime();

    #pragma omp parallel for num_threads(num_threads)
    for (int i = 0; i < ROWS; i++) {
        long long current_row_sum = 0;
        
        for (int j = 0; j < COLS; j++) {
            current_row_sum += matrix[i][j];
        }

        if (current_row_sum < global_min_sum) {
            #pragma omp critical
            {
                if (current_row_sum < global_min_sum) {
                    global_min_sum = current_row_sum;
                    global_min_idx = i;
                }
            }
        }
    }

    double t2 = omp_get_wtime();
    
    #pragma omp critical
    {
        cout << "min " << num_threads << " threads worked - " << t2 - t1 << " seconds\n";
    }

    min_row_index = global_min_idx;
    return global_min_sum;
}