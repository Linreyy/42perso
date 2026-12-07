/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maramos <maramos@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 11:57:54 by maramos           #+#    #+#             */
/*   Updated: 2026/12/03 11:58:00 by maramos          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	flag_handle(char flag, va_list ap)
{
	int	size;

	size = 0;
	{
		if (flag == 'i' || flag == 'd')
			size = size + ft_putnbr(va_arg(ap, int));
		if (flag == 'c')
			size = size + ft_putchar(va_arg(ap, int));
		if (flag == 's')
			size = size + ft_putstr(va_arg(ap, char *));
		if (flag == 'p')
			size = size + ft_adress((unsigned long long)va_arg(ap, void *), 1);
		if (flag == 'u')
			size = size + ft_putunsigned(va_arg(ap, unsigned int));
		if (flag == 'x')
			size = size + ft_lowerhex(va_arg(ap, unsigned int));
		if (flag == 'X')
			size = size + ft_upperhex(va_arg(ap, unsigned int));
		if (flag == '%')
		{
			write(1, "%", 1);
			size++;
		}
	}
	return (size);
}

int	ft_printf(const char *format, ...)
{
	va_list	ap;
	int		i;
	int		size;

	i = 0;
	size = 0;
	if (format == NULL)
		return (-1);
	va_start(ap, format);
	while (format[i])
	{
		if (format[i] != '%')
		{
			write (1, &format[i], 1);
			size++;
		}
		else if (format[i] == '%')
		{
			size = size + flag_handle(format[i + 1], ap);
			i++;
		}
		i++;
	}
	va_end(ap);
	return (size);
}

/*int	main(void)
{
	//void *nb;
	int	i;
	//char c = 50;
	char str[] = "Hello";
	//unsigned int u = 50;
	i = ft_printf("%s\nyo\n", str);
	//ft_printf("\n");
	ft_printf("%s\nyo%i", str, i);
	//ft_printf("%i\n", i);
	return (0);
}*/