/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atchchan <atchchan@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/03 17:48:32 by atchchan          #+#    #+#             */
/*   Updated: 2026/12/02 21:32:38 by atchchan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char		*get_next_line(int fd);
static int	readtiln(int fd, char **rest);
static char	*extract(char *rest);
static void	trim(char **rest);

char	*get_next_line(int fd)
{
	static char	*rest;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (readtiln(fd, &rest) == -1 || !rest || !*rest)
	{
		free(rest);
		rest = NULL;
		return (NULL);
	}
	line = extract(rest);
	if (!line)
	{
		free(rest);
		rest = NULL;
		return (NULL);
	}
	trim(&rest);
	return (line);
}

static int	readtiln(int fd, char **rest)
{
	char	*buf;
	char	*new_rest;
	ssize_t	bytes;

	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (-1);
	bytes = 1;
	while (bytes > 0 && !ft_strchr(*rest, '\n'))
	{
		bytes = read(fd, buf, BUFFER_SIZE);
		if (bytes > 0)
		{
			buf[bytes] = '\0';
			new_rest = ft_strjoin(*rest, buf);
			free(*rest);
			*rest = new_rest;
			if (!*rest)
				bytes = -1;
		}
	}
	free(buf);
	if (bytes < 0)
		return (-1);
	return (0);
}

static char	*extract(char *rest)
{
	char	*p;

	p = ft_strchr(rest, '\n');
	if (!p)
		return (ft_substr(rest, 0, ft_strlen(rest)));
	return (ft_substr(rest, 0, p - rest + 1));
}

static void	trim(char **rest)
{
	char	*p;
	char	*new_rest;

	p = ft_strchr(*rest, '\n');
	if (!p || !p[1])
	{
		free(*rest);
		*rest = NULL;
		return ;
	}
	new_rest = ft_substr(*rest, p - *rest + 1, ft_strlen(p + 1));
	free(*rest);
	*rest = new_rest;
}
