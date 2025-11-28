/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex_copy.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yookyeoc <yookyeoc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 17:58:34 by yookyeoc          #+#    #+#             */
/*   Updated: 2025/11/27 17:58:35 by yookyeoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

static void	copy_cmd_paths(t_pipex *dst, t_pipex *src)
{
	int	i;
	int	count;

	if (!src->cmd_paths)
		return ;
	count = 0;
	while (src->cmd_paths[count])
		count++;
	dst->cmd_paths = (char **)malloc(sizeof(char *) * (count + 1));
	if (!dst->cmd_paths)
		return ;
	i = 0;
	while (i < count)
	{
		dst->cmd_paths[i] = ft_strdup(src->cmd_paths[i]);
		if (!dst->cmd_paths[i])
			return ;
		i++;
	}
	dst->cmd_paths[count] = NULL;
}

void	copy_pipex(t_pipex *dst, t_pipex *src)
{
	ft_bzero(dst, sizeof(t_pipex));
	dst->infile = src->infile;
	dst->outfile = src->outfile;
	dst->tube[0] = src->tube[0];
	dst->tube[1] = src->tube[1];
	if (src->paths)
		dst->paths = ft_strdup(src->paths);
	copy_cmd_paths(dst, src);
}
