/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bduffey <bduffey@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/22 15:51:56 by bduffey           #+#    #+#             */
/*   Updated: 2026/06/25 14:26:17 by bduffey          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	buffer[BUFFER_SIZE + 1];
	char		*line;
	ssize_t		bytes_read;

	bytes_read = 1;
	line = NULL;
	if (!buffer[0])
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		buffer[bytes_read] = 0;
	}
	while (bytes_read > 0)
	{
		if (has_newline(buffer))
			return (line_join(line, buffer));
		line = line_join(line, buffer);
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		buffer[bytes_read] = 0;
		if (bytes_read == 0)
			return (line);
		else if (bytes_read < 0)
			return (line = handle_read_error(line));
	}
	return (NULL);
}
