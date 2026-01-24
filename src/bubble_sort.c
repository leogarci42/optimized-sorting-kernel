#include "sort.h"

void	bubble_sort(int *arr, size_t n)
{
	int		tmp;
	size_t	j;

	tmp = 0;
	j = 0;
	for (size_t i = 0; i < n; i++)
	{
		for (j = 0; j < n - i - 1; j++)
		{
			if (arr[j] > arr[j + 1])
			{
				tmp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = tmp;
			}
		}
	}
}
