/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_handler.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wsunwoo <wsunwoo@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 21:08:47 by wsunwoo           #+#    #+#             */
/*   Updated: 2025/03/08 21:12:33 by wsunwoo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	heredoc_handler(const char *delimiter)
{
	char	*line;
	int		pipe_fd[2];
	char	*delimiter_with_newline;

	safe_pipe(pipe_fd);
	delimiter_with_newline = ft_strjoin(delimiter, "\n");
	while (true)
	{
		ft_fprintf(STDOUT_FILENO, "> ");
		line = get_next_line(STDIN_FILENO);
		if (ft_strcmp(line, delimiter_with_newline) == 0)
		{
			free(delimiter_with_newline);
			free(line);
			break ;
		}
		safe_write(pipe_fd[1], line, ft_strlen(line));
		free(line);
	}
	safe_close(pipe_fd[1]);
	return (pipe_fd[0]);
}
