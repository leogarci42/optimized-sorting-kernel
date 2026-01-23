# AVX2 Optimized Sorting Network Kernel
# Intel x86-64 Assembly using AVX2 instructions
# For sorting 8 integers in parallel

.intel_syntax noprefix
.text
.globl avx2_sort_8_int32
.type avx2_sort_8_int32, @function

# void avx2_sort_8_int32(int *array)
# Sorts 8 consecutive integers using AVX2 bitonic sort network
# Input: rdi = pointer to array of 8 int32
avx2_sort_8_int32:
    # Load 8 integers into YMM register
    vmovdqu ymm0, YMMWORD PTR [rdi]
    
    # Stage 1: Compare distance 1
    vperm2f128 ymm1, ymm0, ymm0, 0x01      # Swap 128-bit lanes
    vblendps ymm2, ymm0, ymm1, 0xAA        # Interleave
    vpminsd ymm3, ymm0, ymm2               # Min
    vpmaxsd ymm4, ymm0, ymm2               # Max
    vblendps ymm0, ymm3, ymm4, 0xAA        # Merge
    
    # Stage 2: Compare distance 2
    vpshufd ymm1, ymm0, 0x4E               # Shuffle by 2
    vpminsd ymm3, ymm0, ymm1               # Min
    vpmaxsd ymm4, ymm0, ymm1               # Max
    vblendps ymm0, ymm3, ymm4, 0xCC        # Merge
    
    # Stage 3: Compare distance 1
    vpshufd ymm1, ymm0, 0xB1               # Shuffle adjacent
    vpminsd ymm3, ymm0, ymm1               # Min
    vpmaxsd ymm4, ymm0, ymm1               # Max
    vblendps ymm0, ymm3, ymm4, 0xAA        # Merge
    
    # Stage 4: Compare distance 4
    vperm2f128 ymm1, ymm0, ymm0, 0x01      # Swap lanes
    vpminsd ymm3, ymm0, ymm1               # Min
    vpmaxsd ymm4, ymm0, ymm1               # Max
    vperm2f128 ymm0, ymm3, ymm4, 0x20      # Merge
    
    # Stage 5: Compare distance 2
    vpshufd ymm1, ymm0, 0x4E               # Shuffle by 2
    vpminsd ymm3, ymm0, ymm1               # Min
    vpmaxsd ymm4, ymm0, ymm1               # Max
    vblendps ymm0, ymm3, ymm4, 0xCC        # Merge
    
    # Stage 6: Compare distance 1
    vpshufd ymm1, ymm0, 0xB1               # Shuffle adjacent
    vpminsd ymm3, ymm0, ymm1               # Min
    vpmaxsd ymm4, ymm0, ymm1               # Max
    vblendps ymm0, ymm3, ymm4, 0xAA        # Merge
    
    # Store result back to memory
    vmovdqu YMMWORD PTR [rdi], ymm0
    
    vzeroupper                              # Clear upper bits
    ret

.size avx2_sort_8_int32, .-avx2_sort_8_int32


.globl avx2_merge_8_int32
.type avx2_merge_8_int32, @function

# void avx2_merge_8_int32(int *a, int *b)
# Merges two sorted arrays of 8 integers each
# Input: rdi = pointer to first array
#        rsi = pointer to second array
avx2_merge_8_int32:
    vmovdqu ymm0, YMMWORD PTR [rdi]        # Load first array
    vmovdqu ymm1, YMMWORD PTR [rsi]        # Load second array
    
    # Bitonic merge
    vpminsd ymm2, ymm0, ymm1               # Min values
    vpmaxsd ymm3, ymm0, ymm1               # Max values
    
    # Store min to first array, max to second
    vmovdqu YMMWORD PTR [rdi], ymm2
    vmovdqu YMMWORD PTR [rsi], ymm3
    
    vzeroupper
    ret

.size avx2_merge_8_int32, .-avx2_merge_8_int32


.globl avx2_compare_swap_16
.type avx2_compare_swap_16, @function

# void avx2_compare_swap_16(int *array)
# Compare-swap for 16 consecutive integers
avx2_compare_swap_16:
    vmovdqu ymm0, YMMWORD PTR [rdi]        # Load first 8
    vmovdqu ymm1, YMMWORD PTR [rdi + 32]   # Load second 8
    
    vpminsd ymm2, ymm0, ymm1               # Min
    vpmaxsd ymm3, ymm0, ymm1               # Max
    
    vmovdqu YMMWORD PTR [rdi], ymm2        # Store min
    vmovdqu YMMWORD PTR [rdi + 32], ymm3   # Store max
    
    vzeroupper
    ret

.size avx2_compare_swap_16, .-avx2_compare_swap_16

.section .note.GNU-stack,"",@progbits
