/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mehkhedh <mehkhedh@learner.42.tech>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 19:18:23 by mehkhedh          #+#    #+#             */
/*   Updated: 2026/12/02 19:18:24 by mehkhedh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	normies(const char *s, va_list vars, int *i, int *len)
{
	int	l;

	if (s[*i + 1] == 'c')
		*len += ft_putchar(va_arg(vars, int));
	if (s[*i + 1] == 's')
		*len += ft_putstr(va_arg(vars, char *));
	if (s[*i + 1] == 'p')
		*len += ft_pointer(va_arg(vars, unsigned long long));
	if (s[*i + 1] == 'd' || s[*i + 1] == 'i')
	{
		ft_integer(va_arg(vars, int), &l);
		*len += l;
	}
	if (s[*i + 1] == 'u')
		*len += ft_unsigned(va_arg(vars, unsigned int));
	if (s[*i + 1] == 'x' || s[*i + 1] == 'X')
	{
		ft_hex(va_arg(vars, int), s[*i + 1], &l);
		*len += l;
	}
	if (s[*i + 1] == '%')
	{
		write(1, "%", 1);
		*len += 1;
	}
}

int	ft_printf(char const *s, ...)
{
	int		i;
	int		len;
	va_list	vars;

	va_start(vars, s);
	i = 0;
	len = 0;
	if (!s)
		return (-1);
	while (s[i])
	{
		if (s[i] == '%')
		{
			normies(s, vars, &i, &len);
			i++;
		}
		else
		{
			write(1, &s[i], 1);
			len++;
		}
		i++;
	}
	va_end(vars);
	return (len);
}
