/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printstr.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:12:29 by eldsahag          #+#    #+#             */
/*   Updated: 2026/12/01 13:59:30 by eldsahag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printstr(char *str)
{
	int	count;
	int	check;

	if (!str)
		return (ft_printstr("(null)"));
	count = 0;
	check = 0;
	while (str[count] != '\0')
	{
		check = ft_printchar(str[count]);
		if (check == -1)
			return (-1);
		count += check;
	}
	return (count);
}
