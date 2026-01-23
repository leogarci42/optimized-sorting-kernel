# CPU Architecture and Optimization Guide

## Modern x86-64 Architecture Overview

### Processor Microarchitecture

#### Pipeline Stages

Modern Intel/AMD processors use deep pipelines (14-20 stages):

1. **Fetch:** Instruction retrieval from L1 I-cache
2. **Decode:** Convert x86 to micro-ops (µops)
3. **Rename:** Register renaming for out-of-order execution
4. **Schedule:** Dispatch to execution units
5. **Execute:** ALU, FPU, SIMD operations
6. **Memory:** L1/L2/L3 cache access
7. **Write-back:** Commit results

**Key Metrics:**
- **Width:** 4-6 instructions decoded per cycle
- **Depth:** 14-20 stages
- **ROB size:** 224-256 entries (Reorder Buffer)
- **Execution ports:** 8-10 parallel units

### Branch Prediction

#### Branch Predictor Types

1. **Static Prediction:**
   - Backward branches: Predict taken (loops)
   - Forward branches: Predict not taken
   - Accuracy: ~60-70%

2. **Dynamic Prediction:**
   - **2-bit saturating counter:** Track branch history
   - **Local predictor:** Per-branch pattern history
   - **Global predictor:** Correlation between branches
   - **Hybrid/Tournament:** Combine multiple predictors
   - Accuracy: ~95-98% on predictable patterns

#### Branch Target Buffer (BTB)

- Cache of branch targets
- Size: 4K-16K entries
- Associativity: 4-8 way
- Predicts target address before decode

**Misprediction Penalty:**

```
Cycles lost = Pipeline depth - Branch resolution stage
            ≈ 15-20 cycles (typical)
```

### Superscalar Execution

#### Out-of-Order Engine

Modern CPUs execute instructions out of order to maximize throughput:

**Execution Ports (Intel Skylake example):**

- **Port 0:** ALU, integer multiply, FP operations
- **Port 1:** ALU, FP operations, SIMD
- **Port 2:** Load operations
- **Port 3:** Load operations  
- **Port 4:** Store data
- **Port 5:** ALU, SIMD, vector operations
- **Port 6:** ALU, branch operations
- **Port 7:** Store address

**Instruction Latencies (cycles):**

| Operation | Latency | Throughput |
|-----------|---------|------------|
| Integer ADD | 1 | 0.25 |
| Integer MUL | 3 | 1.0 |
| Integer DIV | 26-95 | 24-95 |
| FP ADD | 4 | 0.5 |
| FP MUL | 4 | 0.5 |
| FP DIV | 10-14 | 4-8 |

### Memory Hierarchy

#### Cache Architecture

**Typical Configuration (Intel Xeon):**

| Level | Size | Latency | Bandwidth | Shared |
|-------|------|---------|-----------|--------|
| L1 Data | 32-48 KB | 4-5 cycles | ~1 TB/s | Per core |
| L1 Instruction | 32 KB | 4-5 cycles | ~500 GB/s | Per core |
| L2 Unified | 256-512 KB | 12-15 cycles | ~400 GB/s | Per core |
| L3 Unified | 2-64 MB | 40-75 cycles | ~200 GB/s | All cores |
| DRAM | 16-512 GB | 100-300 cycles | ~50-100 GB/s | All cores |

**Cache Line:**
- Size: 64 bytes (typical)
- Contains 16 × 32-bit integers
- False sharing occurs when threads access different data in same line

#### Memory Bandwidth

**Theoretical vs. Practical:**

```
DDR4-3200: 25.6 GB/s per channel (theoretical)
Practical: ~18-22 GB/s (70-85% efficiency)

Dual channel: ~40-45 GB/s
Quad channel: ~80-90 GB/s
```

**Memory Latency Components:**

```
Total latency = CPU cycles + DRAM access + Controller overhead
             ≈ 60-100ns (local NUMA node)
             ≈ 120-200ns (remote NUMA node)
```

### SIMD Extensions

#### Intel SIMD Evolution

1. **MMX (1997):** 64-bit, integer only
2. **SSE (1999):** 128-bit, 4 × float
3. **SSE2 (2001):** 128-bit, 2 × double, integers
4. **SSE3/SSSE3/SSE4:** Enhanced operations
5. **AVX (2011):** 256-bit, 8 × float, 4 × double
6. **AVX2 (2013):** 256-bit with integer operations
7. **AVX-512 (2016):** 512-bit, 16 × float, 8 × double

#### AVX2 Details (Used in this project)

**Registers:**
- 16 YMM registers (YMM0-YMM15)
- 256 bits each = 8 × 32-bit integers
- Can hold 32 × 8-bit, 16 × 16-bit, 8 × 32-bit, or 4 × 64-bit

**Key Instructions:**

```nasm
; Load/Store
vmovdqu ymm0, [rdi]          ; Unaligned load
vmovdqa ymm0, [rdi]          ; Aligned load (32-byte boundary)
vmovdqu [rdi], ymm0          ; Unaligned store

; Comparison
vpminsd ymm0, ymm1, ymm2     ; Min of packed signed 32-bit ints
vpmaxsd ymm0, ymm1, ymm2     ; Max of packed signed 32-bit ints
vpcmpgtd ymm0, ymm1, ymm2    ; Compare greater than

; Permutation
vperm2f128 ymm0, ymm1, ymm2, imm8  ; Permute 128-bit lanes
vpshufd ymm0, ymm1, imm8     ; Shuffle within 128-bit lanes
vpblendw ymm0, ymm1, ymm2, imm8    ; Blend based on mask

; Arithmetic
vpaddd ymm0, ymm1, ymm2      ; Add packed 32-bit integers
vpsubd ymm0, ymm1, ymm2      ; Subtract
vpmulld ymm0, ymm1, ymm2     ; Multiply (low 32 bits)
```

**Performance Characteristics:**

- Latency: 1-3 cycles (most operations)
- Throughput: 0.5-1.0 (operations per cycle)
- Load/Store: Can execute 2 loads + 1 store per cycle

#### AVX-512 Details

**Enhancements over AVX2:**

1. **Width:** 512 bits (16 × 32-bit integers)
2. **Mask Registers:** 8 × k0-k7 for predicated execution
3. **More Registers:** 32 ZMM registers
4. **Gather/Scatter:** Efficient non-contiguous memory access
5. **Embedded Broadcast:** Replicate scalar to vector

**Trade-offs:**
- Higher power consumption
- Potential frequency scaling (lower clock speed)
- Not available on all CPUs (Ice Lake+, Zen 4+)

### Performance Counters

#### Key Performance Metrics

**Hardware Performance Counters (perf):**

```bash
perf stat -e cycles,instructions,branches,branch-misses ./benchmark

Metrics:
- IPC (Instructions Per Cycle): > 2.0 is good
- Branch misprediction rate: < 5% is good
- Cache miss rate: < 10% is good
- Memory bandwidth utilization: > 70% is excellent
```

**Important Events:**

```
cycles                   # Total CPU cycles
instructions            # Retired instructions
branches                # Branch instructions
branch-misses          # Mispredicted branches
cache-references       # L3 cache accesses
cache-misses          # L3 cache misses
L1-dcache-loads       # L1 data cache loads
L1-dcache-load-misses # L1 data cache load misses
```

## Optimization Techniques

### 1. Branch Optimization

#### Branchless Programming

**Technique:** Replace conditional branches with arithmetic/bitwise operations

**Example: Conditional swap**

```c
// Branching version (slow on random data)
if (arr[i] > arr[j]) {
    int tmp = arr[i];
    arr[i] = arr[j];
    arr[j] = tmp;
}

// Branchless version (fast)
int condition = arr[i] > arr[j];
int diff = arr[i] - arr[j];
arr[i] -= diff & -condition;
arr[j] += diff & -condition;
```

**When to Use:**
- Random/unpredictable data
- Critical loops with many branches
- Simple conditions (not complex predicates)

**When NOT to Use:**
- Predictable patterns (branch predictor works well)
- Complex conditions (branchless becomes expensive)
- Short-circuit evaluation needed

### 2. SIMD Vectorization

#### Auto-vectorization

**Compiler Hints:**

```c
// Tell compiler loop is vectorizable
#pragma GCC ivdep  // Ignore vector dependencies
#pragma GCC unroll 8  // Unroll by factor of 8
#pragma omp simd  // OpenMP SIMD pragma

for (int i = 0; i < n; i++) {
    arr[i] = arr[i] * 2 + 1;  // Simple, vectorizable
}
```

**Vectorization Blockers:**

1. Function calls (unless inlined)
2. Complex control flow
3. Non-contiguous memory access
4. Data dependencies

#### Manual SIMD

**Intrinsics Example:**

```c
#include <immintrin.h>

// Vectorized min/max (8 integers at once)
void simd_min_max(int *a, int *b, int *min_out, int *max_out, int n) {
    for (int i = 0; i < n; i += 8) {
        __m256i va = _mm256_loadu_si256((__m256i*)&a[i]);
        __m256i vb = _mm256_loadu_si256((__m256i*)&b[i]);
        
        __m256i vmin = _mm256_min_epi32(va, vb);
        __m256i vmax = _mm256_max_epi32(va, vb);
        
        _mm256_storeu_si256((__m256i*)&min_out[i], vmin);
        _mm256_storeu_si256((__m256i*)&max_out[i], vmax);
    }
}
```

### 3. Cache Optimization

#### Data Layout

**Structure of Arrays (SoA) vs Array of Structures (AoS):**

```c
// AoS - Poor cache utilization for partial access
struct Point {
    float x, y, z;
};
Point points[1000];

// Accessing only x: loads unused y, z
for (int i = 0; i < 1000; i++)
    sum += points[i].x;  // 66% wasted bandwidth

// SoA - Optimal cache utilization
struct Points {
    float x[1000];
    float y[1000];
    float z[1000];
};
Points points;

for (int i = 0; i < 1000; i++)
    sum += points.x[i];  // 100% useful data
```

#### Loop Tiling (Blocking)

**Cache-Oblivious Algorithm:**

```c
// Tiled loop for better cache reuse
#define TILE_SIZE 64

for (int ii = 0; ii < n; ii += TILE_SIZE) {
    for (int jj = 0; jj < n; jj += TILE_SIZE) {
        for (int i = ii; i < min(ii + TILE_SIZE, n); i++) {
            for (int j = jj; j < min(jj + TILE_SIZE, n); j++) {
                // Work stays in cache
            }
        }
    }
}
```

#### Prefetching

```c
// Software prefetch
#include <xmmintrin.h>

for (int i = 0; i < n; i++) {
    _mm_prefetch(&arr[i + 64], _MM_HINT_T0);  // Prefetch to L1
    // Process arr[i]
}
```

### 4. Parallelization

#### Thread Scaling Guidelines

**Amdahl's Law Application:**

For sorting:
- Partitioning: Fully parallel
- Merging: Partially parallel
- Small arrays: Sequential

**Optimal Thread Count:**

```
Threads = min(Physical cores, Array size / Minimum partition size)
```

Typical: 4-16 threads for large arrays

#### NUMA Awareness

**Binding Threads:**

```bash
numactl --cpunodebind=0 --membind=0 ./benchmark
```

**In Code:**

```c
#define _GNU_SOURCE
#include <sched.h>

cpu_set_t cpuset;
CPU_ZERO(&cpuset);
CPU_SET(core_id, &cpuset);
pthread_setaffinity_np(thread, sizeof(cpu_set_t), &cpuset);
```

### 5. Compiler Optimizations

#### GCC/Clang Flags

```makefile
# Optimization levels
-O0  # No optimization (debug)
-O1  # Basic optimization
-O2  # Standard optimization (recommended)
-O3  # Aggressive optimization (may hurt in some cases)
-Ofast  # -O3 + fast-math

# Architecture-specific
-march=native      # Use all CPU features
-march=skylake     # Target specific architecture
-mtune=native      # Optimize scheduling

# Specific optimizations
-ffast-math        # Aggressive FP optimization
-funroll-loops     # Loop unrolling
-finline-functions # Aggressive inlining
-ftree-vectorize   # Enable auto-vectorization
-fno-omit-frame-pointer  # For profiling
```

#### Link-Time Optimization (LTO)

```makefile
CFLAGS += -flto
LDFLAGS += -flto
```

Benefits:
- Cross-file inlining
- Dead code elimination
- Better constant propagation
- 5-15% performance improvement

## Profiling and Analysis

### Tools

#### Linux Perf

```bash
# CPU profiling
perf record -g ./benchmark
perf report

# Cache analysis
perf stat -e cache-references,cache-misses ./benchmark

# Branch prediction
perf stat -e branches,branch-misses ./benchmark
```

#### Intel VTune

```bash
vtune -collect hotspots -result-dir ./vtune_results ./benchmark
vtune-gui ./vtune_results
```

**Analysis Types:**
- Hotspot analysis
- Memory access analysis
- Threading analysis
- Microarchitecture exploration

#### Valgrind Cachegrind

```bash
valgrind --tool=cachegrind ./benchmark
cg_annotate cachegrind.out.<pid>
```

### Benchmarking Best Practices

1. **Warm-up:** Run algorithm once before timing
2. **Multiple runs:** Average 5-10 runs
3. **CPU pinning:** Avoid migration
4. **Frequency scaling:** Disable turbo boost for consistency
5. **Background processes:** Minimize interference

```bash
# Disable turbo boost
echo 1 | sudo tee /sys/devices/system/cpu/intel_pstate/no_turbo

# Set governor to performance
sudo cpupower frequency-set -g performance
```

---

*Last updated: January 23, 2026*
