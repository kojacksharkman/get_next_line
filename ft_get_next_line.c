#include "get_next_line.h"


void	ft_prepare(t_list **list)
{
	t_list	*last_node;
	t_list	*clean_node;
	int		i;
	int		k;
	char	*buf;

	buf = malloc(BUFFER_SIZE + 1);
	clean_node = malloc(sizeof(t_list));
	if (NULL == buf || NULL == clean_node)
		return ;
	last_node = ft_getlastnode(*list);
	i = 0;
	k = 0;
	while (last_node->content[i] && last_node->content[i] != '\n')
		++i;
	while (last_node->content[i] && last_node->content[++i])
		buf[k++] = last_node->content[i];
	buf[k] = '\0';
	clean_node->content = buf;
	clean_node->next = NULL;
	ft_free(list, clean_node, buf);
}

char	*get_line(t_list *list)
{
	int		str_len;
	char	*str;

	if (NULL == list) // this guard is good but not mandatory
		return (NULL);
	str_len = ft_lenton(list);
	str = malloc(str_len + 1);
	if (NULL == str)
		return (NULL);
	copy_str(list, str);
	return (str);
}

void	ft_linke(t_list **list, char *buf)
{
	t_list	*new_node;
	t_list	*last_node;

	last_node = ft_getlastnode(*list);
	new_node = malloc(sizeof(t_list));
	if (NULL == new_node)
		return ;
	if (NULL == last_node)
		*list = new_node;
	else
		last_node->next = new_node;
	new_node->content = buf;
	new_node->next = NULL;
}

void	create_list(t_list **list, int fd)
{
	int		char_index;	
	char	*buf;

	while (!get_nline(*list))
	{
		buf = malloc((BUFFER_SIZE) + 1);
		if (NULL == buf)
			return ;
		char_index = read(fd, buf, BUFFER_SIZE);
		if (!char_index)
		{
			free(buf);
			return ;
		}
		buf[char_index] = '\0';
		ft_linke(list, buf);
	}
}

char	*ft_get_next_line(int fd)
{
	static t_list	*list = NULL;
	char			*next_line;

	if ((fd < 0) || (BUFFER_SIZE <= 0) || (read(fd, &next_line, 0) < 0))
		return (NULL);
	create_list(&list, fd);
	if (list == NULL)
		return (NULL);
	next_line = get_line(list);
	ft_prepare(&list);
	return (next_line);
}
#include <stdio.h>
int main()
{
	char *line;
	int	lines = 1;
	int fd = open("OOO.txt", O_RDWR | O_CREAT);
	while((line = ft_get_next_line(fd)))
	{
		printf("%d -> %s\n", lines++, line);
	}
}
