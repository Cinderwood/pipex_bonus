/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wsunwoo <wsunwoo@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/13 20:57:29 by wsunwoo           #+#    #+#             */
/*   Updated: 2025/02/21 00:17:03 by wsunwoo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	main(__attribute_maybe_unused__ int argc, __attribute_maybe_unused__ char **argv, __attribute_maybe_unused__ char **envp)
{
// 	int		fd[2];
// 	bool	heredoc;

// 	check_args(argc, argv, &heredoc);
// 	if (heredoc == true)
// 		fd[0] = heredoc_handler();
// 	else
// 		fd[0] = open(argv[1], O_RDONLY);
// 	return (0);
}

// void	check_args(int argc, char **argv, bool *heredoc)
// {
// 	if (ft_strcmp(BUILD_TYPE, FALLBACK) == 0)
// 		error("BUILD_TYPE not found");
// 	if (ft_strcmp(BUILD_TYPE, MANDATORY) == 0 && argc != 5)
// 		error("mandatory require 4 arguments");
// 	if (ft_strcmp(argv[1], HEREDOC) == 0)
// 		*heredoc = true;
// 	else
// 		*heredoc = false;
// }

// void	error(char *error_message)
// {
// 	ft_fprintf(STDERR_FILENO, ERR "%s\n", error_message);
// 	exit(EXIT_FAILURE);
// }