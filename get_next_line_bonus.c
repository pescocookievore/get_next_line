/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alsmith <alsmith@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/15 17:35:36 by alsmith           #+#    #+#             */
/*   Updated: 2026/12/17 13:08:52 by alsmith          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*get_next_line(int fd)
{
	static char	stash[MAX_FD][BUFFER_SIZE + 1];
	char		*line;
	ssize_t		read_count;

	if (fd < 0 || fd >= MAX_FD || BUFFER_SIZE <= 0)
		return (NULL);
	line = NULL;
	while (1)
	{
		if (stash[fd][0] && ft_take_stash(stash[fd], &line))
			return (line);
		read_count = read(fd, stash[fd], BUFFER_SIZE);
		if (read_count <= 0)
		{
			stash[fd][0] = '\0';
			if (read_count < 0)
			{
				free(line);
				line = NULL;
			}
			return (line);
		}
		stash[fd][read_count] = '\0';
	}
}
