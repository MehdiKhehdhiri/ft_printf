/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_hex.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehkhedh <mehkhedh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:15:11 by mehkhedh          #+#    #+#             */
/*   Updated: 2026/12/02 19:15:13 by mehkhedh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
/*
int	ft_neg_hex(unsigned int n, char *hex)
{
	int			length;
	char		*result;
	long long	nbr;
	int			l;

	result = malloc(sizeof(char) * ft_intlen(n) + 1);
	if (!result)
		return (0);
	l = ft_intlen(n);
	length = 0;
	nbr = 4294967295 + n + 1;
	if (n == 0)
		write(1, "0", 1);
	while (nbr != 0)
	{
		result[length] = hex[(nbr % 16)];
		nbr /= 16;
		length++;
	}
	while (--length >= 0 && n != 0)
		write(1, &result[length], 1);
	free (result);
	return (l);
}
*/
void	ft_checkx(char x, char **hex)
{
	if (x == 'x')
		*hex = "0123456789abcdef";
	else if (x == 'X')
		*hex = "0123456789ABCDEF";
}

void	ft_hex(unsigned int n, char x, int *l)
{
	int		length;
	char	result[8];
	char	*hex;

	hex = NULL;
	ft_checkx(x, &hex);
	if (!hex)
		return ;
	if (n == 0)
	{
		*l = write(1, "0", 1);
		return ;
	}
	length = 0;
	while (n != 0)
	{
		result[length++] = hex[n % 16];
		n /= 16;
	}
	*l = length;
	while (--length >= 0)
		write(1, &result[length], 1);
}
