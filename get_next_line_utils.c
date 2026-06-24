/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bduffey <bduffey@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/22 15:52:55 by bduffey           #+#    #+#             */
/*   Updated: 2026/06/24 14:35:24 by bduffey          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	safelen(char *string)
{
	size_t	size;

	size = 0;
	while (string && string[size])
		size++;
	return (size);
}

size_t	has_newline(char *buffer)
{
	size_t	location;

	location = 0;
	while (buffer[location])
	{
		if (buffer[location++] == '\n')
			return (location);
	}
	return (0);
}

char	*line_join(char *line, char *buffer)
{
	char	*join;
	size_t	size;
	size_t	current;
	size_t	position;

	size = has_newline(buffer);
	if (has_newline(buffer))
		join = malloc(sizeof(*join) * (safelen(line) + size + 1));
	else
		join = malloc(sizeof(*join) * (safelen(line) + safelen(buffer) + 1));
	if (!join)
		return (NULL);
	current = 0;
	position = 0;
	while (line && line[current])
		join[position++] = line[current++];
	current = 0;
	while (buffer[current] && buffer[current] != '\n')
		join[position++] = buffer[current++];
	if (buffer[current++] == '\n')
		join[position++] = '\n';
	join[position] = '\0';
	free(line);
	update_line((char *)buffer);
	return (join);
}

void	update_line(char *buffer)
{
	size_t	position;
	size_t	current;
	size_t	newline;

	newline = has_newline(buffer);
	position = 0;
	current = newline;
	while (current < BUFFER_SIZE && newline != 0)
		buffer[position++] = buffer[current++];
	while (buffer[position])
		buffer[position++] = 0;
}

char	*handle_read_error(char *line)
{
	free(line);
	return (NULL);
}
