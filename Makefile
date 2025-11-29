CC      = cc
NAME    = optimized-sorting-kernel
CFLAGS  = -Wall -Wextra -Werror -I./include -O2 -march=native -ffast-math -funroll-loops
DEBUG_FLAGS = -Wall -Wextra -g -O0 -I./include
LDFLAGS = -lm
OBJ_DIR = obj
SRC =  ./src/baseline_sort.c \
       ./src/branchless_sort.c \
       ./src/simd_sort.c \
       ./src/parallel_sort.c \
       ./src/utils.c

ASM_SRC = ./src/kernels/avx2_kernel.s \
          ./src/kernels/avx512_kernel.s

OBJ = $(addprefix $(OBJ_DIR)/, $(SRC:.c=.o) $(ASM_SRC:.s=.o))

DIRS = $(sort $(dir $(OBJ)))

all: $(NAME)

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

debug: CFLAGS=$(DEBUG_FLAGS)
debug: fclean all
	@echo "$(BLUE)Debug build complete ($(NAME))$(RESET)"

$(DIRS):
	@mkdir -p $@

clean:
	@echo "$(RED)Cleaning object files...$(RESET)"
	@rm -rf $(OBJ_DIR)

fclean: clean
	@echo "$(RED)Cleaning executable...$(RESET)"
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re debug $(DIRS)

RESET  = \033[0m
RED    = \033[31m
GREEN  = \033[32m
YELLOW = \033[33m
BLUE   = \033[34m
BOLD   = \033[1m