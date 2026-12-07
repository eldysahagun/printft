/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_number.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:47:41 by eldsahag          #+#    #+#             */
/*   Updated: 2026/12/02 12:08:15 by eldsahag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/*for signed %d and %i*/

int	ft_print_number(int n)
{
	int			len;
	long long	nb;
	int			check;

	len = 0;
	nb = n;
	if (nb < 0)
	{
		check = ft_printchar('-');
		if (check == -1)
			return (-1);
		len += check;
		nb = -nb;
	}
	check = ft_print_base((unsigned long long)nb, "0123456789", 10);
	if (check == -1)
		return (-1);
	len += check;
	return (len);
}
