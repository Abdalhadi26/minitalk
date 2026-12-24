/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_diu.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayasrah <aayasrah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 16:00:28 by aayasrah          #+#    #+#             */
/*   Updated: 2025/09/23 13:58:50 by aayasrah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	put_decimal_integer(int n)
{
	int		len;
	char	c;

	len = 0;
	if (n == -2147483648)
		return (write(1, "-2147483648", 11));
	if (n < 0)
	{
		len += write(1, "-", 1);
		n *= -1;
	}
	if (n > 9)
	{
		len += put_decimal_integer(n / 10);
		c = (n % 10) + '0';
		len += write(1, &c, 1);
	}
	else
	{
		c = n + '0';
		len += write(1, &c, 1);
	}
	return (len);
}

int	put_u_decimal(unsigned int n)
{
	int		len;
	char	c;

	len = 0;
	if (n > 9)
	{
		len += put_decimal_integer(n / 10);
		c = (n % 10) + '0';
		len += write(1, &c, 1);
	}
	else
	{
		c = n + '0';
		len += write(1, &c, 1);
	}
	return (len);
}
