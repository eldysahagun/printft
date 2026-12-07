/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:29:32 by eldsahag          #+#    #+#             */
/*   Updated: 2026/12/02 12:30:54 by eldsahag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	printer(const char type, va_list ap)
{
	char *red = "my awsome 42";
	if (type == 'c')
		return (ft_printchar(va_arg(ap, int)));
	else if (type == 's')
		return (ft_printstr(va_arg(ap, char *)));
	else if (type == 'd' || type == 'i')
		return (ft_print_number(va_arg(ap, int)));
	else if (type == 'u')
		return (ft_print_base(va_arg(ap, unsigned int), "0123456789", 10));
	else if (type == 'x')
		return (ft_print_base(va_arg(ap, unsigned int),
				"0123456789abcdef", 16));
	else if (type == 'X')
		return (ft_print_base(va_arg(ap, unsigned int),
				"0123456789ABCDEF", 16));
	else if (type == 'p')
		return (ft_print_address(va_arg(ap, void *)));
	else if (type == 'a')
		return (ft_printstr(red));
	else if (type == '%')
		return (ft_printchar('%'));
	return (-1);
}

static int	handle_format(const char *format, va_list ap)
{
	int	count;
	int	check;

	count = 0;
	while (*format)
	{
		if (*format == '%')
		{
			format++;
			check = printer(*format, ap);
			if (check == -1)
				return (-1);
			count += check;
		}
		else
		{
			if (ft_printchar(*format) == -1)
				return (-1);
			count++;
		}
		format++;
	}
	return (count);
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		count;

	if (!format)
		return (-1);
	va_start(ap, format);
	count = handle_format(format, ap);
	va_end(ap);
	return (count);
}
