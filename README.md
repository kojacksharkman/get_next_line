# get_next_line

A buffered line reader in C for the 42 curriculum. A single read can contain half a line or several lines. The reader keeps leftover bytes for the next call and returns the final line even without a trailing newline.

```c
char *line;
while ((line = get_next_line(fd)) != NULL) {
    fputs(line, stdout);
    free(line);
}
```

Include `get_next_line.h`, `stdio.h` and `stdlib.h`. Compile your program with `get_next_line.c get_next_line_utils.c -D BUFFER_SIZE=42`. The caller owns each returned string and closes the descriptor. A newline is included when present. End of file and errors both return `NULL`.

## Interleaved files

Use `get_next_line_bonus` with the bonus header and two bonus source files for separate buffers indexed by descriptor (0–1023). Run `sh tests/check.sh` to compare output byte for byte at buffer sizes 1, 7 and 1024. The tests cover empty input, blank lines, a missing final newline and alternating calls on two descriptors.
