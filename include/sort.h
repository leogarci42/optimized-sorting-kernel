#ifndef SORT_H
# define SORT_H

# include <math.h>
# include <stddef.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>
# include <time.h>

# define INSERTION_THRESHOLD 32

void		bubble_sort(int *arr, size_t n);
void		bubble_sort_bis(int *arr, size_t n);

void		baseline_quicksort(int *arr, size_t n);
void		branchless_quicksort(int *arr, size_t n);

void		simd_sort(int *arr, size_t n);
void		parallel_sort(int *arr, size_t n);

extern void	avx2_sort_8_int32(int *array);
extern void	avx2_merge_8_int32(int *a, int *b);
extern void	avx2_compare_swap_16(int *array);

extern void	avx512_sort_16_int32(int *array);
extern void	avx512_merge_16_int32(int *a, int *b);
extern void	avx512_compare_swap_32(int *array);

int			load_dataset_binary(const char *filename, int **arr, size_t *n);
int			load_dataset_text(const char *filename, int **arr, size_t *n);

#endif
