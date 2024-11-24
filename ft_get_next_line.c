#include "get_next_line.h"


char    make_str(t_list **lst)
{
    char    *str_buff;
    int     str_len;

    if (lst == NULL)
        return (NULL);
    str_len = get_len(lst); /////////////////////////
    str_buff = malloc(str_len + 1);
    if (!str_buff)
        return (NULL);

    copy_str(lst, str_buff); ///////////////////////////////
    return (str_buff);
}


void    append(t_list **lst, char *buf)
{
    t_list  *new_node;
    t_list  *last_node;

    last_node = ft_get_last(*lst); // serching for the last node in the list //////////////////
    new_node = malloc(sizeof(t_list));
    if(new_node == NULL)
        return (NULL);
    if(last_node == NULL)
        *lst = new_node;
    else
        last_node->next = new_node;
    last_node->buff = buf;
    last_node->next = NULL;
}

void    get_list(t_list **lst, int fd)
{
    int     read_index;
    char    *buff;

    while(!check_n(*lst)) ///////////////////////////////////
    {
        buff = malloc(BUFF_SIZE + 1);
        if(!buff)
            return (NULL);
        read_index = read(fd, &buff, BUFF_SIZE);
        if(!read_index)
        {
            free(buff);
            return ;
        }
        buff[read_index] = '\0';
        append(&lst, buff);
    }
}


char    *get_next_line(int fd)
{
    static  t_list  *lst;
    char    *nline;

    if (fd < 0 || BUFF_SIZE <= 0 || read(fd, &nline, 0) < 0)
    {
        return (NULL);
    }

    //creating a linked list holding parts of the line
    get_list(&lst, fd);
    if(!lst) //checking if something wrongs happend during creating the list
        return (NULL);// if so we stop and return NULL
    nline = make_str(&lst);

}