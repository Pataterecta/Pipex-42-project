NAME        = pipex
CC          = cc
CFLAGS      = -Wall -Wextra -Werror
RM          = rm -rf

INC_DIR     = includes
INC         = $(INC_DIR)/pipex.h

MAND_SRCS   = mandatory/pipex.c \
			  mandatory/pipex_sub.c \
			  mandatory/ft_childs.c \
              mandatory/ft_error.c \
              mandatory/ft_free.c \
			  mandatory/get_cmd.c \
			  mandatory/pipex_copy.c

FUNC_SRCS   = functions/ft_strncmp.c \
              functions/ft_strdup.c \
              functions/ft_split.c \
              functions/ft_strjoin.c \
			  functions/ft_strlen.c \
			  functions/ft_strlcpy.c \
			  functions/ft_bzero.c \
			  functions/ft_strchr.c

SRCS        = $(MAND_SRCS) $(FUNC_SRCS)
OBJS        = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@

%.o: %.c $(INC) Makefile
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
