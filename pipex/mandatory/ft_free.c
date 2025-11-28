/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_free.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yookyeoc <yookyeoc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 00:23:08 by yookyeoc          #+#    #+#             */
/*   Updated: 2025/11/28 06:37:42 by yookyeoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

void	free_split(char **arr)
{
	int	i;

	if (!arr)
		return ;
	i = 0;
	while (arr[i])
	{
		free(arr[i]);
		i++;
	}
	free(arr);
}

void	pipex_free(t_pipex *p)
{
	if (!p)
		return ;
	if (p->cmd_args)
	{
		free_split(p->cmd_args);
		p->cmd_args = NULL;
	}
	if (p->cmd)
	{
		free(p->cmd);
		p->cmd = NULL;
	}
	if (p->cmd_paths)
	{
		free_split(p->cmd_paths);
		p->cmd_paths = NULL;
	}
	if (p->paths)
	{
		free(p->paths);
		p->paths = NULL;
	}
}

void	cleanup_all(t_pipex *px)
{
	if (!px)
		return ;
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
	if (px->infile >= 0)
	{
		close(px->infile);
		px->infile = -1;
	}
	if (px->outfile >= 0)
	{
		close(px->outfile);
		px->outfile = -1;
	}
	pipex_free(px);
}
