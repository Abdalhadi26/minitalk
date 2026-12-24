/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_csp.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayasrah <aayasrah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 13:02:31 by aayasrah          #+#    #+#             */
/*   Updated: 2025/09/23 13:31:59 by aayasrah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	put_char(int c)
{
	return (write(1, &c, 1));
}

int	put_str(char *str)
{
	int	i;

	if (!str)
	{
		i = write(1, "(null)", 6);
		return (i);
	}
	i = 0;
	while (str[i] != 0)
	{
		write(1, &str[i], 1);
		i++;
	}
	return (i);
}

int	put_pointer(void *ptr)
{
	int				len;
	char			buff[18];
	int				i;
	unsigned long	a;

	a = (unsigned long)ptr;
	if (a == 0)
		return (write(1, "(nil)", 5));
	i = 0;
	while (a != 0)
	{
		if (a % 16 <= 9)
			buff[i] = (a % 16) + '0';
		else
			buff[i] = (a % 16) + 87;
		a /= 16;
		i++;
	}
	buff[i++] = 'x';
	buff[i] = '0';
	len = i + 1;
	while (i >= 0)
		write(1, &buff[i--], 1);
	return (len);
}
