/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   substr.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aisdaoun <aisdaoun@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/28 20:18:35 by aisdaoun          #+#    #+#             */
/*   Updated: 2024/12/28 20:18:37 by aisdaoun         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	f_strlcpy(char *dst, const char *src, size_t dstsize)
{
	size_t	i;
	size_t	srclen;

	srclen = 0;
	while (src[srclen])
		srclen++;
	i = 0;
	if (dstsize == 0)
		return (srclen);
	while ((i < srclen) && (i < dstsize - 1))
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = '\0';
	return (srclen);
}

char	*_substr(char const *s, unsigned int start, size_t len)
{
	char	*res;
	size_t	slen;

	if (s == NULL)
		return (NULL);
	slen = 0;
	while (s[slen])
		slen++;
	if (start >= slen)
		len = 0;
	else if (start + len > slen)
		len = slen - start;
	res = malloc(len + 1);
	if (res == NULL)
		return (NULL);
	if (start >= slen)
		res[0] = 0;
	else
		f_strlcpy(res, s + start, len + 1);
	return (res);
}
