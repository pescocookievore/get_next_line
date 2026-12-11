/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alsmith <alsmith@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 11:45:52 by alsmith           #+#    #+#             */
/*   Updated: 2026/12/11 19:31:18 by alsmith          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdio.h>


char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	char		*rest;
	size_t		len;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = ft_read_stash(fd, stash, malloc((size_t)BUFFER_SIZE));
	if (!stash)
		return (NULL);
	len = ft_strchr(stash, '\n') + 1;
	if (!len)
		len = ft_strlen(stash);
	line = ft_substr(stash, 0, len);
	rest = NULL;
	if (line && stash[len])
		rest = ft_substr(stash + len, 0, ft_strlen(stash + len));
	if (stash[len] && !rest)
	{
		free(line);
		line = NULL;
	}
	free(stash);
	stash = rest;
	return (line);
}

void	string_printer(char *string)
{
	int	index;

	index = 0;
	while (string[index])
	{
		write(1, &(string[index]), 1);
		index++;
	}
}

void	function(int exemplo_copy)
{
	static int number = 0;
	int	i;

	exemplo_copy = 6;
	printf("exemplo_copy%p\n", &exemplo_copy);
	printf("number %p\n", &number);
	printf("i %p\n", &i);
	i = 5;
	printf("inside the function === %d\n", exemplo_copy);
	printf("%d\n", number);
	while (number < i)
		number++;
}

int	main(void)
{
	char *line;
	int	fd;

	
	fd = open("/home/alsmith/CommonCore/Milestone01/get_next_line/test.txt", O_RDONLY);
	if (fd < 0)
		return (1);
		
	line = get_next_line(fd);
	if (line)
	{
		string_printer(line);
		free(line);		
	}
	line = get_next_line(fd);
	if (line)
	{
		string_printer(line);
		free(line);		
	}
	return (0);
		
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		printf("You wrote --> %s", line);
		free(line);
	}
	int	exemplo;

	exemplo = 5;
	printf("number %p\n", &exemplo);
	printf("before == %d\n", exemplo);
	function(exemplo);
	printf("number %p\n", &exemplo);
	printf("after == %d\n", exemplo);
}
