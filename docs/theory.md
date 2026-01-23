# Sorting Algorithms - Theoretical Background

## Introduction

This document provides the theoretical foundation for the sorting algorithms implemented in this project. Understanding these concepts is crucial for optimizing performance in high-performance computing environments.

## Computational Complexity

### Time Complexity Classes

- **O(n²)** - Quadratic: Bubble Sort, Selection Sort, Insertion Sort
- **O(n log n)** - Linearithmic: Quicksort (average), Merge Sort, Heap Sort
- **O(n)** - Linear: Counting Sort, Radix Sort (with constraints)

### Space Complexity

- **O(1)** - In-place: Quicksort, Bubble Sort, Insertion Sort
- **O(n)** - External memory: Merge Sort
- **O(log n)** - Recursion stack: Quicksort, Merge Sort

## Algorithm Analysis

### Bubble Sort

**Time Complexity:**
- Best case: O(n) with early termination
- Average case: O(n²)
- Worst case: O(n²)

**Space Complexity:** O(1)

**Characteristics:**
- Stable sort
- Adaptive (benefits from partially sorted data with optimization)
- In-place
- Poor cache locality

**Mathematical Analysis:**

For an array of size n, the number of comparisons is:

$$\sum_{i=1}^{n-1} (n-i) = \frac{n(n-1)}{2} = O(n^2)$$

Number of swaps in worst case (reverse sorted):

$$\text{swaps} = \frac{n(n-1)}{2}$$

### Quicksort

**Time Complexity:**
- Best case: O(n log n) - balanced partitions
- Average case: O(n log n)
- Worst case: O(n²) - poor pivot selection

**Space Complexity:** O(log n) for recursion stack

**Characteristics:**
- Unstable sort (can be made stable with modifications)
- Not adaptive
- In-place
- Cache-friendly with good pivot selection

**Recurrence Relation:**

For balanced partitions:

$$T(n) = 2T(n/2) + O(n)$$

Using the Master Theorem:

$$T(n) = O(n \log n)$$

**Pivot Selection Strategies:**

1. **First element:** O(n²) on sorted data
2. **Random:** Expected O(n log n)
3. **Median-of-three:** Improved performance, reduces worst-case probability
4. **Median-of-medians:** Guaranteed O(n log n) but high constant factor

### Branchless Quicksort

**Key Innovation:** Eliminate conditional branches using bitwise operations

**Branch Prediction Impact:**

Modern CPUs use branch prediction with ~95% accuracy on predictable patterns. Random data causes ~50% mispredictions, each costing 10-20 cycles.

**Branchless Swap Logic:**

```c
int32_t mask = (arr[j] - pivot) >> 31;  // -1 if arr[j] < pivot, 0 otherwise
int dx = arr[j] ^ arr[i];
dx &= mask;  // Zero out if condition false
arr[j] ^= dx;
arr[i] ^= dx;
i += (size_t)(mask & 1);
```

**Performance Gain:**
- Random data: 10-30% improvement
- Sorted data: 5-10% improvement
- Reduces CPU pipeline stalls

## SIMD Vectorization Theory

### Vector Processing Model

SIMD (Single Instruction Multiple Data) processes multiple data elements in parallel:

- **AVX2:** 256-bit registers → 8 × 32-bit integers
- **AVX-512:** 512-bit registers → 16 × 32-bit integers

### Bitonic Sorting Network

A comparison network with depth O(log² n) that can be fully parallelized.

**Properties:**
- **Oblivious:** Compare sequence independent of data
- **Data-parallel:** All comparisons at same level execute simultaneously
- **Optimal for small n:** Best for n ≤ 32 with SIMD

**Stages for n elements:**

$$\text{stages} = \frac{\log n (\log n + 1)}{2}$$

For n=8: 6 stages
For n=16: 10 stages

**Bitonic Sequence:**

A sequence is bitonic if it first increases then decreases, or can be circularly shifted to do so.

**Bitonic Merge:**
- Input: Two sorted sequences of n/2 elements
- Output: One sorted sequence of n elements
- Complexity: O(log n) parallel steps

### SIMD Performance Model

**Theoretical Speedup:**

$$S = \frac{\text{scalar operations}}{\text{vector operations}} \times \frac{\text{vector width}}{\text{scalar width}}$$

For AVX2 with 8-way parallelism:

$$S_{theoretical} = 8$$

Actual speedup: 2-4x due to:
- Memory bandwidth limitations
- Alignment requirements
- Gather/scatter overhead
- Tail handling (n not multiple of vector width)

## Parallel Sorting Theory

### Parallel Quicksort

**Work-Depth Model:**

- **Work:** Total operations = O(n log n)
- **Depth:** Critical path length = O(log² n) expected
- **Parallelism:** Work/Depth = O(n log n / log² n) = O(n/log n)

**Amdahl's Law:**

Maximum speedup with p processors:

$$S(p) = \frac{1}{(1-P) + \frac{P}{p}}$$

Where P is the parallel fraction.

For sorting with 95% parallelizable work:

- 4 cores: 3.48x speedup
- 8 cores: 5.93x speedup
- 16 cores: 9.14x speedup

**Load Balancing:**

Ideal partition creates equal-sized subarrays. Unbalanced partitions reduce parallelism:

$$\text{efficiency} = \frac{\min(\text{partition sizes})}{\max(\text{partition sizes})}$$

### Cache Complexity

**Cache-Oblivious Algorithm:**

Optimal cache usage without knowing cache parameters.

**Quicksort Cache Misses:**

For cache size M and block size B:

$$\text{misses} = O\left(\frac{n}{B} \log_{M/B} \frac{n}{M}\right)$$

**Cache-Friendly Optimizations:**

1. **Small array cutoff:** Use insertion sort for n < threshold
2. **Partition size:** Keep working set in cache
3. **Sequential memory access:** Improves prefetching

## Stability Analysis

**Stable Sort:** Preserves relative order of equal elements

- **Stable:** Bubble Sort, Merge Sort, Insertion Sort
- **Unstable:** Quicksort, Heap Sort

**Why Quicksort is Unstable:**

Partitioning may swap equal elements, changing their relative order.

**Making Quicksort Stable:**

Store original indices and use as tiebreaker - increases space to O(n).

## Adaptive Algorithms

**Adaptive Sort:** Performance improves on nearly-sorted input

**Measures of Disorder:**

1. **Inversions:** Pairs (i,j) where i < j but arr[i] > arr[j]
2. **Runs:** Maximal sorted subsequences
3. **Inversions per element:** Average disorder

**Insertion Sort Adaptivity:**

For k inversions:

$$T(n) = O(n + k)$$

Best case (sorted): O(n)

## Comparison Lower Bound

**Theorem:** Any comparison-based sorting algorithm requires Ω(n log n) comparisons in the worst case.

**Proof Sketch:**

Decision tree model:
- Each comparison is a binary decision
- n! possible permutations to distinguish
- Tree height h must satisfy: 2^h ≥ n!
- Using Stirling's approximation:

$$h \geq \log_2(n!) = \Omega(n \log n)$$

## Integer Sorting

**Beyond Comparison Sort:**

When integers are in range [0, k]:

- **Counting Sort:** O(n + k) time, O(k) space
- **Radix Sort:** O(d(n + k)) where d = number of digits
- **Bucket Sort:** O(n) average case with uniform distribution

## Practical Considerations

### Threshold Selection

**Insertion Sort Cutoff:**

Optimal threshold depends on:
- Constant factors of each algorithm
- Cache line size (typically 64 bytes)
- CPU instruction latency

Typical values: 10-32 elements

Empirical formula:

$$threshold = \lceil C \times \frac{\text{cache line size}}{\text{element size}} \rceil$$

Where C ≈ 1-2

### Branch Misprediction Cost

**Modern CPU Pipeline:**

1. Fetch
2. Decode
3. Execute
4. Memory
5. Write-back

**Misprediction Penalty:**
- Pipeline flush: 10-20 cycles
- Frequency: 50% on random data
- Total cost: 5-10 cycles per comparison

**Branchless Benefit:**

Replaces 50% mispredictions (10-20 cycles) with guaranteed execution (2-3 cycles).

## References

1. Cormen, T.H., et al. "Introduction to Algorithms" (4th ed., 2022)
2. Knuth, D.E. "The Art of Computer Programming, Vol. 3: Sorting and Searching" (2nd ed., 1998)
3. Intel. "Intel 64 and IA-32 Architectures Optimization Reference Manual" (2023)
4. Lemire, D. "Vectorized Algorithms for Sort and Search" (2021)
5. Blelloch, G.E. "Programming Parallel Algorithms" (1996)

---

*Last updated: January 23, 2026*
