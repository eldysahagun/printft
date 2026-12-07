/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_base.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:49:39 by eldsahag          #+#    #+#             */
/*   Updated: 2026/12/02 12:04:25 by eldsahag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

/*
** Universal unsigned converter
** (handles %u, %x, %X, %p, and positive %d/%i)
*/
int	ft_print_base(unsigned long long n, char *base, unsigned int base_len)
{
	int	len;
	int	check;

	len = 0;
	check = 0;
	if (n >= base_len)
	{
		check = ft_print_base(n / base_len, base, base_len);
		if (check == -1)
			return (-1);
		len += check;
	}
	check = ft_printchar(base[n % base_len]);
	if (check == -1)
		return (-1);
	len += check;
	return (len);
}
