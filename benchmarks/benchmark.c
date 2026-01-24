#include "sort.h"

static int	check_if_sorted(int *arr, size_t n)
{
	for (size_t i = 0; i < n - 1; i++)
	{
		if (arr[i] > arr[i + 1])
			return (1);
	}
	return (0);
}

static double	measure_sort(void (*sort_func)(int *, size_t), int *arr,
		size_t n)
{
	double	elapsed;

	struct timespec start, end;
	elapsed = 1;
	clock_gettime(CLOCK_MONOTONIC, &start);
	sort_func(arr, n);
	clock_gettime(CLOCK_MONOTONIC, &end);
	if (check_if_sorted(arr, n))
		return (elapsed);
	elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
	return (elapsed);
}

void	set_arrays(int *arr1, int *arr2, int *arr3, size_t n)
{
	int	val;

	val = 0;
	for (size_t i = 0; i < n; i++)
	{
		val = rand() % 100000;
		arr1[i] = val;
		arr2[i] = val;
		arr3[i] = val;
	}
}

int	main(void)
{
	size_t	n;
	int		*arr1;
	int		*arr2;
	int		*arr3;
	double	t_quick;
	double	t_bubble;
	double	t_branchless_quick;

	n = 10000;
	arr1 = malloc(sizeof(int) * n);
	arr2 = malloc(sizeof(int) * n);
	arr3 = malloc(sizeof(int) * n);
	t_quick = 0;
	t_bubble = 0;
	t_branchless_quick = 0;
	if (!arr1 || !arr2 || !arr3)
		return (perror("malloc"), 1);
	set_arrays(arr1, arr2, arr3, n);
	t_bubble = measure_sort(bubble_sort, arr1, n);
	t_quick = measure_sort(baseline_quicksort, arr2, n);
	t_branchless_quick = measure_sort(branchless_quicksort, arr3, n);
	printf("1.\t\tBubble sort: %.6f s\n\n", t_bubble);
	printf("2.\t\t  Quicksort: %.6f s\n\n", t_quick);
	printf("3.    Brancheless Quicksort: %.6f s\n\n", t_branchless_quick);
	free(arr1);
	free(arr2);
	free(arr3);
	return (0);
}
