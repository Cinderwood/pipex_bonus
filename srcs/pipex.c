/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wsunwoo <wsunwoo@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/13 20:57:29 by wsunwoo           #+#    #+#             */
/*   Updated: 2025/03/08 20:55:13 by wsunwoo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(int argc, char **argv, char **envp)
{
	__attribute__((cleanup(cp_destroy))) t_cp		*cp;
	__attribute__((cleanup(free_waitlist))) pid_t	*waitlist;

	cp = cp_init(PIPEX_PREFIX, B_RED, BI_CYAN);
	waitlist = create_waitlist(argc, argv);
	check_args(argc, argv);
	command_loop(argc, argv, waitlist);
	wait_waitlist(waitlist, argc - 3 - is_heredoc(argv[1]));
	return (0);
}

void	check_args(int argc, char **argv)
{
	if (ft_strcmp(BUILD_TYPE, FALLBACK) == 0)
		cp_perror("BUILD_TYPE not found");
	if (ft_strcmp(BUILD_TYPE, MANDATORY) == 0 && argc != 5)
		cp_perror("mandatory require 4 arguments");
}
