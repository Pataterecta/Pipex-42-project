/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yookyeoc <yookyeoc@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 00:22:54 by yookyeoc          #+#    #+#             */
/*   Updated: 2025/11/28 06:31:03 by yookyeoc         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

/* write, read, close, access, dup2, execve, fork, pipe */
# include <unistd.h>
/* malloc, free, exit */
# include <stdlib.h>
/* open */
# include <fcntl.h>
/* waitpid */
# include <sys/wait.h>
/* perror */
# include <stdio.h>
/* size_t */
# include <stddef.h>

/* error messages */
# define ERR_INFILE  "Infile"
# define ERR_OUTFILE "Outfile"
# define ERR_INPUT   "Invalid number of arguments.\n"
# define ERR_PIPE    "Pipe"
# define ERR_CMD     "Command not found\n"

typedef struct s_pipex
{
	pid_t	pid1;
	pid_t	pid2;
	int		tube[2];
	int		infile;
	int		outfile;
	char	*paths;
	char	**cmd_paths;
	char	**cmd_args;
	char	*cmd;
}	t_pipex;

/* main helpers */
void	copy_pipex(t_pipex *dst, t_pipex *src);
char	*get_cmd(char **paths, char *cmd);
char	*find_path(char **envp);
void	open_files(t_pipex *px, char **argv, int argc);
void	get_cmd_paths(t_pipex *px, char **envp);
void	close_pipes(t_pipex *px);
void	create_children(t_pipex *px, char **argv, char **envp);
int		wait_child(t_pipex *px);

/* childs.c */
void	first_child(t_pipex px, char **av, char **envp);
void	second_child(t_pipex px, char **av, char **envp);

/* free.c */
void	free_split(char **arr);
void	pipex_free(t_pipex *p);
void	cleanup_all(t_pipex *px);

/* error.c */
void	msg_error(t_pipex *px, char *err);
int		msg(char *err);

/* lib functions */
char	*ft_strjoin(char const *s1, char const *s2);
char	*ft_strdup(const char *s);
char	**ft_split(char const *s, char c);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
size_t	ft_strlen(const char *str);
size_t	ft_strlcpy(char *dst, const char *src, size_t siz);
void	ft_bzero(void *s, size_t n);
char	*ft_strchr(const char *s, int c);

#endif
