#include <iostream>
#include <vector>
#include <chrono>
#include <omp.h>
using namespace std;


void merge(vector<int>& arr, int left, 
                     int mid, int right)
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

    // Merge the temp vectors back 
    // into arr[left..right]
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

    // Copy the remaining elements of L[], 
    // if there are any
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Copy the remaining elements of R[], 
    // if there are any
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}


void mergeSort(vector<int>& arr, int left, int right)
{
    if (left >= right)
        return;

    int mid = left + (right - left) / 2;

    
    if (right - left < 1000) { 
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
    } else {
        #pragma omp parallel sections
        {
            #pragma omp section
            {
                mergeSort(arr, left, mid);
            }
            #pragma omp section
            {
                mergeSort(arr, mid + 1, right);
            }
        }
    }

    merge(arr, left, mid, right);
}



// Driver code
int main()
{
    auto start=chrono::high_resolution_clock::now();
    int N=1e7;
    vector<int> arr(N);

    for(int i=0;i<N;i++){
        arr[i]= rand()%1000000;
    }
    mergeSort(arr, 0, N - 1);
    auto end=chrono::high_resolution_clock::now();
    chrono::duration<double> diff = end - start;

    cout<<"The total time is "<<diff.count()<<endl;
    return 0;
}
