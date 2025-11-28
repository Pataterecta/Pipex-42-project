/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_sub.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yookyeoc <yookyeoc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 00:29:30 by yookyeoc          #+#    #+#             */
/*   Updated: 2025/11/28 06:35:04 by yookyeoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

char	*find_path(char **envp)
{
	if (!envp)
		return (NULL);
	while (*envp && ft_strncmp("PATH=", *envp, 5))
		envp++;
	if (!*envp)
		return (NULL);
	return (*envp + 5);
}

void	get_cmd_paths(t_pipex *px, char **envp)
{
	char	*env_path;

	env_path = find_path(envp);
	if (!env_path)
		msg_error(px, "PATH not found");
	px->paths = ft_strdup(env_path);
	if (!px->paths)
		msg_error(px, "malloc error on PATH copy");
	px->cmd_paths = ft_split(px->paths, ':');
	if (!px->cmd_paths)
		msg_error(px, "malloc error on PATH split");
}

void	open_files(t_pipex *px, char **argv, int argc)
{
	px->infile = open(argv[1], O_RDONLY);
	if (px->infile < 0)
		perror(ERR_INFILE);
	px->outfile = open(argv[argc - 1],
			O_TRUNC | O_CREAT | O_WRONLY, 0644);
	if (px->outfile < 0)
		perror(ERR_OUTFILE);
}

void	close_pipes(t_pipex *px)
{
	if (px->tube[0] >= 0)
	{
		close(px->tube[0]);
		px->tube[0] = -1;
	}
	if (px->tube[1] >= 0)
	{	
		close(px->tube[1]);
		px->tube[1] = -1;
	}
}
