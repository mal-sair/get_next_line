# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mal-sair <mal-sair@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/08/10 16:28:59 by mal-sair          #+#    #+#              #
#    Updated: 2025/08/18 20:01:26 by mal-sair         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

# ============================================
#              Mahermaker Makefile
# ============================================

# Compiler and flags
CC = cc
CFLAGS = -Wall -Wextra -Werror -D BUFFER_SIZE=42

# Colors
GREEN = \033[0;32m
YELLOW = \033[0;33m
RED = \033[0;31m
BLUE = \033[0;34m
PURPLE = \033[0;35m
CYAN = \033[0;36m
NC = \033[0m

# Source files
SRCS = get_next_line.c \
	   get_next_line_utils.c

# BONUS_SRCS = get_next_line_bonus.c \
# 			 get_next_line_utils_bonus.c

# Object files
OBJS = $(SRCS:.c=.o)
# BONUS_OBJS = $(BONUS_SRCS:.c=.o)

# Header files
HEADERS = get_next_line.h

# Output name (just for object files)
NAME = get_next_line

# Default rule - just compile object files
all: $(OBJS)
	@echo "$(GREEN)✅ Mahermaker: Object files compiled successfully!$(NC)"

# # Bonus rule
# bonus: $(BONUS_OBJS)
# 	@echo "$(GREEN)✅ Mahermaker: Bonus object files compiled successfully!$(NC)"

# Create test executable (optional)
test: $(OBJS)
	@echo "$(BLUE)🔗 Mahermaker: Creating test executable...$(NC)"
	$(CC) $(CFLAGS) $(OBJS) main.c -o $(NAME)_test
	@echo "$(GREEN)✅ Mahermaker: Test executable created!$(NC)"

# Rule to compile .c files into .o files
%.o: %.c $(HEADERS)
	@echo "$(YELLOW)🔨 Compiling $<...$(NC)"
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up object files
clean:
	@echo "$(YELLOW)🧹 Mahermaker: Cleaning object files...$(NC)"
	rm -f $(OBJS) $(BONUS_OBJS)
	@echo "$(GREEN)✅ Mahermaker: Object files cleaned!$(NC)"

# Clean up everything
fclean: clean
	@echo "$(RED)🗑️  Mahermaker: Full clean...$(NC)"
	rm -f $(NAME)_test
	@echo "$(GREEN)✅ Mahermaker: Full clean completed!$(NC)"

# Rebuild everything
re: fclean all
	@echo "$(GREEN)🔄 Mahermaker: Rebuild completed!$(NC)"

.PHONY: all bonus test clean fclean re