/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_number_bonus.c                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 13:19:50 by eldsahag          #+#    #+#             */
/*   Updated: 2026/12/04 13:27:14 by eldsahag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	ft_nbr_len(long nb, int *f)
{
	int	len;

	if (nb == 0 && f[5] && f[7] == 0)
		return (0);
	if (nb == 0)
		return (1);
	len = 0;
	while (nb > 0)
	{
		nb /= 10;
		len++;
	}
	return (len);
}

static int	ft_put_abs(long nb)
{
	char	c;

	if (nb >= 10 && ft_put_abs(nb / 10) == -1)
		return (-1);
	c = (nb % 10) + '0';
	if (ft_write_bonus(1, &c, 1) == -1)
		return (-1);
	return (0);
}

static int	ft_put_sign(int neg, int *f)
{
	if (neg)
		return (ft_write_bonus(1, "-", 1));
	if (f[4])
		return (ft_write_bonus(1, "+", 1));
	if (f[3])
		return (ft_write_bonus(1, " ", 1));
	return (0);
}

static int	ft_zero_len(int d_len, int sign, int *f)
{
	if (f[5] && f[7] > d_len)
		return (f[7] - d_len);
	if (f[1] && f[6] > d_len + sign)
		return (f[6] - d_len - sign);
	return (0);
}

int	ft_print_number_bonus(int n, int *f)
{
	long	nb;
	int		d_len;
	int		z_len;
	int		sign;
	int		pad;

	nb = n;
	sign = (nb < 0 || f[4] || f[3]);
	if (nb < 0)
		nb = -nb;
	d_len = ft_nbr_len(nb, f);
	z_len = ft_zero_len(d_len, sign, f);
	pad = f[6] - (sign + z_len + d_len);
	if (pad < 0)
		pad = 0;
	if ((!f[0] && ft_print_pad(pad, ' ') == -1) || ft_put_sign(n < 0, f) == -1)
		return (-1);
	if (ft_print_pad(z_len, '0') == -1 || (d_len > 0 && ft_put_abs(nb) == -1))
		return (-1);
	if (f[0] && ft_print_pad(pad, ' ') == -1)
		return (-1);
	return (pad + sign + z_len + d_len);
}
