/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printstr_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:15:00 by eldsahag          #+#    #+#             */
/*   Updated: 2026/12/06 18:20:00 by eldsahag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

static int	slen(char *s, int *f)
{
	int	len;

	len = 0;
	while (s[len])
		len++;
	if (f[5] && f[7] < len)
		len = f[7];
	return (len);
}

static int	ft_putstr_pad(char *s, int len, int *f)
{
	int	count;
	int	check;

	count = 0;
	if (!f[0])
	{
		check = ft_print_pad(f[6] - len, ' ');
		if (check == -1)
			return (-1);
		count += check;
	}
	check = ft_write_bonus(1, s, len);
	if (check == -1)
		return (-1);
	count += check;
	if (f[0])
	{
		check = ft_print_pad(f[6] - len, ' ');
		if (check == -1)
			return (-1);
		count += check;
	}
	return (count);
}

int	ft_printstr_bonus(char *s, int *f)
{
	int	len;

	if (!s && f[5] && f[7] < 6)
		s = "";
	else if (!s)
		s = "(null)";
	len = slen(s, f);
	return (ft_putstr_pad(s, len, f));
}
