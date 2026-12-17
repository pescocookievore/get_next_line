/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alsmith <alsmith@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:35:43 by alsmith           #+#    #+#             */
/*   Updated: 2026/12/17 13:48:57 by alsmith          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

ssize_t	ft_strchr(const char *s, int c)
{
	size_t	i;

	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return (i);
		i++;
	}
	if ((char)c == '\0')
		return (i);
	return (-1);
}

char	*ft_append_line(char *line, char *stash, size_t len)
{
	char	*new_line;
	size_t	old_len;
	size_t	i;

	old_len = 0;
	if (line)
		old_len = ft_strlen(line);
	new_line = malloc(old_len + len + 1);
	if (!new_line)
	{
		free(line);
		return (NULL);
	}
	i = -1;
	while (++i < old_len)
		new_line[i] = line[i];
	while (i < old_len + len)
	{
		new_line[i] = stash[i - old_len];
		i++;
	}
	new_line[i] = '\0';
	return (free(line), new_line);
}

int	ft_take_stash(char *stash, char **line)
{
	size_t	len;
	size_t	i;
	int		done;

	len = ft_strchr(stash, '\n') + 1;
	if (!len)
		len = ft_strlen(stash);
	done = (stash[len - 1] == '\n');
	*line = ft_append_line(*line, stash, len);
	if (!*line)
	{
		stash[0] = '\0';
		return (1);
	}
	i = 0;
	while (stash[len + i])
	{
		stash[i] = stash[len + i];
		i++;
	}
	stash[i] = '\0';
	return (done);
}
