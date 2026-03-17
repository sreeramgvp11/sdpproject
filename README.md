# Parallel Computing Project: Sequential vs OpenMP vs MPI

This repository contains C++ implementations of core computational problems using three execution models:

- **Sequential**
- **OpenMP**
- **MPI**

The goal of the project is to study and compare the performance of parallel programming techniques on classic compute-intensive workloads.

## Project Overview

This project includes implementations of:

- **Matrix Multiplication** (Strassen-based in the sequential version)
- **Merge Sort**
- **N-Body Simulation**

These programs are organized into separate folders for each execution model so that their performance, scalability, and behavior can be compared more easily.

## Repository Structure

```text
sdpproject/
├── sequential/
│   ├── matrix_multiplication.cpp
│   ├── merge_sort.cpp
│   ├── nbody_simulation.cpp
│   ├── analysis.png
│   ├── analysis.txt
│   └── output/binary files
│
├── openmp/
│   ├── matrix_multiplication.cpp
│   ├── merge_sort.cpp
│   ├── nbody_simulation.cpp
│   ├── howtoexecute
│   └── output/binary files
│
├── mpi/
│   ├── merge_sort.cpp
│   ├── nbody_simulation.cpp
│   ├── sample.cpp
│   ├── howtoexecute
│   └── sample_mpi
│
├── images/
├── document.pdf
├── OpenMP-API-Specification-5.0.pdf
├── notes.docx
├── notes.odt
├── resultnoting
└── sample.cpp
