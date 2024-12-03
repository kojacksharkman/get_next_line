/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.h                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoel-mos <hoel-mos <marvin@42.fr>>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/01 15:20:54 by hoel-mos          #+#    #+#             */
/*   Updated: 2024/12/01 15:21:43 by hoel-mos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_BONUS_H
# define GET_NEXT_LINE_BONUS_H

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1024
# endif

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <stdio.h>

typedef struct s_list
{
	char			*content;
	struct s_list	*next;
}					t_list;

// main function
char	*get_next_line_bonus(int fd);

// utils
t_list	*get_last_node(t_list *lst);
int		get_n(t_list *lst);
int		len_to_n(t_list *lst);
void	copy_str(t_list *lst, char *buf);
void	ft_free(t_list *node, char *buf, t_list **lst);

#endif
