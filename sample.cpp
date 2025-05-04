#include <iostream>
#include <omp.h>

using namespace std;


int main(){

    int thread_id;
    #pragma omp parallel private(thread_id)
    {
        thread_id=omp_get_thread_num();
        cout<<"The thread id is "<<thread_id<<endl;
    }
    return 0;
}