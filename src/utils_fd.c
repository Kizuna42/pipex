/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_fd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 12:00:00 by kizuna            #+#    #+#             */
/*   Updated: 2026/12/22 12:00:00 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

/* 0〜2 番が閉じたまま起動されると pipe/open がその番号を返すため、先に埋める */
int	reserve_stdio(void)
{
	int	fd;

	fd = 0;
	while (fd <= STDERR_FILENO)
	{
		fd = open("/dev/null", O_RDWR);
		if (fd == -1)
			return (-1);
	}
	close(fd);
	return (0);
}

int	is_directory(char *path)
{
	int	fd;

	fd = open(path, O_RDONLY | O_DIRECTORY);
	if (fd == -1)
		return (0);
	close(fd);
	return (1);
}
