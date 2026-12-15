# C-MatrixEngine: Cache-Friendly Linear Algebra & Numerical Solver

A lightweight matrix library written in C with no external dependencies (only the C standard library and `libm`). It uses a flattened 1D row-major memory layout to improve cache locality and provides explicit, safe manual memory management.

## Key Features

- **Contiguous memory layout:** 2D matrices are stored in a single flattened `double*` array (`row * cols + col`), which avoids pointer chasing and improves spatial locality.
- **Defensive API:** NULL pointer guards, bounds checks, and explicit lifecycle functions (`matrix_create`, `matrix_copy`, `matrix_free`).
- **Three matrix multiplication strategies:**
  - **Naive (i-j-k):** baseline implementation with strided access to `B`.
  - **Loop interchange (i-k-j):** sequential row access, which allows compiler auto-vectorization at `-O3`.
  - **Loop tiling (blocking):** partitions matrices into 64x64 sub-blocks so the working set fits in L1/L2 cache.
- **Gaussian elimination with partial pivoting:** solves linear systems (`Ax = b`) using row swapping for numerical stability and detects singular matrices (pivot threshold `1e-12`).

## Project Structure

```
c-matrix-engine/
├── include/
│   └── matrix.h        # Public API & struct definitions
├── src/
│   ├── matrix.c        # Core linear algebra & solver implementations
│   └── main.c          # Benchmarks & residual error verification
├── Makefile            # Build automation
└── README.md
```

## Benchmark & Accuracy Results

Tested on 1000 x 1000 double-precision random matrices.

**Environment:** AMD Ryzen 7 7435HS, GCC 16.2.0, Windows, best of `<3>` runs.

| Operation | Time | Speedup vs. Naive `-O0` | Speedup vs. Naive `-O3` | Notes |
|---|---|---|---|---|
| Naive (i-j-k), `-O0` | 4.5920 s | 1.00x | - | Unoptimized baseline |
| Naive (i-j-k), `-O3` | 0.6930 s | 6.63x | 1.00x | Compiler optimization only |
| Cache-friendly (i-k-j), `-O3` | 0.1370 s | 33.52x | 5.06x | Sequential access + auto-vectorization |
| Tiled (block=64), `-O3` | 0.1490 s | 30.82x | 4.65x | Cache blocking |
| Gauss solver, `-O3` | 0.0770 s | - | - | Max residual `7.3e-13` |

**Notes:**

- The "vs. Naive `-O3`" column isolates the gain from the memory access pattern rather than from compiler optimization.
- All three multiplication variants produce identical results (checksum `247.8690`).
- At 1000 x 1000, tiling gives no additional gain over i-k-j, since hardware prefetching already handles sequential row access well.
- Solution accuracy is verified with the residual `||Ax - b||` (max-norm).

## Build & Run

### Using Make

```bash
make run
```

On Windows without `make`, use the manual GCC command below (or `mingw32-make`).

### Manual compilation (GCC)

```bash
gcc -O3 -Wall -Wextra -Iinclude src/main.c src/matrix.c -o matrix_engine -lm
./matrix_engine
```

On Windows PowerShell, run `.\matrix_engine.exe` instead.
