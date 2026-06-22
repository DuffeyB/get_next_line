/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bduffey <bduffey@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/14 14:00:59 by bduffey           #+#    #+#             */
/*   Updated: 2026/06/22 15:50:11 by bduffey          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;
	char		*buffer;
	ssize_t		bytes;

	bytes = 1;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	while (!find_newline(stash) && bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (free(buffer), free(stash), stash = NULL);
		stash = append_stash(stash, buffer, bytes);
	}
	free(buffer);
	if (!stash || !*stash)
		return (free(stash), stash = NULL);
	line = extract_line(stash);
	stash = update_stash(stash, find_newline(stash));
	return (line);
}

#include <stdio.h>
#include <fcntl.h>

int main(void)
{
	int fd;
	char *str;

	fd = open("text.txt", O_RDONLY);
	str = get_next_line(fd);
	printf("line: %s", str);
	free(str);
	return (0);
}
