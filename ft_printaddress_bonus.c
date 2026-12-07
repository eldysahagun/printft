/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printaddress_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:32:19 by eldsahag          #+#    #+#             */
/*   Updated: 2026/12/04 12:47:13 by eldsahag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	ptr_len(unsigned long n)
{
	int	len;

	len = 2;
	if (n == 0)
		return (3);
	while (n > 0)
	{
		n /= 16;
		len++;
	}
	return (len);
}

static int	print_hex(unsigned long n)
{
	char	*base;

	base = "0123456789abcdef";
	if (n >= 16 && print_hex(n / 16) == -1)
		return (-1);
	if (ft_write_bonus(1, &base[n % 16], 1) == -1)
		return (-1);
	return (0);
}

int	ft_printaddress_bonus(void *ptr, int *f)
{
	unsigned long	addr;
	int				len;
	int				pad;

	if (!ptr)
		return (ft_printstr_bonus("(nil)", f));
	addr = (unsigned long)ptr;
	len = ptr_len(addr);
	pad = f[6] - len;
	if (pad < 0)
		pad = 0;
	if (!f[0] && ft_print_pad(pad, ' ') == -1)
		return (-1);
	if (ft_write_bonus(1, "0x", 2) == -1 || print_hex(addr) == -1)
		return (-1);
	if (f[0] && ft_print_pad(pad, ' ') == -1)
		return (-1);
	return (pad + len);
}
