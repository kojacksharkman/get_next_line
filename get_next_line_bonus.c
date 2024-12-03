/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hoel-mos <hoel-mos <marvin@42.fr>>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/01 15:10:05 by hoel-mos          #+#    #+#             */
/*   Updated: 2024/12/01 15:24:45 by hoel-mos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "get_next_line_bonus.h"
#include <stdlib.h>
#include <stdio.h>

static void	ft_prepare(t_list **lst)
{
	t_list	*last_node;
	t_list	*node;
	char	*buf;
	int		i;
	int		u;

	buf = malloc(BUFFER_SIZE + 1);
	node = malloc(sizeof(t_list));
	if (!buf || !node)
		return ;
	last_node = get_last_node(*lst);
	u = 0;
	while (last_node->content[u] != '\0' && last_node->content[u] != '\n')
		u++;
	i = 0;
	while (last_node->content[u] != '\0' && last_node->content[++u])
	{
		buf[i++] = last_node->content[u];
	}
	buf[i] = '\0';
	node->content = buf;
	node->next = NULL;
	ft_free(node, buf, lst);
}

static char	*get_line(t_list *lst)
{
	char	*buf;
	int		length_to_n;

	length_to_n = len_to_n(lst);
	buf = malloc(length_to_n + 1);
	if (!buf)
		return (NULL);
	copy_str(lst, buf);
	return (buf);
}

static void	ft_link(t_list **lst, char *buf, int fd)
{
	t_list	*last_node;
	t_list	*new_node;

	last_node = get_last_node(lst[fd]);
	new_node = malloc(sizeof(t_list));
	if(!new_node)
		return ;
	if (!last_node)
		lst[fd] = new_node;
	else
		last_node->next = new_node;
	new_node->content = buf;
	new_node->next = NULL;
}

static void	ft_creat(t_list **lst, int fd)
{
	char	*buf;
	int		nbytes;

	while (!get_n(lst[fd]))
	{
		buf = malloc(BUFFER_SIZE + 1);
		if (!buf)
			return ;
		nbytes = read(fd, buf, BUFFER_SIZE);
		if (nbytes < 0)
		{
			free(buf);
			return ;
		}
		buf[nbytes] = '\0';
		ft_link(lst, buf, fd);
	}
}

char	*get_next_line_bonus(int fd)
{
	static t_list	*lst[1024];
	char			*buf;

	if ((fd < 0) || fd > 1024 || BUFFER_SIZE <= 0 || read(fd, &buf, 0) < 0)
		return (NULL);
	ft_creat(lst, fd);
	if (lst[fd] == NULL)
		return (NULL);
	buf = get_line(lst[fd]);
	ft_prepare(&lst[fd]);
	return (buf);
}

#include <stdio.h>
int main()
{
	int fd = open("OOO.txt", O_RDWR | O_CREAT);
	int fd1 = open("OO1.txt", O_RDWR | O_CREAT);
	int fd2 = open("OO2.txt", O_RDWR | O_CREAT);
	int len = 1;
	char	*o;
	char *d;
	char *f;

	printf("------------file 1-----------\n");
	while(((o = get_next_line_bonus(fd)) != NULL))
	{
		printf("%d -> %s\n", len++, o);
	}
	len = 1;
	printf("---------------file2----------\n");
	while(((d = get_next_line_bonus(fd1)) != NULL))
	{
		printf("%d -> %s\n", len++, d);
	}
	printf("------------file3-------------\n");
	len = 1;
	while(((f = get_next_line_bonus(fd2)) != NULL))
	{
		printf("%d -> %s\n", len++, f);
	}
	close(fd);
	close(fd1);
	close(fd2);
}

