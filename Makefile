CC      = cc
NAME    = optimized-sorting-kernel
CFLAGS      = -Wall -Wextra -Werror -I./include -O2 -march=native -ffast-math -funroll-loops
DEBUG_FLAGS = -Wall -Wextra -g -O0 -I./include
LDFLAGS     = -lm -lpthread
OBJ_DIR = obj

LIB_SRC = ./src/bubble_sort.c \
		./src/bubble_sort_bis.c \
		./src/quicksort.c \
    	./src/branchless_quicksort.c \
    	./src/simd_sort.c \
    	./src/parallel_sort.c \
    	./src/utils.c

MAIN_SRC = ./src/main.c
ASM_SRC = ./src/kernels/avx2_kernel.s
BENCH_SRC = benchmarks/benchmark.c
BENCH_NAME = benchmark
TEST_CORRECT_SRC = tests/correctness_tests.c
TEST_PERF_SRC = tests/perf_tests.c
DATASET_SRC = benchmarks/datasets.c
TEST_CORRECT_NAME = correctness_tests
TEST_PERF_NAME = perf_tests
DATASET_NAME = dataset_generator

LIB_OBJ    = $(addprefix $(OBJ_DIR)/, $(LIB_SRC:.c=.o) $(ASM_SRC:.s=.o))
MAIN_OBJ   = $(addprefix $(OBJ_DIR)/, $(MAIN_SRC:.c=.o))
OBJ        = $(LIB_OBJ) $(MAIN_OBJ)
BENCH_OBJ  = $(addprefix $(OBJ_DIR)/, $(BENCH_SRC:.c=.o))
TEST_CORRECT_OBJ = $(addprefix $(OBJ_DIR)/, $(TEST_CORRECT_SRC:.c=.o))
TEST_PERF_OBJ = $(addprefix $(OBJ_DIR)/, $(TEST_PERF_SRC:.c=.o))
DATASET_OBJ = $(addprefix $(OBJ_DIR)/, $(DATASET_SRC:.c=.o))
DIRS = $(sort $(dir $(OBJ)) $(dir $(BENCH_OBJ)) $(dir $(TEST_CORRECT_OBJ)) $(dir $(TEST_PERF_OBJ)) $(dir $(DATASET_OBJ)))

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

benchmark: $(LIB_OBJ) $(BENCH_OBJ)
	@echo "$(BLUE)Building benchmark...$(RESET)"
	@$(CC) $(CFLAGS) $(LIB_OBJ) $(BENCH_OBJ) $(LDFLAGS) -o $(BENCH_NAME)
	@echo "$(GREEN)Benchmark compiled: ./$(BENCH_NAME)$(RESET)"

test: test_correctness test_performance
	@echo "$(GREEN)All tests built successfully!$(RESET)"

test_correctness: $(LIB_OBJ) $(TEST_CORRECT_OBJ)
	@echo "$(BLUE)Building correctness tests...$(RESET)"
	@$(CC) $(CFLAGS) $(LIB_OBJ) $(TEST_CORRECT_OBJ) $(LDFLAGS) -o $(TEST_CORRECT_NAME)
	@echo "$(GREEN)Correctness tests compiled: ./$(TEST_CORRECT_NAME)$(RESET)"
	@echo "$(BLUE)Running correctness tests...$(RESET)"
	@./$(TEST_CORRECT_NAME)

test_performance: $(LIB_OBJ) $(TEST_PERF_OBJ)
	@echo "$(BLUE)Building performance tests...$(RESET)"
	@$(CC) $(CFLAGS) $(LIB_OBJ) $(TEST_PERF_OBJ) $(LDFLAGS) -o $(TEST_PERF_NAME)
	@echo "$(GREEN)Performance tests compiled: ./$(TEST_PERF_NAME)$(RESET)"
	@echo "$(BLUE)Running performance tests...$(RESET)"
	@./$(TEST_PERF_NAME)

datasets: $(LIB_OBJ) $(DATASET_OBJ)
	@echo "$(BLUE)Building dataset generator...$(RESET)"
	@$(CC) $(CFLAGS) $(LIB_OBJ) $(DATASET_OBJ) $(LDFLAGS) -o $(DATASET_NAME)
	@echo "$(GREEN)Dataset generator compiled: ./$(DATASET_NAME)$(RESET)"

report:
	@echo "$(BLUE)Generating performance report...$(RESET)"
	@cd benchmarks && python3 report_generator.py
	@echo "$(GREEN)Report generated!$(RESET)"

debug: CFLAGS=$(DEBUG_FLAGS)
debug: LDFLAGS+=-g
debug: fclean all
	@echo "$(BLUE)Debug build complete ($(NAME))$(RESET)"

clean:
	@echo "$(RED)Cleaning object files...$(RESET)"
	@rm -rf $(OBJ_DIR)

fclean: clean
	@echo "$(RED)Cleaning binaries...$(RESET)"
	@rm -f $(NAME) $(BENCH_NAME) $(TEST_CORRECT_NAME) $(TEST_PERF_NAME) $(DATASET_NAME)

re: fclean all

.PHONY: all clean fclean re debug benchmark test test_correctness test_performance datasets report

RESET  = \033[0m
RED    = \033[31m
GREEN  = \033[32m
YELLOW = \033[33m
BLUE   = \033[34m
BOLD   = \033[1m
