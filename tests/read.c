#ifdef BONUS
# include "get_next_line_bonus.h"
# define next_line get_next_line_bonus
#else
# include "get_next_line.h"
# define next_line get_next_line
#endif
#include <assert.h>
#include <string.h>
#include <stdio.h>

int main(int argc, char **argv)
{
    alarm(5);
    assert(next_line(-1) == NULL);
    int fd = open(argv[1], O_RDONLY);
    assert(fd >= 0);
#ifdef BONUS
    int other = open(argv[1], O_RDONLY);
    assert(other >= 0);
#endif
    char *line;
    while ((line = next_line(fd))) {
#ifdef BONUS
        char *copy = next_line(other);
        assert(copy && !strcmp(copy, line));
        free(copy);
#endif
        fputs(line, stdout);
        free(line);
    }
    close(fd);
#ifdef BONUS
    assert(!next_line(other));
    close(other);
#endif
    return argc != 2;
}
