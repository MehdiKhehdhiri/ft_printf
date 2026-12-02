/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unsigned.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehkhedh <mehkhedh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:19:29 by mehkhedh          #+#    #+#             */
/*   Updated: 2026/12/02 19:19:40 by mehkhedh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_unsigned(unsigned int n)
{
	int				length;
	char			*result;
	unsigned long	nbr;
	int				l;

	result = malloc(sizeof(char) * ft_intlen(n));
	length = 0;
	nbr = n;
	if (nbr == 0)
	{
		write(1, "0", 1);
		length = 1;
	}
	while (nbr != 0)
	{
		result[length] = nbr % 10 + '0';
		nbr /= 10;
		length++;
	}
	l = length;
	while (--length >= 0 && n != 0)
		write(1, &result[length], 1);
	free(result);
	return (l);
}
