#include "sort.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#define TEST_PASS "\033[32m[PASS]\033[0m"
#define TEST_FAIL "\033[31m[FAIL]\033[0m"
#define TEST_INFO "\033[34m[INFO]\033[0m"

typedef struct s_test_case
{
    const char *name;
    void (*sort_func)(int*, size_t);
    size_t test_sizes[5];
} t_test_case;

static int test_empty_array(void (*sort_func)(int*, size_t))
{
    int arr[1];
    sort_func(arr, 0);
    return 1;
}

static int test_single_element(void (*sort_func)(int*, size_t))
{
    int arr[] = {42};
    sort_func(arr, 1);
    return arr[0] == 42;
}

static int test_two_elements(void (*sort_func)(int*, size_t))
{
    int arr1[] = {2, 1};
    sort_func(arr1, 2);
    if (arr1[0] != 1 || arr1[1] != 2)
        return 0;
    
    int arr2[] = {1, 2};
    sort_func(arr2, 2);
    if (arr2[0] != 1 || arr2[1] != 2)
        return 0;
    
    return 1;
}

static int test_sorted_array(void (*sort_func)(int*, size_t), size_t n)
{
    int *arr = malloc(n * sizeof(int));
    if (!arr)
        return 0;
    
    generate_sorted_array(arr, n);
    sort_func(arr, n);
    int result = is_sorted(arr, n);
    
    free(arr);
    return result;
}

static int test_reverse_sorted(void (*sort_func)(int*, size_t), size_t n)
{
    int *arr = malloc(n * sizeof(int));
    if (!arr)
        return 0;
    
    generate_reverse_sorted_array(arr, n);
    sort_func(arr, n);
    int result = is_sorted(arr, n);
    
    free(arr);
    return result;
}

static int test_random_array(void (*sort_func)(int*, size_t), size_t n)
{
    int *arr = malloc(n * sizeof(int));
    if (!arr)
        return 0;
    
    generate_random_array(arr, n, -10000, 10000);
    sort_func(arr, n);
    int result = is_sorted(arr, n);
    
    free(arr);
    return result;
}

static int test_duplicates(void (*sort_func)(int*, size_t), size_t n)
{
    int *arr = malloc(n * sizeof(int));
    if (!arr)
        return 0;
    
    generate_duplicates_array(arr, n, 10);
    sort_func(arr, n);
    int result = is_sorted(arr, n);
    
    free(arr);
    return result;
}

static int test_all_same(void (*sort_func)(int*, size_t), size_t n)
{
    int *arr = malloc(n * sizeof(int));
    if (!arr)
        return 0;
    
    for (size_t i = 0; i < n; i++)
        arr[i] = 42;
    
    sort_func(arr, n);
    int result = is_sorted(arr, n);
    
    free(arr);
    return result;
}

static int test_partially_sorted(void (*sort_func)(int*, size_t), size_t n)
{
    int *arr = malloc(n * sizeof(int));
    if (!arr)
        return 0;
    
    generate_partially_sorted_array(arr, n);
    sort_func(arr, n);
    int result = is_sorted(arr, n);
    
    free(arr);
    return result;
}

static int test_negative_numbers(void (*sort_func)(int*, size_t), size_t n)
{
    int *arr = malloc(n * sizeof(int));
    if (!arr)
        return 0;
    
    generate_random_array(arr, n, -10000, -1);
    sort_func(arr, n);
    int result = is_sorted(arr, n);
    
    free(arr);
    return result;
}

static int test_mixed_signs(void (*sort_func)(int*, size_t), size_t n)
{
    int *arr = malloc(n * sizeof(int));
    if (!arr)
        return 0;
    
    generate_random_array(arr, n, -5000, 5000);
    sort_func(arr, n);
    int result = is_sorted(arr, n);
    
    free(arr);
    return result;
}

static void run_test_suite(const char *name, void (*sort_func)(int*, size_t))
{
    printf("\n%s Testing: %s %s\n", TEST_INFO, name, TEST_INFO);
    printf("==========================================\n");
    
    int total = 0;
    int passed = 0;
    
    printf("%-35s", "Empty array:");
    if (test_empty_array(sort_func)) {
        printf("%s\n", TEST_PASS);
        passed++;
    } else {
        printf("%s\n", TEST_FAIL);
    }
    total++;
    
    printf("%-35s", "Single element:");
    if (test_single_element(sort_func)) {
        printf("%s\n", TEST_PASS);
        passed++;
    } else {
        printf("%s\n", TEST_FAIL);
    }
    total++;
    
    printf("%-35s", "Two elements:");
    if (test_two_elements(sort_func)) {
        printf("%s\n", TEST_PASS);
        passed++;
    } else {
        printf("%s\n", TEST_FAIL);
    }
    total++;
    
    size_t sizes[] = {10, 100, 1000, 10000};
    
    for (int i = 0; i < 4; i++)
    {
        char test_name[50];
        
        snprintf(test_name, sizeof(test_name), "Sorted array (n=%zu):", sizes[i]);
        printf("%-35s", test_name);
        if (test_sorted_array(sort_func, sizes[i])) {
            printf("%s\n", TEST_PASS);
            passed++;
        } else {
            printf("%s\n", TEST_FAIL);
        }
        total++;
        
        snprintf(test_name, sizeof(test_name), "Reverse sorted (n=%zu):", sizes[i]);
        printf("%-35s", test_name);
        if (test_reverse_sorted(sort_func, sizes[i])) {
            printf("%s\n", TEST_PASS);
            passed++;
        } else {
            printf("%s\n", TEST_FAIL);
        }
        total++;
        
        snprintf(test_name, sizeof(test_name), "Random array (n=%zu):", sizes[i]);
        printf("%-35s", test_name);
        if (test_random_array(sort_func, sizes[i])) {
            printf("%s\n", TEST_PASS);
            passed++;
        } else {
            printf("%s\n", TEST_FAIL);
        }
        total++;
        
        snprintf(test_name, sizeof(test_name), "With duplicates (n=%zu):", sizes[i]);
        printf("%-35s", test_name);
        if (test_duplicates(sort_func, sizes[i])) {
            printf("%s\n", TEST_PASS);
            passed++;
        } else {
            printf("%s\n", TEST_FAIL);
        }
        total++;
        
        snprintf(test_name, sizeof(test_name), "All same (n=%zu):", sizes[i]);
        printf("%-35s", test_name);
        if (test_all_same(sort_func, sizes[i])) {
            printf("%s\n", TEST_PASS);
            passed++;
        } else {
            printf("%s\n", TEST_FAIL);
        }
        total++;
        
        snprintf(test_name, sizeof(test_name), "Partially sorted (n=%zu):", sizes[i]);
        printf("%-35s", test_name);
        if (test_partially_sorted(sort_func, sizes[i])) {
            printf("%s\n", TEST_PASS);
            passed++;
        } else {
            printf("%s\n", TEST_FAIL);
        }
        total++;
        
        snprintf(test_name, sizeof(test_name), "Negative numbers (n=%zu):", sizes[i]);
        printf("%-35s", test_name);
        if (test_negative_numbers(sort_func, sizes[i])) {
            printf("%s\n", TEST_PASS);
            passed++;
        } else {
            printf("%s\n", TEST_FAIL);
        }
        total++;
        
        snprintf(test_name, sizeof(test_name), "Mixed signs (n=%zu):", sizes[i]);
        printf("%-35s", test_name);
        if (test_mixed_signs(sort_func, sizes[i])) {
            printf("%s\n", TEST_PASS);
            passed++;
        } else {
            printf("%s\n", TEST_FAIL);
        }
        total++;
    }
    
    printf("\n%s Results: %d/%d tests passed (%.1f%%) %s\n",
           TEST_INFO, passed, total, (100.0 * passed) / total, TEST_INFO);
    
    if (passed == total)
        printf("\033[32m✓ All tests passed!\033[0m\n");
    else
        printf("\033[31m✗ Some tests failed!\033[0m\n");
}

int main(void)
{
    printf("\n");
    printf("╔════════════════════════════════════════╗\n");
    printf("║  OPTIMIZED SORTING KERNEL TEST SUITE  ║\n");
    printf("╚════════════════════════════════════════╝\n");
    
    seed_random_value(12345);
    
    run_test_suite("Bubble Sort", bubble_sort);
    run_test_suite("Bubble Sort (while)", bubble_sort_bis);
    run_test_suite("Baseline Quicksort", baseline_quicksort);
    run_test_suite("Branchless Quicksort", branchless_quicksort);
    run_test_suite("SIMD Sort", simd_sort);
    run_test_suite("Parallel Sort", parallel_sort);
    
    printf("\n╔════════════════════════════════════════╗\n");
    printf("║         TEST SUITE COMPLETED           ║\n");
    printf("╚════════════════════════════════════════╝\n\n");
    
    return 0;
}
