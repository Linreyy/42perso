/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maramos <maramos@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:04:03 by maramos           #+#    #+#             */
/*   Updated: 2026/12/03 12:04:04 by maramos          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

//# include "libft.h"
# include <stdarg.h>
# include <unistd.h>

int	ft_printf(const char *format, ...);
int	ft_putchar(int c);
int	ft_putunsigned(unsigned int n);
int	ft_putstr(char *s);
int	ft_adress(unsigned long	long n, int firstcall);
int	ft_putnbr(int n);
int	ft_lowerhex(unsigned int n);
int	ft_upperhex(unsigned int n);

#endif