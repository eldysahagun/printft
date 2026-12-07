/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printchar_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:02:07 by eldsahag          #+#    #+#             */
/*   Updated: 2026/12/04 12:26:31 by eldsahag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	ft_printchar_bonus(int c, int *f)
{
	unsigned char	ch;
	int				count;
	int				check;

	ch = (unsigned char)c;
	count = 0;
	if (!f[0])
	{
		check = ft_print_pad(f[6] - 1, ' ');
		if (check == -1)
			return (-1);
		count += check;
	}
	if (ft_write_bonus(1, &ch, 1) == -1)
		return (-1);
	count++;
	if (f[0])
	{
		check = ft_print_pad(f[6] - 1, ' ');
		if (check == -1)
			return (-1);
		count += check;
	}
	return (count);
}
