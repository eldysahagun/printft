/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 16:29:32 by eldsahag          #+#    #+#             */
/*   Updated: 2026/12/06 18:20:00 by eldsahag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	ft_get_nbr(const char *format, int *i)
{
	int	n;

	n = 0;
	while (format[*i] >= '0' && format[*i] <= '9')
	{
		n = (n * 10) + (format[*i] - '0');
		(*i)++;
	}
	return (n);
}

static void	ft_parse_flags(const char *format, int *i, int *f)
{
	char	*flags;
	int		k;

	flags = "-0# +";
	k = 0;
	while (k < 8)
	{
		f[k] = 0;
		k++;
	}
	while (format[*i] && ft_strchr(flags, format[*i]))
	{
		f[ft_strchr(flags, format[*i]) - flags] = 1;
		(*i)++;
	}
}

static int	printer(const char spec, va_list ap, int *f)
{
	if (f[0])
		f[1] = 0;
	if (f[4])
		f[3] = 0;
	if (f[5] && (spec == 'd' || spec == 'i'
			|| spec == 'u' || spec == 'x' || spec == 'X'))
		f[1] = 0;
	if (spec == 'c')
		return (ft_printchar_bonus(va_arg(ap, int), f));
	else if (spec == 's')
		return (ft_printstr_bonus(va_arg(ap, char *), f));
	else if (spec == 'd' || spec == 'i')
		return (ft_print_number_bonus(va_arg(ap, int), f));
	else if (spec == 'u')
		return (ft_print_unsigned_bonus((unsigned int)va_arg(ap, int), f));
	else if (spec == 'x' || spec == 'X')
		return (ft_print_hex_bonus(va_arg(ap, unsigned int), spec, f));
	else if (spec == 'p')
		return (ft_printaddress_bonus(va_arg(ap, void *), f));
	else if (spec == '%')
		return (ft_write_bonus(1, "%", 1));
	return (-1);
}

static int	ft_format_handler(const char *format, va_list ap, int *i)
{
	int	f[8];
	int	start;

	start = *i;
	(*i)++;
	ft_parse_flags(format, i, f);
	f[6] = ft_get_nbr(format, i);
	if (format[*i] == '.')
	{
		f[5] = 1;
		(*i)++;
		f[7] = ft_get_nbr(format, i);
	}
	if (format[*i] && ft_strchr("csdiuxXp%", format[*i]))
		return (printer(format[*i], ap, f));
	*i = start;
	return (ft_write_bonus(1, &format[*i], 1));
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		count;
	int		i;
	int		check;

	if (!format)
		return (-1);
	va_start(ap, format);
	i = 0;
	count = 0;
	while (format[i])
	{
		if (format[i] == '%')
			check = ft_format_handler(format, ap, &i);
		else
			check = ft_write_bonus(1, &format[i], 1);
		if (check == -1)
			return (-1);
		count += check;
		i++;
	}
	va_end(ap);
	return (count);
}
