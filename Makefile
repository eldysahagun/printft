# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/01 14:04:56 by eldsahag          #+#    #+#              #
#    Updated: 2026/12/04 15:45:00 by eldsahag         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME        = libftprintf.a
CC          = cc
CFLAGS      = -Wall -Wextra -Werror

SRCS        = ft_printf.c \
              ft_printchar.c \
              ft_printstr.c \
              ft_print_base.c \
              ft_print_number.c \
              ft_print_address.c

BONUS_SRCS  = ft_printf_bonus.c \
              ft_printaddress_bonus.c \
              ft_printchar_bonus.c \
              ft_print_hex_bonus.c \
              ft_print_number_bonus.c \
              ft_print_pad_bonus.c \
              ft_printstr_bonus.c \
              ft_print_unsigned_bonus.c \
              ft_strchr_bonus.c

OBJS        = $(SRCS:.c=.o)
BONUS_OBJS  = $(BONUS_SRCS:.c=.o)

all:        $(NAME)

$(NAME):    $(OBJS)
	@rm -f .bonus
	ar rcs $(NAME) $(OBJS)

bonus:      .bonus

.bonus:     $(BONUS_OBJS)
	@rm -f $(OBJS) $(NAME)
	ar rcs $(NAME) $(BONUS_OBJS)
	@touch .bonus

%.o:        %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(BONUS_OBJS) .bonus

fclean:     clean
	rm -f $(NAME)

re:         fclean all

.PHONY:     all clean fclean re bonus
