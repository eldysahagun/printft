/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_unsigned_bonus.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 13:36:13 by eldsahag          #+#    #+#             */
/*   Updated: 2026/12/04 13:37:06 by eldsahag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	ft_uns_len(unsigned int n, int *f)
{
	int	len;

	if (n == 0 && f[5] && f[7] == 0)
		return (0);
	if (n == 0)
		return (1);
	len = 0;
	while (n > 0)
	{
		n /= 10;
		len++;
	}
	return (len);
}

static int	ft_put_uns(unsigned int n)
{
	char	c;

	if (n >= 10 && ft_put_uns(n / 10) == -1)
		return (-1);
	c = (n % 10) + '0';
	if (ft_write_bonus(1, &c, 1) == -1)
		return (-1);
	return (0);
}

static int	ft_uns_zeros(int d_len, int *f)
{
	if (f[5] && f[7] > d_len)
		return (f[7] - d_len);
	if (f[1] && f[6] > d_len)
		return (f[6] - d_len);
	return (0);
}

int	ft_print_unsigned_bonus(unsigned int n, int *f)
{
	int	d_len;
	int	z_len;
	int	pad;

	d_len = ft_uns_len(n, f);
	z_len = ft_uns_zeros(d_len, f);
	pad = f[6] - (z_len + d_len);
	if (pad < 0)
		pad = 0;
	if (!f[0] && ft_print_pad(pad, ' ') == -1)
		return (-1);
	if (ft_print_pad(z_len, '0') == -1)
		return (-1);
	if (d_len > 0 && ft_put_uns(n) == -1)
		return (-1);
	if (f[0] && ft_print_pad(pad, ' ') == -1)
		return (-1);
	return (pad + z_len + d_len);
}
