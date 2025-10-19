LIBFT_SRCS = libft/stoi.c libft/char_is_in_str.c libft/stoi_base.c libft/put_str_endl.c  \
	libft/str_len.c libft/min.c libft/is_digit.c libft/put_str.c libft/split.c libft/max.c \
	libft/join.c libft/str_n_cmp.c libft/substr.c libft/str_dup.c libft/free_2d_char.c

GNL_SRCS = get_next_line_lib/get_next_line.c get_next_line_lib/get_next_line_utils.c

PIPEX_SRCS = mandatory/pipex.c mandatory/pipex_utils.c mandatory/pipex_utils2.c mandatory/pipex_utils3.c

SRCS = $(LIBFT_SRCS) $(PIPEX_SRCS)

NAME = pipex

CFLAGS = -Wall -Wextra -Werror

all: $(NAME)

$(NAME): $(SRCS) mandatory/pipex.h
	cc $(CFLAGS) $(SRCS) -o pipex

PIPEX_BSRCS = bonus/pipex_bonus.c mandatory/pipex_utils.c bonus/pipex_utils_bonus.c mandatory/pipex_utils2.c mandatory/pipex_utils3.c bonus/pipex_utils_bonus2.c

bonus: $(GNL_SRCS) $(LIBFT_SRCS) $(PIPEX_BSRCS) bonus/pipex_bonus.h mandatory/pipex.h
	cc $(CFLAGS) $(PIPEX_BSRCS) $(GNL_SRCS) $(LIBFT_SRCS) -o pipex_bonus

clean:
	rm -rf $(NAME)
	rm -rf pipex_bonus

fclean:
	rm -rf $(NAME)
	rm -rf pipex_bonus

re: fclean all

.PHONY: all $(NAME) bonus clean fclean re