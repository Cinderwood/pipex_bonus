/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wsunwoo <wsunwoo@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/13 20:57:29 by wsunwoo           #+#    #+#             */
/*   Updated: 2025/03/10 01:53:05 by wsunwoo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(int argc, char **argv, char **envp)
{
	t_cp *cp			__attribute__((cleanup(cp_destroy)));
	pid_t *waitlist		__attribute__((cleanup(free_waitlist)));

	cp = cp_init(PIPEX_PREFIX, B_RED, BI_CYAN);
	check_args(argc);
	waitlist = create_waitlist(argc, argv);
	execute_all(argv, waitlist, envp);
	return (wait_waitlist(waitlist, argc - 3 - is_heredoc(argv[1])));
}

void	check_args(int argc)
{
	if (ft_strcmp(BUILD_TYPE, FALLBACK) == 0)
		exit(cp_perror("BUILD_TYPE not found"));
	if (ft_strcmp(BUILD_TYPE, MANDATORY) == 0 && argc != 5)
		exit(cp_perror("mandatory require 4 arguments"));
	if (ft_strcmp(BUILD_TYPE, BONUS) == 0 && argc < 5)
		exit(cp_perror("bonus require at least 4 arguments"));
}
