/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   file_handler.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wsunwoo <wsunwoo@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/21 00:57:54 by wsunwoo           #+#    #+#             */
/*   Updated: 2025/03/10 03:44:00 by wsunwoo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	get_infile_fd(char **argv)
{
	int			infile_fd;
	const char	*filename = argv[1];
	const char	*delimiter = argv[2];

	if (is_heredoc(argv[1]))
		infile_fd = heredoc_handler(delimiter);
	else
		infile_fd = safe_open(filename, O_RDONLY);
	return (infile_fd);
}

int	get_outfile_fd(char **argv)
{
	int				outfile_fd;
	const size_t	index_last = ft_slist_len(argv);
	const char		*filename = argv[index_last - 1];

	if (is_heredoc(argv[1]))
		outfile_fd = safe_open(filename, O_WRONLY | O_CREAT | O_APPEND);
	else
		outfile_fd = safe_open(filename, O_WRONLY | O_CREAT | O_TRUNC);
	return (outfile_fd);
}

bool	is_heredoc(char *infile)
{
	return (ft_strcmp(BUILD_TYPE, BONUS) == 0 && strcmp(infile, HEREDOC) == 0);
}
