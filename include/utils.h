#ifndef UTILS_H
# define UTILS_H

# include <stddef.h>

void	generate_random_array(int *arr, size_t n, int min, int max);
void	generate_sorted_array(int *arr, size_t n);
void	generate_reverse_sorted_array(int *arr, size_t n);
void	generate_partially_sorted_array(int *arr, size_t n);
void	generate_duplicates_array(int *arr, size_t n, int num_unique);

void	copy_array(int *dest, const int *src, size_t n);
int		is_sorted(const int *arr, size_t n);
int		arrays_equal(const int *arr1, const int *arr2, size_t n);
void	print_array(const int *arr, size_t n, const char *label);

double	get_time_seconds(void);
double	get_time_ms(void);
void	format_time(double seconds, char *buffer, size_t buffer_size);

void	calculate_statistics(const int *arr, size_t n, int *min, int *max,
			double *avg);

void	seed_random(void);
void	seed_random_value(unsigned int seed);

#endif
