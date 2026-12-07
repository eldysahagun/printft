/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_hex_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 13:30:13 by eldsahag          #+#    #+#             */
/*   Updated: 2026/12/06 18:25:00 by eldsahag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	ft_hex_len(unsigned int n, int *f)
{
	int	len;

	if (n == 0 && f[5] && f[7] == 0)
		return (0);
	if (n == 0)
		return (1);
	len = 0;
	while (n > 0)
	{
		n /= 16;
		len++;
	}
	return (len);
}

static int	ft_put_hex(unsigned int n, char spec)
{
	char	*base;

	if (spec == 'X')
		base = "0123456789ABCDEF";
	else
		base = "0123456789abcdef";
	if (n >= 16 && ft_put_hex(n / 16, spec) == -1)
		return (-1);
	if (ft_write_bonus(1, &base[n % 16], 1) == -1)
		return (-1);
	return (0);
}

static int	ft_hex_zeros(int d_len, int pre, int *f)
{
	if (f[5] && f[7] > d_len)
		return (f[7] - d_len);
	if (f[1] && f[6] > d_len + pre)
		return (f[6] - d_len - pre);
	return (0);
}

static int	ft_put_hex_pre(int pre, char spec)
{
	if (pre && spec == 'X')
		return (ft_write_bonus(1, "0X", 2));
	if (pre)
		return (ft_write_bonus(1, "0x", 2));
	return (0);
}

int	ft_print_hex_bonus(unsigned int n, char spec, int *f)
{
	int	d_len;
	int	z_len;
	int	pre;
	int	pad;

	pre = 2 * (f[2] && n != 0);
	d_len = ft_hex_len(n, f);
	z_len = ft_hex_zeros(d_len, pre, f);
	pad = f[6] - (pre + z_len + d_len);
	if (pad < 0)
		pad = 0;
	if ((!f[0] && ft_print_pad(pad, ' ') == -1)
		|| ft_put_hex_pre(pre, spec) == -1)
		return (-1);
	if (ft_print_pad(z_len, '0') == -1
		|| (d_len > 0 && ft_put_hex(n, spec) == -1))
		return (-1);
	if (f[0] && ft_print_pad(pad, ' ') == -1)
		return (-1);
	return (pad + pre + z_len + d_len);
}
