/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_childs.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yookyeoc <yookyeoc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 00:23:02 by yookyeoc          #+#    #+#             */
/*   Updated: 2025/11/27 20:45:21 by yookyeoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

static void	setup_fds(t_pipex *px, int is_first)
{
	if (is_first)
	{
		dup2(px->tube[1], STDOUT_FILENO);
		dup2(px->infile, STDIN_FILENO);
		close(px->tube[0]);
		close(px->tube[1]);
		if (px->infile >= 0)
			close(px->infile);
		if (px->outfile >= 0)
			close(px->outfile);
	}
	else
	{
		dup2(px->tube[0], STDIN_FILENO);
		dup2(px->outfile, STDOUT_FILENO);
		close(px->tube[1]);
		close(px->tube[0]);
		if (px->infile >= 0)
			close(px->infile);
		if (px->outfile >= 0)
			close(px->outfile);
	}
}

static void	child_error(t_pipex *parent, t_pipex *px)
{
	pipex_free(px);
	pipex_free(parent);
	msg(ERR_CMD);
	exit(127);
}

static void	run_child(t_pipex *parent, t_pipex *px, char *arg, char **envp)
{
	if (!arg || !arg[0])
		child_error(parent, px);
	px->cmd_args = ft_split(arg, ' ');
	if (!px->cmd_args || !px->cmd_args[0])
		child_error(parent, px);
	if (ft_strchr(px->cmd_args[0], '/'))
	{
		px->cmd = ft_strdup(px->cmd_args[0]);
		if (!px->cmd || access(px->cmd, X_OK) == -1)
			child_error(parent, px);
	}
	else
	{
		px->cmd = get_cmd(px->cmd_paths, px->cmd_args[0]);
		if (!px->cmd)
			child_error(parent, px);
	}
	execve(px->cmd, px->cmd_args, envp);
	pipex_free(px);
	pipex_free(parent);
	perror("execve");
	exit(1);
}

void	first_child(t_pipex parent, char **av, char **envp)
{
	t_pipex	px;

	copy_pipex(&px, &parent);
	px.cmd = NULL;
	px.cmd_args = NULL;
	if (px.infile < 0)
	{
		close(px.tube[0]);
		close(px.tube[1]);
		pipex_free(&px);
		pipex_free(&parent);
		exit(1);
	}
	setup_fds(&px, 1);
	run_child(&parent, &px, av[2], envp);
}

void	second_child(t_pipex parent, char **av, char **envp)
{
	t_pipex	px;

	copy_pipex(&px, &parent);
	px.cmd = NULL;
	px.cmd_args = NULL;
	if (px.outfile < 0)
	{
		if (px.tube[0] >= 0)
			close(px.tube[0]);
		if (px.tube[1] >= 0)
			close(px.tube[1]);
		if (px.infile >= 0)
			close(px.infile);
		pipex_free(&px);
		pipex_free(&parent);
		exit(1);
	}
	setup_fds(&px, 0);
	run_child(&parent, &px, av[3], envp);
}
