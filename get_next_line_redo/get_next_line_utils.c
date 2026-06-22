/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bduffey <bduffey@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/22 15:52:55 by bduffey           #+#    #+#             */
/*   Updated: 2026/06/22 17:51:18 by bduffey          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	safelen(char  *string)
{
	size_t	size;

	size = 0;
	if (!string)
		return (0);
	while (*string)
		size++;
	return (size);
}

size_t	has_newline(char *line)
{
	size_t	location;

	location = 0;
	while (line[location])
	{
		if (line[location] == '\n')
			return (location);
		location++;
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
		join = malloc(sizeof(char) * (safelen(line) + size + 1));
	else
		join = malloc(sizeof(char) * (safelen(line) + safelen(buffer) + 1));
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
	current = 0;
	while (current < BUFFER_SIZE && newline != 0)
		buffer[position++] = buffer[current++];
	buffer[position] = '\0';
	while (buffer[position])
		buffer[position++] = 0;
}