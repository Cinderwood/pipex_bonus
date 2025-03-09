/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sys_calls2.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wsunwoo <wsunwoo@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 17:44:25 by wsunwoo           #+#    #+#             */
/*   Updated: 2025/03/10 01:42:52 by wsunwoo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	safe_pipe(int fd[2])
{
	if (pipe(fd) == -1)
		exit(cp_perror("pipe failed\n"));
}

pid_t	safe_fork(void)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
		exit(cp_perror("fork failed\n"));
	return (pid);
}

void	safe_dup2(int fd1, int fd2)
{
	if (dup2(fd1, fd2) == -1)
		exit(cp_perror("dup2 failed\n"));
}
