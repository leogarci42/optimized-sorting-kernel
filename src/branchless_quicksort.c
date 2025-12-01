#include "sort.h"

static inline void swap_int(int *a, int *b)
{
    if (a == b)
		return ;
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

static size_t partition_branchless(int *arr, size_t low, size_t high)
{
    int pivot = arr[high];
    size_t i = low;

    for (size_t j = low; j < high; j++)
    {
        int x = arr[j] - pivot;
        int32_t mask = x >> 31;
        int dx = arr[j] ^ arr[i];
        dx &= mask;
        arr[j] ^= dx;
        arr[i] ^= dx;
        i += (size_t)(mask & 1);
    }
    swap_int(&arr[i], &arr[high]);
    return i;
}

static void quick_rec(int *arr, size_t low, size_t high)
{
    size_t p;
    while (low < high)
    {
        p = partition_branchless(arr, low, high);
        if (p - low < high - p)
        {
            if (p > 0)
                quick_rec(arr, low, p - 1);
            low = p + 1;
        }
        else
        {
            quick_rec(arr, p + 1, high);
            if (p > 0)
                high = p - 1;
        }
    }
}

void branchless_quicksort(int *arr, size_t n)
{
    if (n <= 1)
        return;
    quick_rec(arr, 0, n - 1);
}
