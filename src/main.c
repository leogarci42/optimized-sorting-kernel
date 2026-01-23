#include "sort.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║              Optimized Sorting Kernel                          ║\n");
    printf("║    High-Performance Sorting Algorithms for x86-64 Processors   ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n\n");
    
    printf("Available algorithms:\n");
    printf("  - bubble_sort()              : O(n²) baseline algorithm\n");
    printf("  - bubble_sort_bis()          : O(n²) while-loop variant\n");
    printf("  - baseline_quicksort()       : O(n log n) with median-of-three\n");
    printf("  - branchless_quicksort()     : O(n log n) branch-prediction optimized\n");
    printf("  - simd_sort()                : O(n log n) with AVX2 vectorization\n");
    printf("  - parallel_sort()            : O(n log n) multi-threaded\n\n");
    
    printf("Utility functions:\n");
    printf("  - generate_random_array()    : Create random integer array\n");
    printf("  - generate_sorted_array()    : Create pre-sorted array\n");
    printf("  - is_sorted()                : Verify array is sorted\n");
    printf("  - get_time_seconds()         : High-precision timing\n\n");
    
    printf("Make targets:\n");
    printf("  make                         : Build main library\n");
    printf("  make benchmark               : Build benchmark executable\n");
    printf("  make test                    : Build and run all tests\n");
    printf("  make test_correctness        : Run correctness tests only\n");
    printf("  make test_performance        : Build performance tests\n");
    printf("  make datasets                : Build dataset generator\n");
    printf("  make report                  : Generate performance report\n");
    printf("  make debug                   : Build with debug symbols\n");
    printf("  make clean                   : Remove object files\n");
    printf("  make fclean                  : Remove all build artifacts\n");
    printf("  make re                      : Clean rebuild\n\n");
    
    printf("Documentation:\n");
    printf("  docs/theory.md               : Algorithm theory & complexity\n");
    printf("  docs/cpu_architecture.md     : CPU optimization guide\n");
    printf("  docs/results.md              : Performance results\n");
    printf("  README.md                    : Project overview\n\n");
    
    printf("Quick performance test:\n");
    printf("════════════════════════════════════════════════════════════════\n");
    
    size_t n = 10000;
    int *arr = malloc(n * sizeof(int));
    if (!arr)
        return 1;
    
    generate_random_array(arr, n, 0, 100000);
    
    double start = get_time_seconds();
    branchless_quicksort(arr, n);
    double end = get_time_seconds();
    
    printf("Branchless Quicksort (n=%zu): %.6f seconds\n", n, end - start);
    printf("Status: %s\n", is_sorted(arr, n) ? "✓ Sorted correctly" : "✗ Error!");
    
    free(arr);
    return 0;
}
