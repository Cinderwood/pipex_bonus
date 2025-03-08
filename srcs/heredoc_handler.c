#include "pipex.h"

int	heredoc_handler(const char *delimiter)
{
	char	*line;
	int		pipe_fd[2];
	char	*delimiter_with_newline = ft_strjoin(delimiter, "\n");

	if (pipe(pipe_fd) == -1)
		cp_perror("heredoc pipe failed");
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
