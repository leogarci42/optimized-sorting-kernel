#include "sort.h"
#include <pthread.h>
#include <string.h>

#define MAX_THREADS 8
#define MIN_SIZE_PER_THREAD 1000

typedef struct s_thread_data
{
    int *arr;
    size_t left;
    size_t right;
    int depth;
} t_thread_data;

static void insertion_sort_parallel(int *arr, size_t left, size_t right)
{
    for (size_t i = left + 1; i <= right; i++)
    {
        int key = arr[i];
        size_t j = i;
        while (j > left && arr[j - 1] > key)
        {
            arr[j] = arr[j - 1];
            j--;
        }
        arr[j] = key;
    }
}

static size_t partition_parallel(int *arr, size_t left, size_t right)
{
    size_t mid = left + (right - left) / 2;
    
    if (arr[mid] < arr[left])
    {
        int tmp = arr[left];
        arr[left] = arr[mid];
        arr[mid] = tmp;
    }
    if (arr[right] < arr[left])
    {
        int tmp = arr[left];
        arr[left] = arr[right];
        arr[right] = tmp;
    }
    if (arr[mid] < arr[right])
    {
        int tmp = arr[right];
        arr[right] = arr[mid];
        arr[mid] = tmp;
    }
    
    int pivot = arr[right];
    size_t i = left;
    
    for (size_t j = left; j < right; j++)
    {
        if (arr[j] <= pivot)
        {
            int tmp = arr[i];
            arr[i] = arr[j];
            arr[j] = tmp;
            i++;
        }
    }
    
    int tmp = arr[i];
    arr[i] = arr[right];
    arr[right] = tmp;
    
    return i;
}

static void quicksort_sequential(int *arr, size_t left, size_t right)
{
    while (left < right)
    {
        if (right - left < 32)
        {
            insertion_sort_parallel(arr, left, right);
            return;
        }
        
        size_t pivot = partition_parallel(arr, left, right);
        
        if (pivot > 0 && pivot - left < right - pivot)
        {
            quicksort_sequential(arr, left, pivot - 1);
            left = pivot + 1;
        }
        else
        {
            quicksort_sequential(arr, pivot + 1, right);
            if (pivot > 0)
                right = pivot - 1;
            else
                break;
        }
    }
}

static void *quicksort_thread(void *arg)
{
    t_thread_data *data = (t_thread_data *)arg;
    
    if (data->left >= data->right)
        return NULL;
    
    size_t size = data->right - data->left + 1;
    
    if (size < MIN_SIZE_PER_THREAD || data->depth <= 0)
    {
        quicksort_sequential(data->arr, data->left, data->right);
        return NULL;
    }
    
    size_t pivot = partition_parallel(data->arr, data->left, data->right);
    
    t_thread_data left_data = {
        .arr = data->arr,
        .left = data->left,
        .right = (pivot > 0) ? pivot - 1 : 0,
        .depth = data->depth - 1
    };
    
    t_thread_data right_data = {
        .arr = data->arr,
        .left = pivot + 1,
        .right = data->right,
        .depth = data->depth - 1
    };
    
    pthread_t left_thread;
    int thread_created = 0;
    
    if (pivot > data->left && pivot - data->left > MIN_SIZE_PER_THREAD)
    {
        if (pthread_create(&left_thread, NULL, quicksort_thread, &left_data) == 0)
            thread_created = 1;
        else
            quicksort_thread(&left_data);
    }
    else if (pivot > data->left)
    {
        quicksort_sequential(data->arr, data->left, pivot - 1);
    }
    
    if (pivot + 1 <= data->right)
        quicksort_thread(&right_data);
    
    if (thread_created)
        pthread_join(left_thread, NULL);
    
    return NULL;
}

void parallel_sort(int *arr, size_t n)
{
    if (n <= 1)
        return;
    
    if (n < MIN_SIZE_PER_THREAD * 2)
    {
        quicksort_sequential(arr, 0, n - 1);
        return;
    }
    
    int depth = 0;
    size_t temp = MAX_THREADS;
    while (temp > 1)
    {
        depth++;
        temp /= 2;
    }
    
    t_thread_data data = {
        .arr = arr,
        .left = 0,
        .right = n - 1,
        .depth = depth
    };
    
    quicksort_thread(&data);
}
