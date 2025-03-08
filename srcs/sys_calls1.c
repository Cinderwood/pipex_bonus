/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sys_calls1.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wsunwoo <wsunwoo@student.42gyeongsan.kr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/26 23:55:44 by wsunwoo           #+#    #+#             */
/*   Updated: 2025/03/08 18:28:51 by wsunwoo          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	safe_open(const char *pathname, int flags)
{
	int fd;

	fd = open(pathname, flags);
	if (fd == -1)
		cp_perror("unable to open file \"%s\"\n", pathname, 0644);
	return (fd);
}

void	safe_close(int fd)
{
	if (close(fd) == -1)
		cp_perror("unable to close fd \"%d\"\n", fd);
}

ssize_t	safe_read(int fd, char *buff, size_t n_bytes)
{
	ssize_t	return_value;

	return_value = read(fd, buff, n_bytes);
	if (return_value == -1)
		cp_perror("unable to read %lu bytes from \"%d\"\n", n_bytes, fd);
	return (return_value);
}

ssize_t	safe_write(int fd, char *buff, size_t n_bytes)
{
	ssize_t	return_value;

	return_value = write(fd, buff, n_bytes);
	if (return_value != n_bytes)
		cp_perror("unable to write %lu bytes to \"%d\"\n", n_bytes, fd);
	return (return_value);
}
