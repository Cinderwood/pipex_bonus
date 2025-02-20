#include "pipex.h"

// int	heredoc_handler(void)
// {
// 	int		fd[2];
// 	pid_t	pid;

// 	if (pipe(fd) == -1)
// 		error("pipe failed");
// 	pid = fork();
// 	if (pid == -1)
// 		error("fork failed");
// 	if (pid == 0)
// 		heredoc_child(fd);
// 	else if (pid > 0)
// 	{
// 		ft_fprintf(STDOUT_FILENO, "parent\n");
// 	}
// }

// void	heredoc_child(int fd[2])
// {
// 	char	c;
// 	char	*line;
// 	ssize_t	bytes_read;
// 	// close(fd[0]);
// 	// close(fd[1]);
// 	line = ft_strdup("");
// 	if (line == NULL)
// 		error("malloc failed");
// 	while (true)
// 	{
// 		bytes_read = read(STDIN_FILENO, &c, 1);
// 		if (bytes_read == -1)
// 			error("read failed");
// 		else if (bytes_read == 0)
// 			continue ;
// 		else if (bytes_read == 1)
// 			ft_str_append(&line, &c);
// 		if (line == NULL)
// 			error("str_append failed");
// 	}

// }

// void	heredoc_parent(int fd[2])
// {
// 	close(fd[0]);
// 	close(fd[1]);
// }