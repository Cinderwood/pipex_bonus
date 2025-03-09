/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   path.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wsunwoo <wsunwoo@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/08 21:39:56 by wsunwoo           #+#    #+#             */
/*   Updated: 2025/03/10 01:40:50 by wsunwoo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	**create_args(char *command_str, char **envp)
{
	char										**args;
	char										*path;
	char **path_list	__attribute__((cleanup	(free_pathlist)));

	path_list = get_path_list(envp);
	args = ft_split(command_str, ' ');
	if (args == NULL)
		exit(cp_perror("malloc failed\n"));
	path = search_valid_path(args[0], path_list);
	free(args[0]);
	args[0] = path;
	return (args);
}

char	*search_valid_path(char *basepath, char **path_list)
{
	char	*test_path;
	size_t	index;

	index = 0;
	while (path_list[index] != NULL)
	{
		test_path = ft_strjoin3(path_list[index], "/", basepath);
		if (test_path == NULL)
			exit(cp_perror("malloc failed"));
		if (access(test_path, X_OK) == 0)
			return (test_path);
		free(test_path);
		index++;
	}
	exit(cp_perror("command not found: %s\n", basepath));
}

char	**get_path_list(char **envp)
{
	char	**path_list;
	size_t	index;

	index = 0;
	while (envp[index] != NULL)
	{
		if (ft_strncmp(envp[index], "PATH=", 5) == 0)
			break ;
		index++;
	}
	path_list = ft_split(envp[index] + ft_strlen("PATH="), ':');
	ft_slist_prepend_wrapper(&path_list, ft_strdup(""));
	if (path_list == NULL)
		exit(cp_perror("malloc failed\n"));
	return (path_list);
}

void	free_pathlist(char ***path_list)
{
	ft_free_slist(*path_list);
	*path_list = NULL;
}
