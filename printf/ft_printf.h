/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aayasrah <aayasrah@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/10 12:33:49 by aayasrah          #+#    #+#             */
/*   Updated: 2025/09/22 13:09:43 by aayasrah         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <unistd.h>

int	ft_printf(const char *format, ...);
int	put_char(int c);
int	put_str(char *str);
int	put_pointer(void *ptr);
int	put_decimal_integer(int n);
int	put_u_decimal(unsigned int n);
int	put_l_hex(unsigned int a);
int	put_u_hex(unsigned int a);

#endif