NAME	= philo_bonus

CC		= cc
CFLAGS	= -Wall -Wextra -Werror -pthread
IFLAGS	= -I includes

SRC_DIR	= src
OBJ_DIR	= obj

SRCS	= $(SRC_DIR)/philo_bonus.c \
		  $(SRC_DIR)/init_bonus.c \
		  $(SRC_DIR)/actions_bonus.c \
		  $(SRC_DIR)/utils_bonus.c

OBJS	= $(SRCS:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) -o $(NAME) $(OBJS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	$(CC) $(CFLAGS) $(IFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re