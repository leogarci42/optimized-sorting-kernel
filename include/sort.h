#ifndef SORT_H
# define SORT_H

#include <time.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

#define INSERTION_THRESHOLD 10000

/*			baseline sort			*/
void	bubble_sort(int *arr, size_t n);
void	bubble_sort_bis(int *arr, size_t n);

void	baseline_quicksort(int *arr, size_t n);
void    branchless_quicksort(int *arr, size_t n);

#endif