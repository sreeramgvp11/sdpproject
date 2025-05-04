#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <mpi.h>
using namespace std;

// Merge two sorted subarrays
void merge(vector<int>& arr, int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // Create temp vectors
    vector<int> L(n1), R(n2);

    // Copy data to temp vectors L[] and R[]
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0;
    int k = left;

    // Merge the temp vectors back into arr[left..right]
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        }
        else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

    // Copy the remaining elements of L[], if there are any
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Copy the remaining elements of R[], if there are any
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// Sequential merge sort
void mergeSort(vector<int>& arr, int left, int right)
{
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

// Merge two sorted arrays into one
vector<int> mergeSortedArrays(const vector<int>& arr1, const vector<int>& arr2)
{
    vector<int> result(arr1.size() + arr2.size());
    int i = 0, j = 0, k = 0;

    // Merge the two arrays
    while (i < arr1.size() && j < arr2.size()) {
        if (arr1[i] <= arr2[j]) {
            result[k++] = arr1[i++];
        } else {
            result[k++] = arr2[j++];
        }
    }

    // Copy remaining elements from first array
    while (i < arr1.size()) {
        result[k++] = arr1[i++];
    }

    // Copy remaining elements from second array
    while (j < arr2.size()) {
        result[k++] = arr2[j++];
    }

    return result;
}

int main(int argc, char* argv[])
{
    // Initialize MPI environment
    MPI_Init(&argc, &argv);

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    const int N = 10000000; // 10 million elements
    vector<int> arr;

    double start_time = MPI_Wtime();

    // Only root process initializes the array
    if (rank == 0) {
        cout << "Generating " << N << " random elements..." << endl;
        srand(time(NULL));
        arr.resize(N);
        for (int i = 0; i < N; i++) {
            arr[i] = rand() % 1000000;
        }
    }

    // Broadcast the total array size to all processes
    int total_size = N;
    MPI_Bcast(&total_size, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Calculate how many elements each process will handle
    int chunk_size = total_size / size;
    int remainder = total_size % size;

    // Calculate the actual chunk size for this process
    int my_chunk_size = (rank < remainder) ? chunk_size + 1 : chunk_size;
    int my_start = (rank < remainder) 
                    ? rank * (chunk_size + 1) 
                    : rank * chunk_size + remainder;

    // Allocate space for local chunk
    vector<int> local_arr(my_chunk_size);

    // Scatter the array to all processes
    if (rank == 0) {
        // Root sends portions to other processes
        for (int i = 1; i < size; i++) {
            int proc_chunk_size = (i < remainder) ? chunk_size + 1 : chunk_size;
            int proc_start = (i < remainder) 
                            ? i * (chunk_size + 1) 
                            : i * chunk_size + remainder;
            
            MPI_Send(&arr[proc_start], proc_chunk_size, MPI_INT, i, 0, MPI_COMM_WORLD);
        }
        
        // Root keeps its own portion
        for (int i = 0; i < my_chunk_size; i++) {
            local_arr[i] = arr[i];
        }
    } else {
        // Other processes receive their portions
        MPI_Status status;
        MPI_Recv(&local_arr[0], my_chunk_size, MPI_INT, 0, 0, MPI_COMM_WORLD, &status);
    }

    // Each process sorts its local chunk
    if (my_chunk_size > 0) {
        mergeSort(local_arr, 0, my_chunk_size - 1);
    }

    // Now we need to merge all the sorted chunks
    // We'll use a tree-based approach
    for (int step = 1; step < size; step *= 2) {
        if (rank % (2 * step) == 0) {
            // This process receives and merges
            if (rank + step < size) {
                // Calculate size of the chunk to receive
                int partner_rank = rank + step;
                int partner_chunk_size = (partner_rank < remainder) 
                                        ? chunk_size + 1 
                                        : chunk_size;
                
                // Receive the sorted chunk from partner
                vector<int> partner_chunk(partner_chunk_size);
                MPI_Status status;
                MPI_Recv(&partner_chunk[0], partner_chunk_size, MPI_INT, 
                         partner_rank, 0, MPI_COMM_WORLD, &status);

                // Merge the two sorted chunks
                local_arr = mergeSortedArrays(local_arr, partner_chunk);
            }
        } else if (rank % (2 * step) == step) {
            // This process sends its data
            int partner_rank = rank - step;
            MPI_Send(&local_arr[0], local_arr.size(), MPI_INT, 
                     partner_rank, 0, MPI_COMM_WORLD);
            break; // This process is done
        }
    }

    // Root process has the final sorted array
    if (rank == 0) {
        double end_time = MPI_Wtime();
        
        cout << "Parallel merge sort completed in " << end_time - start_time << " seconds" << endl;
        cout << "Using " << size << " processes" << endl;

        // Verify sort correctness (check if array is sorted)
        bool is_sorted = true;
        for (int i = 1; i < local_arr.size(); i++) {
            if (local_arr[i] < local_arr[i-1]) {
                is_sorted = false;
                break;
            }
        }
        
        cout << "Array is " << (is_sorted ? "correctly" : "incorrectly") << " sorted" << endl;
        
        // Optional: print a few elements to verify
        cout << "First few elements: ";
        for (int i = 0; i < min(10, (int)local_arr.size()); i++) {
            cout << local_arr[i] << " ";
        }
        cout << endl;
        
        cout << "Last few elements: ";
        for (int i = max(0, (int)local_arr.size() - 10); i < local_arr.size(); i++) {
            cout << local_arr[i] << " ";
        }
        cout << endl;
    }

    // Finalize MPI
    MPI_Finalize();
    return 0;
}