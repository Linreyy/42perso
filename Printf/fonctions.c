/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fonctions.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maramos <maramos@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:02:58 by maramos           #+#    #+#             */
/*   Updated: 2026/12/03 12:02:59 by maramos          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <unistd.h>

int	ft_putchar(int c)
{
	write (1, &c, 1);
	return (1);
}

int	ft_adress(unsigned long long n, int firstcall)
{
	char			*base;
	int				size;

	if (!n)
	{
		write(1, "(nil)", 5);
		return (5);
	}
	base = "0123456789abcdef";
	size = 0;
	if (firstcall != 0)
	{
		write (1, "0x", 2);
		size = size + 2;
	}
	if (n >= 16)
		size = size + ft_adress(n / 16, 0);
	write (1, &base[n % 16], 1);
	size++;
	return (size);
}

int	ft_putstr(char *s)
{
	int	i;
	int	size;

	if (!s)
		return (ft_putstr("(null)"));
	i = 0;
	size = 0;
	while (s[i])
	{
		write (1, &s[i], 1);
		size++;
		i++;
	}
	return (size);
}

int	ft_putunsigned(unsigned int n)
{
	unsigned int	nb;
	int				size;

	size = 0;
	nb = n;
	if (nb > 9)
	{
		size = size + ft_putunsigned(nb / 10);
		size = size + ft_putunsigned(nb % 10);
	}
	if (nb < 10)
	{
		size = size + ft_putchar(nb + '0');
	}
	return (size);
}

int	ft_putnbr(int n)
{
	long int	nb;
	int			size;

	size = 0;
	nb = n;
	if (nb < 0)
	{
		size = size + ft_putchar('-');
		nb = -nb;
	}
	if (nb > 9)
	{
		size = size + ft_putnbr(nb / 10);
		size = size + ft_putnbr(nb % 10);
	}
	if (nb < 10)
		size = size + ft_putchar(nb + '0');
	return (size);
}
