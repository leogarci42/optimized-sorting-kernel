#include "sort.h"

static double measure_sort(void (*sort_func)(int*, size_t), int *arr, size_t n)
{
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    sort_func(arr, n);
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) +
                     (end.tv_nsec - start.tv_nsec) / 1e9;
    return elapsed;
}

void	set_arrays(int *arr1, int *arr2, int *arr3, size_t n) // variadic params
{
	int	val = 0;
	for (size_t i = 0; i < n; i++)
	{
		val = rand() % 100000;
		arr1[i] = val;
		arr2[i] = val;
		arr3[i] = val;
	}
}

int main(void)
{
	size_t	n = 10000; 
	int		*arr1 = malloc(sizeof(int) * n);
	int		*arr2 = malloc(sizeof(int) * n);
	int		*arr3 = malloc(sizeof(int) *n);
	double	t_quick = 0;
	double	t_bubble = 0;
	double	t_x = 0;

	if (!arr1 || !arr2 || !arr3)
		return (perror("malloc"), 1);
	set_arrays(arr1, arr2, arr3, n);
	t_bubble = measure_sort(bubble_sort, arr1, n);
	t_quick  = measure_sort(baseline_quicksort, arr2, n);
	t_x = measure_sort(branchless_quicksort, arr3, n);
	printf("1.\t\tBubble sort: %.6f s\n\n", t_bubble);
	printf("2.\t\t  Quicksort: %.6f s\n\n", t_quick);
	printf("3.    Brancheless Quicksort: %.6f s\n\n", t_x);
	free(arr1);
	free(arr2);
	free(arr3);
	return 0;
}
