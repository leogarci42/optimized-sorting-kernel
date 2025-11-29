CC      = cc
NAME    = optimized-sorting-kernel
CFLAGS      = -Wall -Wextra -Werror -I./include -O2 -march=native -ffast-math -funroll-loops
DEBUG_FLAGS = -Wall -Wextra -g -O0 -I./include
LDFLAGS     = -lm
OBJ_DIR = obj

# Sources
SRC =  ./src/bubble_sort.c \
		./src/quick_sort.c \
    	./src/branchless_sort.c \
    	./src/simd_sort.c \
    	./src/parallel_sort.c \
    	./src/utils.c
ASM_SRC = ./src/kernels/avx2_kernel.s \
        	./src/kernels/avx512_kernel.s
BENCH_SRC = benchmarks/benchmark.c
BENCH_NAME = benchmark
OBJ        = $(addprefix $(OBJ_DIR)/, $(SRC:.c=.o) $(ASM_SRC:.s=.o))
BENCH_OBJ  = $(addprefix $(OBJ_DIR)/, $(BENCH_SRC:.c=.o))
DIRS = $(sort $(dir $(OBJ)) $(dir $(BENCH_OBJ)))

all: $(NAME)

$(DIRS):
	@mkdir -p $@

$(NAME): $(OBJ)
	@echo "$(BLUE)Linking $(NAME)...$(RESET)"
	@$(CC) $(CFLAGS) $(OBJ) $(LDFLAGS) -o $(NAME)
	@echo "$(GREEN)Compilation successful!$(RESET)"

$(OBJ_DIR)/%.o: %.c | $(DIRS)
	@echo "$(YELLOW)Compiling $<...$(RESET)"
	@$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: %.s | $(DIRS)
	@echo "$(YELLOW)Assembling $<...$(RESET)"
	@$(CC) -c $< -o $@

benchmark: $(OBJ) $(BENCH_OBJ)
	@echo "$(BLUE)Building benchmark...$(RESET)"
	@$(CC) $(CFLAGS) $(OBJ) $(BENCH_OBJ) -o $(BENCH_NAME)
	@echo "$(GREEN)Benchmark compiled: ./benchmark$(RESET)"

debug: CFLAGS=$(DEBUG_FLAGS)
debug: fclean all
	@echo "$(BLUE)Debug build complete ($(NAME))$(RESET)"

clean:
	@echo "$(RED)Cleaning object files...$(RESET)"
	@rm -rf $(OBJ_DIR)

fclean: clean
	@echo "$(RED)Cleaning binaries...$(RESET)"
	@rm -f $(NAME) $(BENCH_NAME)

re: fclean all

.PHONY: all clean fclean re debug benchmark

RESET  = \033[0m
RED    = \033[31m
GREEN  = \033[32m
YELLOW = \033[33m
BLUE   = \033[34m
BOLD   = \033[1m
