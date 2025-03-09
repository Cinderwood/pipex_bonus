/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wait.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wsunwoo <wsunwoo@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 20:14:42 by wsunwoo           #+#    #+#             */
/*   Updated: 2025/03/10 02:01:32 by wsunwoo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

pid_t	*create_waitlist(int argc, char **argv)
{
	pid_t	*waitlist;

	if (is_heredoc(argv[1]))
		waitlist = (pid_t *)ft_calloc(sizeof(pid_t), argc - 4);
	else
		waitlist = (pid_t *)ft_calloc(sizeof(pid_t), argc - 3);
	if (waitlist == NULL)
		exit(cp_perror("malloc failed\n"));
	return (waitlist);
}

int	wait_waitlist(pid_t *waitlist, size_t list_size)
{
	size_t	index;
	int		status;

	index = 0;
	while (index < list_size)
	{
		if (waitpid(waitlist[index], &status, 0) == -1)
			exit(cp_perror("waitpid failed: %s\n", strerror(errno)));
		index++;
	}
	if (WIFEXITED(status) > 0)
		return (WEXITSTATUS(status));
	else
		return (1);
}

void	free_waitlist(pid_t **waitlist)
{
	free(*waitlist);
	*waitlist = NULL;
}
