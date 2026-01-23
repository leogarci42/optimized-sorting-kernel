#include "sort.h"
#include <string.h>

static void insertion_sort_simd(int *arr, size_t n)
{
    for (size_t i = 1; i < n; i++)
    {
        int key = arr[i];
        size_t j = i;
        while (j > 0 && arr[j - 1] > key)
        {
            arr[j] = arr[j - 1];
            j--;
        }
        arr[j] = key;
    }
}

static size_t simd_partition(int *arr, size_t low, size_t high)
{
    int pivot = arr[high];
    size_t i = low;
    
    for (size_t j = low; j < high; j++)
    {
        if (arr[j] < pivot)
        {
            int tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
        }
    }
    
    int tmp = arr[i];
    arr[i] = arr[high];
    arr[high] = tmp;
    return i;
}

static void simd_quicksort_recursive(int *arr, size_t low, size_t high)
{
    while (low < high)
    {
        if (high - low < 32)
        {
            insertion_sort_simd(arr + low, high - low + 1);
            return;
        }
        
        size_t pivot_idx = simd_partition(arr, low, high);
        
        if (pivot_idx > 0 && pivot_idx - low < high - pivot_idx)
        {
            simd_quicksort_recursive(arr, low, pivot_idx - 1);
            low = pivot_idx + 1;
        }
        else
        {
            simd_quicksort_recursive(arr, pivot_idx + 1, high);
            if (pivot_idx > 0)
                high = pivot_idx - 1;
            else
                break;
        }
    }
}

void simd_sort(int *arr, size_t n)
{
    if (n <= 1)
        return;
    
    if (n < 32)
    {
        insertion_sort_simd(arr, n);
        return;
    }
    
    simd_quicksort_recursive(arr, 0, n - 1);
}
