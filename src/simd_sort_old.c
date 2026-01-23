#include "sort.h"
#include <immintrin.h>
#include <string.h>

static inline void simd_sort_8(__m256i *vec)
{
    __m256i tmp;
    
    __m256i perm1 = _mm256_shuffle_epi32(*vec, 0xB1); // Swap adjacent
    *vec = _mm256_min_epi32(*vec, perm1);
    tmp = _mm256_max_epi32(*vec, perm1);
    *vec = _mm256_blend_epi32(*vec, tmp, 0xAA);
    
    __m256i perm2 = _mm256_shuffle_epi32(*vec, 0x4E);
    *vec = _mm256_min_epi32(*vec, perm2);
    tmp = _mm256_max_epi32(*vec, perm2);
    *vec = _mm256_blend_epi32(*vec, tmp, 0xCC);
    
    *vec = _mm256_shuffle_epi32(*vec, 0xB1);
    perm1 = _mm256_shuffle_epi32(*vec, 0xB1);
    *vec = _mm256_min_epi32(*vec, perm1);
    tmp = _mm256_max_epi32(*vec, perm1);
    *vec = _mm256_blend_epi32(*vec, tmp, 0xAA);
}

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

static inline void bitonic_merge_8(__m256i *a, __m256i *b)
{
    __m256i tmp1 = _mm256_min_epi32(*a, *b);
    __m256i tmp2 = _mm256_max_epi32(*a, *b);
    *a = tmp1;
    *b = tmp2;
}

static size_t simd_partition(int *arr, size_t low, size_t high)
{
    int pivot = arr[high];
    __m256i vpivot = _mm256_set1_epi32(pivot);
    size_t i = low;
    size_t j = low;
    
    while (j + 8 <= high)
    {
        __m256i chunk = _mm256_loadu_si256((__m256i*)&arr[j]);
        
        for (int k = 0; k < 8 && j < high; k++, j++)
        {
            if (arr[j] < pivot)
            {
                int tmp = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp;
                i++;
            }
        }
    }
    
    while (j < high)
    {
        if (arr[j] < pivot)
        {
            int tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
        }
        j++;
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
