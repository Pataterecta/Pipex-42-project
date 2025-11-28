/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_error.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yookyeoc <yookyeoc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 00:23:05 by yookyeoc          #+#    #+#             */
/*   Updated: 2025/11/28 06:51:32 by yookyeoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/pipex.h"

int	msg(char *err)
{
	if (!err)
		return (1);
	write(2, err, ft_strlen(err));
	if (err[ft_strlen(err) - 1] != '\n')
		write(2, "\n", 1);
	return (1);
}

void	msg_error(t_pipex *px, char *err)
{
	cleanup_all(px);
	if (err)
		perror(err);
	else
		perror("Error");
	exit(EXIT_FAILURE);
}
