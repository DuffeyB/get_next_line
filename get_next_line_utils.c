/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bduffey <bduffey@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/14 14:01:43 by bduffey           #+#    #+#             */
/*   Updated: 2026/06/16 14:18:33 by bduffey          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen(char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*find_newline(char *stash)
{
	if (!stash)
		return (NULL);
	while (*stash)
	{
		if (*stash == '\n')
			return (stash);
		stash++;
	}
	return (NULL);
}

char	*append_stash(char *stash, char *buffer, ssize_t len)
{
	size_t	size;
	size_t	i;
	char	*new_stash;

	size = ft_strlen(stash) + len;
	new_stash = malloc(size + 1);
	if (!new_stash)
		return (free(stash), NULL);
	i = 0;
	while (stash && stash[i])
	{
		new_stash[i] = stash[i];
		i++;
	}
	free(stash);
	while (len-- > 0)
		new_stash[i++] = *buffer++;
	new_stash[i] = '\0';
	return (new_stash);
}

char	*extract_line(char *stash)
{
	char	*start;
	char	*end;
	char	*line;
	char	*temp;
	int		length;

	if (!stash || !*stash)
		return (NULL);
	end = find_newline(stash);
	start = stash;
	if (!end)
		length = ft_strlen(stash);
	else
		length = end - start + 1;
	line = malloc(sizeof(*line) * (length + 1));
	if (!line)
		return (NULL);
	temp = line;
	while (length--)
		*temp++ = *start++;
	*temp = '\0';
	return (line);
}

char	*update_stash(char *stash, char *end)
{
	char	*temp;
	char	*up_stash;
	size_t	length;

	if (!end || !end[1])
		return (free(stash), NULL);
	end += 1;
	length = ft_strlen(end);
	up_stash = malloc(sizeof(*up_stash) * (length + 1));
	if (!up_stash)
		return (free(stash), NULL);
	temp = up_stash;
	while (*end)
		*temp++ = *end++;
	*temp = '\0';
	free(stash);
	return (up_stash);
}
