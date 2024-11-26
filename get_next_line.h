#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# ifndef BUFFER_SIZE
# define BUFFER_SIZE
# endif

# include <fcntl.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_list
{
	char			*content;
	struct s_list	*next;
}				t_list;

int		get_nline(t_list *list);
t_list	*ft_getlastnode(t_list *list);
char	*get_line(t_list *list);
void	copy_str(t_list *list, char *str);
int		ft_lenton(t_list *list);
void	ft_prepare(t_list **list);
char	*ft_get_next_line(int fd);
void	ft_free(t_list **list, t_list *clean_node, char *buf);
void	create_list(t_list **list, int fd);

#endif