/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayasrah <aayasrah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/08 14:10:14 by aayasrah          #+#    #+#             */
/*   Updated: 2025/09/23 13:58:15 by aayasrah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	handle_specifier(const char **format_refrence, va_list args);

int	ft_printf(const char *format, ...)
{
	va_list	args;
	int		count;
	int		res;

	va_start(args, format);
	if (!format)
		return (-1);
	count = 0;
	res = 0;
	while (*format)
	{
		if (*format == '%' && *(format + 1) != '\0')
			res = handle_specifier(&format, args);
		else
		{
			res = write(1, format, 1);
			format++;
		}
		if (res == -1)
			return (-1);
		count += res;
	}
	va_end(args);
	return (count);
}

int	handle_specifier(const char **format_refrence, va_list args)
{
	int	res;

	res = 0;
	if (*(*format_refrence + 1) == 'c')
		res = put_char(va_arg(args, int));
	else if (*(*format_refrence + 1) == 's')
		res = put_str(va_arg(args, char *));
	else if (*(*format_refrence + 1) == 'p')
		res = put_pointer(va_arg(args, void *));
	else if (*(*format_refrence + 1) == 'd' || *(*format_refrence + 1) == 'i')
		res = put_decimal_integer(va_arg(args, int));
	else if (*(*format_refrence + 1) == 'u')
		res = put_u_decimal(va_arg(args, unsigned int));
	else if (*(*format_refrence + 1) == 'x')
		res = put_l_hex(va_arg(args, unsigned int));
	else if (*(*format_refrence + 1) == 'X')
		res = put_u_hex(va_arg(args, unsigned int));
	else if (*(*format_refrence + 1) == '%')
		res = write(1, "%%", 1);
	else
		res = write(1, "%%", 1);
	*format_refrence += 2;
	return (res);
}
