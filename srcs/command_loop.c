/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_loop.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wsunwoo <wsunwoo@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 20:18:55 by wsunwoo           #+#    #+#             */
/*   Updated: 2025/05/12 12:52:05 by wsunwoo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static void	execve_wrapper(t_cmd cmd, char **envp) __attribute__((noreturn));

void	execute_all(char **argv, pid_t *waitlist, \
char **envp)
{
	int	read_pipe;

	read_pipe = execute_head(argv, waitlist, envp);
	read_pipe = execute_body(argv, waitlist, read_pipe, envp);
	execute_tail(argv, waitlist, read_pipe, envp);
}

int	execute_head(char **argv, pid_t *waitlist, char **envp)
{
	t_cmd	cmd;
	int		pipe_fd[2];

	safe_pipe(pipe_fd);
	waitlist[0] = safe_fork();
	if (waitlist[0] == 0)
	{
		cmd.args = create_args(argv[2 + is_heredoc(argv[1])], envp);
		cmd.input = get_infile_fd(argv);
		cmd.output = pipe_fd[1];
		execve_wrapper(cmd, envp);
	}
	safe_close(pipe_fd[1]);
	return (pipe_fd[0]);
}

int	execute_body(char **argv, pid_t *waitlist, int read_pipe, char **envp)
{
	t_cmd	cmd;
	int		pipe_fd[2];
	size_t	argv_index;
	size_t	waitlist_index;

	argv_index = 3 + is_heredoc(argv[1]);
	waitlist_index = 1;
	while (argv_index < ft_slist_len(argv) - 2)
	{
		safe_pipe(pipe_fd);
		waitlist[waitlist_index] = safe_fork();
		if (waitlist[waitlist_index] == 0)
		{
			cmd.args = create_args(argv[argv_index], envp);
			cmd.input = read_pipe;
			cmd.output = pipe_fd[1];
			execve_wrapper(cmd, envp);
		}
		safe_close(pipe_fd[1]);
		safe_close(read_pipe);
		read_pipe = pipe_fd[0];
		argv_index++;
		waitlist_index++;
	}
	return (read_pipe);
}

void	execute_tail(char **argv, pid_t *waitlist, int read_pipe, char **envp)
{
	t_cmd	cmd;

	waitlist[ft_slist_len(argv) - 4 - is_heredoc(argv[1])] = safe_fork();
	if (waitlist[ft_slist_len(argv) - 4 - is_heredoc(argv[1])] == 0)
	{
		cmd.args = create_args(argv[ft_slist_len(argv) - 2], envp);
		cmd.input = read_pipe;
		cmd.output = get_outfile_fd(argv);
		execve_wrapper(cmd, envp);
	}
	safe_close(read_pipe);
}

static void	execve_wrapper(t_cmd cmd, char **envp)
{
	safe_dup2(cmd.input, STDIN_FILENO);
	safe_close(cmd.input);
	safe_dup2(cmd.output, STDOUT_FILENO);
	safe_close(cmd.output);
	execve(cmd.args[0], cmd.args, envp);
	exit(cp_perror("execve failed: %s\n", strerror(errno)));
}
