#include "sort.h"

void	bubble_sort_bis(int *arr, size_t n)
{
	int	tmp = 0;
	size_t i = 0;

	while (i < n)
	{
		size_t j = 0;
		while (j < n - i - 1)
		{
			if (arr[j] > arr[j + 1])
			{
				tmp = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = tmp;
			}
			j++;
		}
		i++;
	}
}