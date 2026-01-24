#include "sort.h"

static inline void	swap(int *a, int *b)
{
	int	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

static void	insertion_sort(int *arr, size_t n)
{
	int		key;
	size_t	j;

	key = 0;
	j = 0;
	for (size_t i = 1; i < n; i++)
	{
		key = arr[i];
		j = i;
		while (j > 0 && arr[j - 1] > key)
		{
			arr[j] = arr[j - 1];
			j--;
		}
		arr[j] = key;
	}
}

static inline int	median3(int *arr, int a, int b, int c)
{
	int	x;
	int	y;
	int	z;

	x = arr[a];
	y = arr[b];
	z = arr[c];
	if ((x < y && y < z) || (z < y && y < x))
		return (b);
	if ((y < x && x < z) || (z < x && x < y))
		return (a);
	return (c);
}

static int	partition(int *arr, int low, int high)
{
	int	mid;
	int	m;
	int	i;
	int	pivot;

	mid = (low + high) / 2;
	m = median3(arr, low, mid, high);
	i = low - 1;
	swap(&arr[m], &arr[high]);
	pivot = arr[high];
	for (int j = low; j < high; j++)
	{
		if (arr[j] < pivot)
		{
			i++;
			swap(&arr[i], &arr[j]);
		}
	}
	swap(&arr[i + 1], &arr[high]);
	return (i + 1);
}

static void	quick_sort_recursive(int *arr, int low, int high)
{
	int	p;

	p = 0;
	while (low < high)
	{
		if (high - low < INSERTION_THRESHOLD)
		{
			insertion_sort(arr + low, (high - low + 1));
			return ;
		}
		p = partition(arr, low, high);
		if (p - low < high - p)
		{
			quick_sort_recursive(arr, low, p - 1);
			low = p + 1;
		}
		else
		{
			quick_sort_recursive(arr, p + 1, high);
			high = p - 1;
		}
	}
}

void	baseline_quicksort(int *arr, size_t n)
{
	if (n > 1)
		quick_sort_recursive(arr, 0, (int)n - 1);
}
