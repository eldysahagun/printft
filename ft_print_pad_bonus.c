/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_pad_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: eldsahag <eldsahag@student.42firenze.it    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 12:24:43 by eldsahag          #+#    #+#             */
/*   Updated: 2026/12/04 14:02:16 by eldsahag         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"

int	ft_write_bonus(int fd, const void *buf, size_t count)
{
	int	ret;

	ret = write(fd, buf, count);
	if (ret == -1)
		return (-1);
	return (ret);
}

int	ft_print_pad(int len, char pad_char)
{
	int	count;

	count = 0;
	while (len > 0)
	{
		if (ft_write_bonus(1, &pad_char, 1) == -1)
			return (-1);
		count++;
		len--;
	}
	return (count);
}
