/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_xX.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayasrah <aayasrah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/22 12:21:55 by aayasrah          #+#    #+#             */
/*   Updated: 2025/09/23 13:57:36 by aayasrah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	put_l_hex(unsigned int a)
{
	int		len;
	char	buff[12];
	int		i;

	if (a == 0)
		return (write(1, "0", 1));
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
	len = i;
	i -= 1;
	while (i >= 0)
		write(1, &buff[i--], 1);
	return (len);
}

int	put_u_hex(unsigned int a)
{
	int		len;
	char	buff[12];
	int		i;

	if (a == 0)
		return (write(1, "0", 1));
	i = 0;
	while (a != 0)
	{
		if (a % 16 <= 9)
			buff[i] = (a % 16) + '0';
		else
			buff[i] = (a % 16) + 55;
		a /= 16;
		i++;
	}
	len = i;
	i -= 1;
	while (i >= 0)
		write(1, &buff[i--], 1);
	return (len);
}
