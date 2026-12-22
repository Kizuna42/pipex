/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kizuna <kizuna@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/04 16:25:16 by kizuna            #+#    #+#             */
/*   Updated: 2026/11/12 12:00:00 by kizuna           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

static int	free_split(char **arr, int result)
{
	int	i;

	i = 0;
	while (arr && arr[i])
		free(arr[i++]);
	free(arr);
	return (result);
}

static int	try_command(char *dir, char **cmd, char **envp)
{
	char	*prefix;
	char	*path;
	int		failure;

	prefix = ft_strjoin(dir, "/");
	if (!prefix)
		return (ENOMEM);
	path = ft_strjoin(prefix, cmd[0]);
	free(prefix);
	if (!path)
		return (ENOMEM);
	execve(path, cmd, envp);
	failure = errno;
	if (failure == EACCES && is_directory(path))
		failure = ENOENT;
	free(path);
	return (failure);
}

static int	search(char **cmd, char **envp)
{
	char	**paths;
	int		failure;
	int		result;
	int		i;

	i = 0;
	while (envp && envp[i] && ft_strncmp(envp[i], "PATH=", 5))
		i++;
	if (!envp || !envp[i])
		return (ENOENT);
	paths = ft_split(envp[i] + 5, ':');
	if (!paths)
		return (ENOMEM);
	result = ENOENT;
	i = -1;
	while (paths[++i])
	{
		failure = try_command(paths[i], cmd, envp);
		if (failure == ENOENT || failure == ENOTDIR)
			continue ;
		result = failure;
		if (failure != EACCES && failure != EISDIR)
			break ;
	}
	return (free_split(paths, result));
}

void	error(void)
{
	perror("pipex");
	exit(EXIT_FAILURE);
}

void	execute(char *argv, char **envp)
{
	char	**cmd;
	int		i;

	i = -1;
	while (argv[++i])
		if (argv[i] == '\t')
			argv[i] = ' ';
	cmd = ft_split(argv, ' ');
	if (!cmd)
		error();
	errno = ENOENT;
	if (cmd[0] && ft_strchr(cmd[0], '/'))
		execve(cmd[0], cmd, envp);
	else if (cmd[0])
		errno = search(cmd, envp);
	i = 126;
	if (errno == ENOENT || errno == ENOTDIR)
		i = 127;
	if (cmd[0])
		perror(cmd[0]);
	else
		ft_putstr_fd("pipex: empty command\n", 2);
	exit(free_split(cmd, i));
}
