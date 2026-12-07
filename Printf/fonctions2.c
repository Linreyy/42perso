/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fonctions2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: maramos <maramos@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 12:03:47 by maramos           #+#    #+#             */
/*   Updated: 2026/12/03 12:03:48 by maramos          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_lowerhex(unsigned int n)
{
	char	*base;
	int		size;

	base = "0123456789abcdef";
	size = 0;
	if (n >= 16)
		size = size + ft_lowerhex(n / 16);
	write (1, &base[n % 16], 1);
	size++;
	return (size);
}

int	ft_upperhex(unsigned int n)
{
	char	*base;
	int		size;

	base = "0123456789ABCDEF";
	size = 0;
	if (n >= 16)
		size = size + ft_upperhex(n / 16);
	write (1, &base[n % 16], 1);
	size++;
	return (size);
}
