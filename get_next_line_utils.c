/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atchchan <atchchan@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 18:38:37 by atchchan          #+#    #+#             */
/*   Updated: 2026/12/02 19:35:10 by atchchan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(const char *s);
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strchr(const char *s, int c);
size_t	ft_strlcpy(char *dst, const char *src, size_t size);
char	*ft_substr(char const *s, unsigned int start, size_t len);

size_t	ft_strlen(const char *s)
{
	size_t	i;

	if (!s)
		return (0);
	i = 0;
	while (*s)
	{
		s++;
		i++;
	}
	return (i);
}

char	*ft_strjoin(char const *s1, char const *s2)
{
	size_t	s;
	char	*str;
	char	*p;
	size_t	i;

	s = ft_strlen(s1) + ft_strlen(s2) + 1;
	str = malloc(s);
	if (!str)
		return (NULL);
	p = (char *)s1;
	i = 0;
	if (s1 == NULL || !(*s1))
		p = (char *)s2;
	while (*p)
	{
		str[i] = *p;
		p++;
		i++;
		if (!(*p) && i != s - 1)
			p = (char *)s2;
	}
	str[i] = '\0';
	return (str);
}

char	*ft_strchr(const char *s, int c)
{
	const char	*p;

	if (!s)
		return ((char *)s);
	p = s;
	while (*p)
	{
		if (*p == (char)c)
			return ((char *)p);
		p++;
	}
	if ((char)c == '\0')
		return ((char *)p);
	return (NULL);
}

size_t	ft_strlcpy(char *dst, const char *src, size_t size)
{
	size_t	i;

	if (size == 0)
		return (ft_strlen(src));
	i = 0;
	while (src[i] && i < size - 1)
	{
		dst[i] = src[i];
		i++;
	}
	dst[i] = 0x00;
	return (ft_strlen(src));
}

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	size_t	size;
	char	*si;
	char	*p;

	size = ft_strlen(s);
	if (len == 0 || start > size)
		return (NULL);
	if (size - start < len)
		len = size - start;
	si = (char *)s + start;
	p = malloc(len + 1);
	if (!p)
		return (NULL);
	ft_strlcpy(p, si, len + 1);
	return (p);
}
