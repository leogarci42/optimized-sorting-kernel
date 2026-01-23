#include "sort.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OUTPUT_DIR "datasets/"

static int save_array_binary(const char *filename, int *arr, size_t n)
{
    FILE *fp = fopen(filename, "wb");
    if (!fp)
    {
        perror("fopen");
        return -1;
    }
    
    fwrite(&n, sizeof(size_t), 1, fp);
    
    fwrite(arr, sizeof(int), n, fp);
    
    fclose(fp);
    return 0;
}

static int save_array_text(const char *filename, int *arr, size_t n)
{
    FILE *fp = fopen(filename, "w");
    if (!fp)
    {
        perror("fopen");
        return -1;
    }
    
    fprintf(fp, "%zu\n", n);
    for (size_t i = 0; i < n; i++)
        fprintf(fp, "%d\n", arr[i]);
    
    fclose(fp);
    return 0;
}

static void generate_dataset_pattern(const char *pattern_name, size_t n,
                                     void (*generator)(int*, size_t))
{
    char filename_bin[256];
    char filename_txt[256];
    
    snprintf(filename_bin, sizeof(filename_bin), "%s%s_%zu.bin", 
             OUTPUT_DIR, pattern_name, n);
    snprintf(filename_txt, sizeof(filename_txt), "%s%s_%zu.txt", 
             OUTPUT_DIR, pattern_name, n);
    
    int *arr = malloc(n * sizeof(int));
    if (!arr)
    {
        printf("ERROR: Failed to allocate array for %s\n", pattern_name);
        return;
    }
    
    generator(arr, n);
    
    if (save_array_binary(filename_bin, arr, n) == 0)
        printf("Generated: %s\n", filename_bin);
    
    if (save_array_text(filename_txt, arr, n) == 0)
        printf("Generated: %s\n", filename_txt);
    
    free(arr);
}

static void generate_random_custom(int *arr, size_t n)
{
    generate_random_array(arr, n, 0, 100000);
}

static void generate_many_duplicates(int *arr, size_t n)
{
    generate_duplicates_array(arr, n, 100);
}

static void generate_few_duplicates(int *arr, size_t n)
{
    generate_duplicates_array(arr, n, n / 10);
}

static void generate_nearly_sorted(int *arr, size_t n)
{
    generate_sorted_array(arr, n);
    
    size_t swaps = n / 20;
    for (size_t i = 0; i < swaps; i++)
    {
        size_t idx1 = rand() % n;
        size_t idx2 = rand() % n;
        int tmp = arr[idx1];
        arr[idx1] = arr[idx2];
        arr[idx2] = tmp;
    }
}

static void generate_mountain(int *arr, size_t n)
{
    size_t mid = n / 2;
    for (size_t i = 0; i < mid; i++)
        arr[i] = (int)i;
    for (size_t i = mid; i < n; i++)
        arr[i] = (int)(n - i);
}

static void generate_valley(int *arr, size_t n)
{
    size_t mid = n / 2;
    for (size_t i = 0; i < mid; i++)
        arr[i] = (int)(mid - i);
    for (size_t i = mid; i < n; i++)
        arr[i] = (int)(i - mid);
}

static void generate_sawtooth(int *arr, size_t n)
{
    size_t period = 100;
    for (size_t i = 0; i < n; i++)
        arr[i] = (int)(i % period);
}

static void generate_pipe_organ(int *arr, size_t n)
{
    size_t mid = n / 2;
    for (size_t i = 0; i < mid; i++)
        arr[i] = (int)i;
    for (size_t i = mid; i < n; i++)
        arr[i] = (int)(n - i - 1);
}

int load_dataset_binary(const char *filename, int **arr, size_t *n)
{
    FILE *fp = fopen(filename, "rb");
    if (!fp)
    {
        perror("fopen");
        return -1;
    }
    
    if (fread(n, sizeof(size_t), 1, fp) != 1)
    {
        fclose(fp);
        return -1;
    }
    
    *arr = malloc(*n * sizeof(int));
    if (!*arr)
    {
        fclose(fp);
        return -1;
    }
    
    if (fread(*arr, sizeof(int), *n, fp) != *n)
    {
        free(*arr);
        fclose(fp);
        return -1;
    }
    
    fclose(fp);
    return 0;
}

int load_dataset_text(const char *filename, int **arr, size_t *n)
{
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        perror("fopen");
        return -1;
    }
    
    if (fscanf(fp, "%zu", n) != 1)
    {
        fclose(fp);
        return -1;
    }
    
    *arr = malloc(*n * sizeof(int));
    if (!*arr)
    {
        fclose(fp);
        return -1;
    }
    
    for (size_t i = 0; i < *n; i++)
    {
        if (fscanf(fp, "%d", &(*arr)[i]) != 1)
        {
            free(*arr);
            fclose(fp);
            return -1;
        }
    }
    
    fclose(fp);
    return 0;
}

int main(int argc, char **argv)
{
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║          OPTIMIZED SORTING KERNEL - DATASET GENERATOR         ║\n");
    printf("╚════════════════════════════════════════════════════════════════╝\n\n");
    
    seed_random_value(12345);
    
    system("mkdir -p " OUTPUT_DIR);
    
    size_t sizes[] = {100, 1000, 10000, 100000};
    int num_sizes = sizeof(sizes) / sizeof(sizes[0]);
    
    printf("Generating datasets...\n\n");
    
    for (int i = 0; i < num_sizes; i++)
    {
        size_t n = sizes[i];
        printf("Size: %zu elements\n", n);
        printf("────────────────────────────────────────────────────────────────\n");
        
        generate_dataset_pattern("random", n, generate_random_custom);
        generate_dataset_pattern("sorted", n, generate_sorted_array);
        generate_dataset_pattern("reverse", n, generate_reverse_sorted_array);
        generate_dataset_pattern("partial", n, generate_partially_sorted_array);
        generate_dataset_pattern("nearly_sorted", n, generate_nearly_sorted);
        generate_dataset_pattern("many_dup", n, generate_many_duplicates);
        generate_dataset_pattern("few_dup", n, generate_few_duplicates);
        generate_dataset_pattern("mountain", n, generate_mountain);
        generate_dataset_pattern("valley", n, generate_valley);
        generate_dataset_pattern("sawtooth", n, generate_sawtooth);
        generate_dataset_pattern("pipe_organ", n, generate_pipe_organ);
        
        printf("\n");
    }
    
    printf("╔════════════════════════════════════════════════════════════════╗\n");
    printf("║                  DATASET GENERATION COMPLETE                   ║\n");
    printf("║  All datasets saved to: %s%-30s║\n", OUTPUT_DIR, "");
    printf("╚════════════════════════════════════════════════════════════════╝\n");
    
    return 0;
}
