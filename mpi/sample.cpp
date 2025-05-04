#include <iostream>
#include <mpi.h>

using namespace std;
int main(int argc, char** argv){
    MPI_Init(&argc,&argv);

    int world_size;
    MPI_Comm_size(MPI_COMM_WORLD, &world_size);

    int world_rank;
    MPI_Comm_size(MPI_COMM_WORLD, &world_rank);

    cout<<"Hello from he processo" <<world_rank<<"out of "<<world_size<<"processes."<<endl;
}