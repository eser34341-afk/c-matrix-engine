# C-MatrixEngine: Cache-Friendly Linear Algebra & Numerical Solver

A lightweight, zero-dependency numerical computation and matrix library written in C. Designed with a flattened **1D row-major memory layout** to maximize CPU cache locality, minimize cache misses, and provide safe manual memory management.

## Key Features

* **Contiguous Memory Architecture:** Stores 2D matrices in a flattened `double*` array (`row * cols + col`) to eliminate pointer-chasing overhead and improve spatial locality.
* **Memory-Safe API:** Built-in `NULL` pointer guards, out-of-bounds checks, and leak-free lifecycle management (`matrix_create`, `matrix_copy`, `matrix_free`).
* **Cache-Optimized Matrix Multiplication:**
  * **Naive (`i-j-k`):** Baseline implementation demonstrating strided memory access penalties.
  * **Loop Interchange (`i-k-j`):** Reorders loops for sequential row access and SIMD vectorization.
  * **Loop Tiling (Blocking):** Partitions matrices into `64x64` sub-blocks to fit active working sets inside L1/L2 CPU cache for large matrices.
* **Gaussian Elimination with Partial Pivoting:** Solves linear systems ($Ax = b$) with row-swapping for numerical stability and singularity detection (`1e-12` threshold).

## Project Structure

```text
c-matrix-engine/
├── include/
│   └── matrix.h        # Public API & struct definitions
├── src/
│   ├── matrix.c        # Core linear algebra & solver implementations
│   └── main.c          # Performance benchmarks & residual error verification
├── Makefile            # Build automation
└── README.md
```

## Benchmark & Accuracy Results

Tested on **1000 × 1000** double-precision random matrices:

| Algorithm / Operation | Execution Time | Speedup vs. Naive (`-O0`) | Notes |
| :--- | :---: | :---: | :--- |
| **Naive MatMul (`i-j-k`, `-O0`)** | `4.5920 s` | `1.00x` | Unoptimized baseline |
| **Naive MatMul (`i-j-k`, `-O3`)** | `0.6930 s` | `6.63x` | Compiler optimization only |
| **Cache-Friendly (`i-k-j`, `-O3`)** | `0.1370 s` | **`33.52x`** | Sequential L1/L2 access + SIMD (`5.06x` vs `-O3` Naive) |
| **Tiled MatMul (`block=64`, `-O3`)** | `0.1490 s` | **`30.82x`** | Cache blocking (`4.65x` vs `-O3` Naive) |
| **Gauss Solver (`1000x1000`, `-O3`)** | `0.0770 s` | — | Max Residual `||Ax - b||`: `7.345e-13` |

## Build & Run

### Using Make
```bash
make run
```

### Manual Compilation (GCC)
```bash
gcc -O3 -Wall -Wextra -Iinclude src/main.c src/matrix.c -o matrix_engine -lm
./matrix_engine
```