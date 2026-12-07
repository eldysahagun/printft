/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_address.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:37:36 by eldsahag          #+#    #+#             */
/*   Updated: 2026/12/02 12:06:47 by eldsahag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_print_address(void *ptr)
{
	unsigned long	addr;
	int				count;
	int				check;

	count = 0;
	addr = (unsigned long)ptr;
	if (!addr)
		return (ft_printstr("(nil)"));
	check = ft_printstr("0x");
	if (check == -1)
		return (-1);
	count += check;
	check = ft_print_base(addr, "0123456789abcdef", 16);
	if (check == -1)
		return (-1);
	count += check;
	return (count);
}
