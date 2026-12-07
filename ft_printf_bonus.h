/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.h                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 11:31:00 by eldsahag          #+#    #+#             */
/*   Updated: 2026/12/04 14:03:07 by eldsahag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_BONUS_H
# define FT_PRINTF_BONUS_H

# include <stdarg.h>
# include <unistd.h>
# include <stdio.h>
# include <limits.h>

int		ft_printaddress_bonus(void *ptr, int *f);
int		ft_printchar_bonus(int c, int *f);
int		ft_print_hex_bonus(unsigned int n, char spec, int *f);
int		ft_print_number_bonus(int n, int *f);
int		ft_print_pad(int len, char pad_char);
int		ft_printstr_bonus(char *s, int *f);
int		ft_print_unsigned_bonus(unsigned int n, int *f);
char	*ft_strchr(const char *s, int c);
int		ft_printf(const char *format, ...);
int		ft_write_bonus(int fd, const void *buf, size_t count);

#endif
