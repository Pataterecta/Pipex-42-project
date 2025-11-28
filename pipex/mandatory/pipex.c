/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yookyeoc <yookyeoc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 00:23:11 by yookyeoc          #+#    #+#             */
/*   Updated: 2025/11/28 06:30:47 by yookyeoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

void	create_children(t_pipex *px, char **argv, char **envp)
{
	px->pid1 = fork();
	if (px->pid1 < 0)
		msg_error(px, "fork error");
	if (px->pid1 == 0)
		first_child(*px, argv, envp);
	px->pid2 = fork();
	if (px->pid2 < 0)
		msg_error(px, "fork error");
	if (px->pid2 == 0)
		second_child(*px, argv, envp);
}

int	wait_child(t_pipex *px)
{
	int	status;

	if (waitpid(px->pid2, &status, 0) == -1)
		return (1);
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (1);
}

int	main(int argc, char **argv, char **envp)
{
	t_pipex	px;
	int		exit_code;

	ft_bzero(&px, sizeof(t_pipex));
	if (argc != 5)
		return (msg(ERR_INPUT));
	open_files(&px, argv, argc);
	if (pipe(px.tube) < 0)
		msg_error(&px, ERR_PIPE);
	get_cmd_paths(&px, envp);
	create_children(&px, argv, envp);
	close_pipes(&px);
	waitpid(px.pid1, NULL, 0);
	exit_code = wait_child(&px);
	cleanup_all(&px);
	return (exit_code);
}
