#ifndef SORT_H
# define SORT_H

#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#define INSERTION_THRESHOLD 32

/*			baseline sort			*/
void	bubble_sort(int *arr, size_t n);
void	bubble_sort_bis(int *arr, size_t n);

void	quick_sort(int *arr, size_t n);

#endif