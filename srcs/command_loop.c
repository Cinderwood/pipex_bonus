/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   command_loop.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wsunwoo <wsunwoo@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 20:18:55 by wsunwoo           #+#    #+#             */
/*   Updated: 2025/03/08 20:49:27 by wsunwoo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	command_loop(int argc, char **argv, pid_t *waitlist)
{
	int	read_pipe;

	read_pipe = command_loop_head(argv, waitlist);
	read_pipe = command_loop_body(argv, waitlist, read_pipe);
	command_loop_tail(argv, waitlist, read_pipe);
}

int	command_loop_head(char **argv, pid_t *waitlist)
{
	__attribute__((cleanup(free_cmd))) t_cmd	*cmd;

	cmd = create_cmd();
	cmd->command = ft_split(argv[2 + is_heredoc(argv[1])], ' ');
	cmd->input = get_infile_fd(argv);
	safe_pipe(cmd->pipe_fd);
	cmd->output = cmd->pipe_fd[1];
	waitlist[0] = safe_fork();
	if (waitlist[0] == 0)
	{
		safe_dup2(cmd->input, STDIN_FILENO);
		safe_close(cmd->input);
		safe_dup2(cmd->output, STDOUT_FILENO);
		safe_close(cmd->output);
		execve(cmd->command[0], cmd->command, NULL);
		cp_perror("execve failed: %s\n", strerror(errno));
	}
	else if (waitlist[0] > 0)
	{
		safe_close(cmd->input);
		safe_close(cmd->output);
		return (cmd->pipe_fd[0]);
	}
}

int	command_loop_body(char **argv, pid_t *waitlist, int read_pipe)
{
	__attribute__((cleanup(free_cmd))) t_cmd	*cmd;
	size_t										index;

	cmd = NULL;
	index = 3 + is_heredoc(argv[1]);
	while (index < ft_slist_len(argv) - 2)
	{
		cmd = create_cmd();
		cmd->command = ft_split(argv[index], ' ');
		cmd->input = read_pipe;
		safe_pipe(cmd->pipe_fd);
		cmd->output = cmd->pipe_fd[1];
		waitlist[index - 2 - is_heredoc(argv[1])] = safe_fork();
		if (waitlist[index - 2 - is_heredoc(argv[1])] == 0)
		{
			safe_dup2(cmd->input, STDIN_FILENO);
			safe_close(cmd->input);
			safe_dup2(cmd->output, STDOUT_FILENO);
			safe_close(cmd->output);
			execve(cmd->command[0], cmd->command, NULL);
			cp_perror("execve failed: %s\n", strerror(errno));
		}
		else if (waitlist[index - 2 - is_heredoc(argv[1])] > 0)
		{
			safe_close(cmd->input);
			safe_close(cmd->output);
			read_pipe = cmd->pipe_fd[0];
		}
		free_cmd(&cmd);
		index++;
	}
	return (read_pipe);
}

void	command_loop_tail(char **argv, pid_t *waitlist, int read_pipe)
{
	__attribute__((cleanup(free_cmd))) t_cmd	*cmd;

	cmd = create_cmd();
	cmd->command = ft_split(argv[ft_slist_len(argv) - 2], ' ');
	cmd->input = read_pipe;
	cmd->output = get_outfile_fd(argv);
	waitlist[ft_slist_len(argv) - 4 - is_heredoc(argv[1])] = safe_fork();
	if (waitlist[ft_slist_len(argv) - 4 - is_heredoc(argv[1])] == 0)
	{
		safe_dup2(cmd->input, STDIN_FILENO);
		safe_close(cmd->input);
		safe_dup2(cmd->output, STDOUT_FILENO);
		safe_close(cmd->output);
		execve(cmd->command[0], cmd->command, NULL);
		cp_perror("execve failed: %s\n", strerror(errno));
	}
	else if (waitlist[ft_slist_len(argv) - 4 - is_heredoc(argv[1])] > 0)
	{
		safe_close(cmd->input);
		safe_close(cmd->output);
	}
}
