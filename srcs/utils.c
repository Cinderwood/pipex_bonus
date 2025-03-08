/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wsunwoo <wsunwoo@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/21 00:56:52 by wsunwoo           #+#    #+#             */
/*   Updated: 2025/03/08 20:50:09 by wsunwoo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

t_cmd	*create_cmd(void)
{
	t_cmd *cmd;

	cmd = (t_cmd *)ft_calloc(sizeof(t_cmd), 1);
	if (cmd == NULL)
		cp_perror("malloc failed\n");
	return (cmd);
}

void	free_cmd(t_cmd **cmd)
{
	if (*cmd != NULL)
	{
		ft_free_slist((*cmd)->command);
		free(*cmd);
		*cmd = NULL;
	}
}
