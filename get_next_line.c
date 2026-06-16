/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bduffey <bduffey@student.42lisboa.com>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/14 14:00:59 by bduffey           #+#    #+#             */
/*   Updated: 2026/06/16 14:26:07 by bduffey          ###   ########.fr       */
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
			return (free(buffer), free(stash), stash = NULL, stash);
		stash = append_stash(stash, buffer, bytes);
	}
	free(buffer);
	if (!stash || !*stash)
		return (free(stash), stash = NULL);
	line = extract_line(stash);
	if (line)
		stash = update_stash(stash, find_newline(stash));
	return (line);
}
/*
#include <stdio.h>
#include <string.h>
#include "get_next_line.h"

static int make_pipe_from_string(const char *str)
{
    int fd[2];

    if (pipe(fd) == -1)
    {
        perror("pipe");
        exit(1);
    }

    write(fd[1], str, strlen(str));
    close(fd[1]); // important: simulate EOF

    return fd[0];
}

static void run_test(const char *name, const char *input)
{
    int fd;
    char *line;
    int i = 0;

    printf("\n===== %s =====\n", name);

    fd = make_pipe_from_string(input);

    while ((line = get_next_line(fd)) != NULL)
    {
        printf("line %d: %s", i++, line);
        free(line);
    }

    close(fd);
}

int main(void)
{
    run_test("NORMAL LINES",
        "hello\nworld\nthis is gnl\n42\n");

    run_test("NO FINAL NEWLINE",
        "line1\nline2\nlast_line");

    run_test("EMPTY FILE",
        "");

    run_test("ONE LONG LINE",
        "AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAA\n");

    run_test("MULTIPLE SMALL LINES",
        "a\nb\nc\nd\ne\nf\ng\n");

    run_test("MIXED CONTENT",
        "abc\n\n\n123\nend\n");

    return 0;
}
*/