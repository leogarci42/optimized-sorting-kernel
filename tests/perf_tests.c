#include "sort.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_RUNS 5
#define NUM_ALGORITHMS 6

typedef struct s_benchmark_result
{
    const char *algorithm_name;
    double avg_time;
    double min_time;
    double max_time;
    double std_dev;
    size_t comparisons;
} t_benchmark_result;

typedef struct s_sort_algorithm
{
    const char *name;
    void (*func)(int*, size_t);
} t_sort_algorithm;

static double calculate_std_dev(double *times, int n, double avg)
{
    double sum = 0.0;
    for (int i = 0; i < n; i++)
    {
        double diff = times[i] - avg;
        sum += diff * diff;
    }
    return sqrt(sum / n);
}

static t_benchmark_result benchmark_algorithm(
    const char *name,
    void (*sort_func)(int*, size_t),
    int *original_arr,
    size_t n,
    int runs)
{
    t_benchmark_result result = {0};
    result.algorithm_name = name;
    result.min_time = 1e9;
    result.max_time = 0;
    
    double *times = malloc(runs * sizeof(double));
    double total_time = 0;
    
    int *arr = malloc(n * sizeof(int));
    
    for (int run = 0; run < runs; run++)
    {
        memcpy(arr, original_arr, n * sizeof(int));
        
        double start = get_time_seconds();
        sort_func(arr, n);
        double end = get_time_seconds();
        double elapsed = end - start;
        
        times[run] = elapsed;
        total_time += elapsed;
        
        if (elapsed < result.min_time)
            result.min_time = elapsed;
        if (elapsed > result.max_time)
            result.max_time = elapsed;
        
        if (!is_sorted(arr, n))
        {
            printf("ERROR: %s produced unsorted array!\n", name);
            result.avg_time = -1;
            free(arr);
            free(times);
            return result;
        }
    }
    
    result.avg_time = total_time / runs;
    result.std_dev = calculate_std_dev(times, runs, result.avg_time);
    
    free(arr);
    free(times);
    return result;
}

static void print_results_table(t_benchmark_result *results, int count, size_t n)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                         BENCHMARK RESULTS (n=%zu)%-25s║\n", n, "");
    printf("╠════════════════════════════╦═══════════════╦═══════════════╦═══════════════╣\n");
    printf("║ Algorithm                  ║ Avg Time (s)  ║ Min Time (s)  ║ Max Time (s)  ║\n");
    printf("╠════════════════════════════╬═══════════════╬═══════════════╬═══════════════╣\n");
    
    for (int i = 0; i < count; i++)
    {
        if (results[i].avg_time < 0)
        {
            printf("║ %-26s ║    FAILED     ║    FAILED     ║    FAILED     ║\n",
                   results[i].algorithm_name);
        }
        else
        {
            printf("║ %-26s ║ %13.6f ║ %13.6f ║ %13.6f ║\n",
                   results[i].algorithm_name,
                   results[i].avg_time,
                   results[i].min_time,
                   results[i].max_time);
        }
    }
    
    printf("╚════════════════════════════╩═══════════════╩═══════════════╩═══════════════╝\n");
}

static void print_speedup_comparison(t_benchmark_result *results, int count)
{
    double baseline_time = results[0].avg_time;
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║              RELATIVE PERFORMANCE vs Bubble Sort               ║\n");
    printf("╠════════════════════════════╦═══════════════╦═══════════════════╣\n");
    printf("║ Algorithm                  ║ Speedup       ║ Status            ║\n");
    printf("╠════════════════════════════╬═══════════════╬═══════════════════╣\n");
    
    for (int i = 0; i < count; i++)
    {
        if (results[i].avg_time < 0)
        {
            printf("║ %-26s ║    FAILED     ║ FAILED            ║\n",
                   results[i].algorithm_name);
        }
        else
        {
            double speedup = baseline_time / results[i].avg_time;
            const char *status;
            
            if (speedup > 10)
                status = "Excellent ✓✓✓";
            else if (speedup > 5)
                status = "Very Good ✓✓";
            else if (speedup > 2)
                status = "Good ✓";
            else if (speedup > 1)
                status = "Better";
            else
                status = "Baseline";
            
            printf("║ %-26s ║ %10.2fx   ║ %-17s ║\n",
                   results[i].algorithm_name,
                   speedup,
                   status);
        }
    }
    
    printf("╚════════════════════════════╩═══════════════╩═══════════════════╝\n");
}

static void run_benchmark_suite(size_t n, const char *dataset_name,
                                void (*generate_func)(int*, size_t))
{
    printf("\n");
    printf("═══════════════════════════════════════════════════════════════════════════\n");
    printf("  Dataset: %s | Size: %zu elements | Runs: %d\n", dataset_name, n, NUM_RUNS);
    printf("═══════════════════════════════════════════════════════════════════════════\n");
    
    int *arr = malloc(n * sizeof(int));
    if (!arr)
    {
        printf("ERROR: Failed to allocate memory for array\n");
        return;
    }
    
    generate_func(arr, n);
    
    t_sort_algorithm algorithms[] = {
        {"Bubble Sort", bubble_sort},
        {"Bubble Sort (while)", bubble_sort_bis},
        {"Baseline Quicksort", baseline_quicksort},
        {"Branchless Quicksort", branchless_quicksort},
        {"SIMD Sort", simd_sort},
        {"Parallel Sort", parallel_sort}
    };
    
    int num_algs = sizeof(algorithms) / sizeof(algorithms[0]);
    t_benchmark_result *results = malloc(num_algs * sizeof(t_benchmark_result));
    
    for (int i = 0; i < num_algs; i++)
    {
        printf("Benchmarking: %-26s ", algorithms[i].name);
        fflush(stdout);
        
        results[i] = benchmark_algorithm(
            algorithms[i].name,
            algorithms[i].func,
            arr,
            n,
            NUM_RUNS
        );
        
        if (results[i].avg_time >= 0)
            printf("[✓]\n");
        else
            printf("[✗]\n");
    }
    
    print_results_table(results, num_algs, n);
    print_speedup_comparison(results, num_algs);
    
    free(arr);
    free(results);
}

static void run_pattern_benchmarks(size_t n)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║            PATTERN-SPECIFIC PERFORMANCE ANALYSIS               ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n");
    
    run_benchmark_suite(n, "Random Data", 
        (void (*)(int*, size_t))generate_random_array);
    
    run_benchmark_suite(n, "Already Sorted", 
        generate_sorted_array);
    
    run_benchmark_suite(n, "Reverse Sorted", 
        generate_reverse_sorted_array);
    
    run_benchmark_suite(n, "Partially Sorted (90%)", 
        generate_partially_sorted_array);
}

static void run_scalability_test(void)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║                     SCALABILITY ANALYSIS                       ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n");
    
    size_t sizes[] = {100, 500, 1000, 5000, 10000, 50000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    printf("\nTesting Branchless Quicksort scalability:\n");
    printf("═══════════════════════════════════════════════════════════════\n");
    
    for (int i = 0; i < num_sizes; i++)
    {
        int *arr = malloc(sizes[i] * sizeof(int));
        generate_random_array(arr, sizes[i], 0, 100000);
        
        double start = get_time_seconds();
        branchless_quicksort(arr, sizes[i]);
        double end = get_time_seconds();
        
        printf("n = %6zu: %.6f seconds\n", sizes[i], end - start);
        
        free(arr);
    }
}

int main(void)
{
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║       OPTIMIZED SORTING KERNEL - PERFORMANCE TESTS             ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n");
    
    seed_random_value(42);
    
    run_pattern_benchmarks(10000);
    
    run_scalability_test();
    
    printf("\n");
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║              PERFORMANCE TESTS COMPLETED                       ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n\n");
    
    return 0;
}
