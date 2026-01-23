#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/time.h>

void generate_random_array(int *arr, size_t n, int min, int max)
{
    if (!arr || n == 0)
        return;
    
    for (size_t i = 0; i < n; i++)
        arr[i] = min + (rand() % (max - min + 1));
}

void generate_sorted_array(int *arr, size_t n)
{
    if (!arr || n == 0)
        return;
    
    for (size_t i = 0; i < n; i++)
        arr[i] = (int)i;
}

void generate_reverse_sorted_array(int *arr, size_t n)
{
    if (!arr || n == 0)
        return;
    
    for (size_t i = 0; i < n; i++)
        arr[i] = (int)(n - i - 1);
}

void generate_partially_sorted_array(int *arr, size_t n)
{
    if (!arr || n == 0)
        return;
    
    generate_sorted_array(arr, n);
    
    size_t swaps = n / 10;
    for (size_t i = 0; i < swaps; i++)
    {
        size_t idx1 = rand() % n;
        size_t idx2 = rand() % n;
        int tmp = arr[idx1];
        arr[idx1] = arr[idx2];
        arr[idx2] = tmp;
    }
}

void generate_duplicates_array(int *arr, size_t n, int num_unique)
{
    if (!arr || n == 0)
        return;
    
    for (size_t i = 0; i < n; i++)
        arr[i] = rand() % num_unique;
}

void copy_array(int *dest, const int *src, size_t n)
{
    if (!dest || !src || n == 0)
        return;
    
    memcpy(dest, src, n * sizeof(int));
}

int is_sorted(const int *arr, size_t n)
{
    if (!arr || n <= 1)
        return 1;
    
    for (size_t i = 0; i < n - 1; i++)
    {
        if (arr[i] > arr[i + 1])
            return 0;
    }
    return 1;
}

int arrays_equal(const int *arr1, const int *arr2, size_t n)
{
    if (!arr1 || !arr2)
        return 0;
    
    return memcmp(arr1, arr2, n * sizeof(int)) == 0;
}

void print_array(const int *arr, size_t n, const char *label)
{
    if (!arr || n == 0)
        return;
    
    if (label)
        printf("%s: ", label);
    
    printf("[");
    for (size_t i = 0; i < n && i < 20; i++)
    {
        printf("%d", arr[i]);
        if (i < n - 1 && i < 19)
            printf(", ");
    }
    if (n > 20)
        printf(", ...");
    printf("]\n");
}

double get_time_seconds(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec / 1e6;
}

double get_time_ms(void)
{
    return get_time_seconds() * 1000.0;
}

void format_time(double seconds, char *buffer, size_t buffer_size)
{
    if (!buffer || buffer_size == 0)
        return;
    
    if (seconds < 1e-6)
        snprintf(buffer, buffer_size, "%.2f ns", seconds * 1e9);
    else if (seconds < 1e-3)
        snprintf(buffer, buffer_size, "%.2f µs", seconds * 1e6);
    else if (seconds < 1.0)
        snprintf(buffer, buffer_size, "%.2f ms", seconds * 1e3);
    else if (seconds < 60.0)
        snprintf(buffer, buffer_size, "%.2f s", seconds);
    else
        snprintf(buffer, buffer_size, "%.2f min", seconds / 60.0);
}

void calculate_statistics(const int *arr, size_t n, int *min, int *max, double *avg)
{
    if (!arr || n == 0)
        return;
    
    int min_val = arr[0];
    int max_val = arr[0];
    long long sum = 0;
    
    for (size_t i = 0; i < n; i++)
    {
        if (arr[i] < min_val)
            min_val = arr[i];
        if (arr[i] > max_val)
            max_val = arr[i];
        sum += arr[i];
    }
    
    if (min)
        *min = min_val;
    if (max)
        *max = max_val;
    if (avg)
        *avg = (double)sum / n;
}

void seed_random(void)
{
    srand((unsigned int)time(NULL));
}

void seed_random_value(unsigned int seed)
{
    srand(seed);
}
