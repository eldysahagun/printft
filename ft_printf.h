/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 11:31:00 by eldsahag          #+#    #+#             */
/*   Updated: 2026/12/02 12:10:44 by eldsahag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>
# include <stdio.h>
# include <limits.h>

int	ft_printchar(int c);
int	ft_printstr(char *str);
int	ft_print_base(unsigned long long n, char *base, unsigned int base_len);
int	ft_print_number(int n);
int	ft_print_address(void *ptr);
int	ft_printf(const char *format, ...);

#endif
