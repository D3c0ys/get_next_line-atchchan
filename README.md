*This project has been created as part of the 42 curriculum by atchchan.*

# get_next_line

## Description

`get_next_line` is a C function that reads from a file descriptor and returns
**one line per call**:

```c
char	*get_next_line(int fd);
```

- Each call returns the next line, **including** its terminating `\n`. The only
  exception is the last line of a file that does not end with `\n`.
- When there is nothing left to read, or an error occurs, it returns `NULL`.
- The returned line is allocated with `malloc`; the caller must `free` it.
- It works with any readable file descriptor: regular files, standard input,
  pipes.

The goal of the project is to learn how **static variables** work in C. Text
read past the end of the current line has to be kept somewhere until the next
call, and a `static` local variable keeps its value between calls without
using a global variable (globals are forbidden).

Only `read`, `malloc` and `free` are allowed, and `libft` may not be used, so
every helper function is in `get_next_line_utils.c`.

## Instructions

### Files

| File | Contents |
|---|---|
| `get_next_line.c` | `get_next_line` and its static helpers (`readtiln`, `extract`, `trim`) |
| `get_next_line_utils.c` | string helpers: `ft_strlen`, `ft_strchr`, `ft_strjoin`, `ft_substr`, `ft_strlcpy` |
| `get_next_line.h` | prototypes, includes, and the default `BUFFER_SIZE` |

### Compilation

The buffer size used for each `read()` is set at compile time:

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

`-D BUFFER_SIZE=n` is optional. Without it, the default from `get_next_line.h`
is used (`2`). Any value of 1 or more works, including very large ones such as
`10000000`. If `BUFFER_SIZE` is 0 or less, the function returns `NULL`.

### Usage example

```c
#include "get_next_line.h"
#include <fcntl.h>

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("file.txt", O_RDONLY);
	if (fd < 0)
		return (1);
	line = get_next_line(fd);
	while (line != NULL)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

To read from standard input, pass `0` as the file descriptor.

## Algorithm

### Overview

The function keeps one static string, `rest`, holding text that has been read
from the file but not yet returned. Each call works in three steps:

```
get_next_line(fd)
 ├─ 1. readtiln : read BUFFER_SIZE bytes at a time and append them to rest,
 │                until rest contains '\n' or read() returns 0 (EOF) or -1 (error)
 ├─ 2. extract  : copy rest up to and including the first '\n'
 │                (or all of rest if there is no '\n') → this is the line returned
 └─ 3. trim     : keep only what comes after that '\n' in rest
                  (free rest and set it to NULL if nothing is left)
```

Example with `BUFFER_SIZE=5` and the file `"Hello\nWorld\n"`:

| Call | Reads | `rest` before extract | Returned | `rest` after trim |
|---|---|---|---|---|
| 1 | `"Hello"`, `"\nWorl"` | `"Hello\nWorl"` | `"Hello\n"` | `"Worl"` |
| 2 | `"d\n"` | `"World\n"` | `"World\n"` | `NULL` |
| 3 | EOF (0 bytes) | `NULL` | `NULL` | `NULL` |

### Edge cases and errors

- **Invalid input:** if `fd < 0` or `BUFFER_SIZE <= 0`, the function returns
  `NULL` straight away, without reading.
- **Read error:** if `read()` returns `-1` (for example on a closed fd or a
  directory), `rest` is freed and set to `NULL`, and the function returns
  `NULL`. A later call does not reuse stale data.
- **End of file:** when `read()` returns `0`, the loop stops. If `rest` still
  holds text without a `\n`, that text is returned as the last line. If `rest`
  is empty, it is freed and `NULL` is returned.
- **Allocation failure:** every `malloc` result is checked. On failure, `rest`
  is freed and `NULL` is returned.
- **No leaks between calls:** at end of file `rest` is freed and set to `NULL`,
  so valgrind shows no "still reachable" memory once the file has been read to
  the end.
- **The returned line is always a fresh copy**, never `rest` itself. The caller
  can `free` it without touching the static variable.

### Why this approach

- **It reads only as much as needed.** The subject says not to read the whole
  file first. The read loop stops as soon as `rest` contains a `\n`, so a call
  reads only the chunks needed for one line. The leftover bytes stay in `rest`
  for the next call.
- **The static variable stores the state.** A single `static char *rest` is
  the smallest amount of state the function needs, and it follows the subject's
  ban on global variables.
- **The buffer is on the heap.** The read buffer is allocated with `malloc`
  (`BUFFER_SIZE + 1` bytes, one extra for the `'\0'` added after each read),
  not declared as a local array. A local array of 10,000,000 bytes could
  overflow the stack, but `malloc` handles it.
- **The code is split into small functions.** Reading, extracting and trimming
  are separate functions, so each fits the Norm's 25-line limit and can be
  tested on its own.

**Trade-off:** each chunk is appended with `ft_strjoin`, which copies all of
`rest` into a new string. For a line of length *L*, that costs about
*L² / BUFFER_SIZE* bytes of copying. This is negligible for normal text, but
it is noticeable for very long lines with `BUFFER_SIZE=1`. A growable buffer
(a "vector" with a capacity that doubles) would avoid it, at the cost of more
code. The simpler join approach was chosen for readability.

## Resources

- [`read(2)` manual page](https://man7.org/linux/man-pages/man2/read.2.html):
  return values, end of file, error cases.
- [`malloc(3)` / `free(3)` manual page](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [Storage duration and static variables in C (cppreference)](https://en.cppreference.com/w/c/language/storage_duration)
- [Valgrind Memcheck manual](https://valgrind.org/docs/manual/mc-manual.html):
  how to read "invalid read", "uninitialised value" and leak reports.
- The 42 Norm, for coding style.

### Use of AI

An AI assistant (Claude, in Claude Code) was used in this project as follows:

- **Debugging:** finding the causes of segmentation faults and valgrind errors
  in my implementation, such as `NULL` being passed to string helpers, a read
  buffer missing its `'\0'`, a `size_t` hiding `read()`'s `-1`, and a freed
  pointer being reused. It explained each bug; at first I fixed them myself.
- **Code:** at my request, it then made the final fixes in `get_next_line.c`
  (error handling, end-of-file handling, and returning a copy of the line
  instead of the static buffer).
- **Testing:** it wrote test programs and normal and edge-case input files,
  which I used during development (they are not part of the submission).
- **Documentation:** it drafted this README, which I reviewed.

I wrote the original structure: a static `rest` buffer, a read loop, and
extract/trim steps. I can explain every part of the final code.
