This project has been created as part of the 42 curriculum by maramos.

Get Next Line


Description

Get Next Line is a foundational C programming project from the 42 curriculum. The goal of this project is to write a function (char *get_next_line(int fd)) that reads and returns one line at a time from a given file descriptor, including the terminating \n character (except when the end of the file is reached without a trailing newline).
This project introduces the use of static variables in C to preserve state across multiple function calls, while enforcing strict memory management (zero leaks) and adaptability to arbitrary read buffer sizes (BUFFER_SIZE).

Algorithm & Technical Choices

To read as little data as necessary per call without loading the entire file into memory at once, the implementation uses a persistent static buffer (stock) combined with a three-step pipeline:
1. Read & Accumulate (read_store): The function reads chunks of BUFFER_SIZE bytes from fd into a temporary buffer and appends them to the static char *stock until a newline character (\n) is found or the end of the file (read() == 0) is reached.
2. Line Extraction (extract_line): Once a newline or EOF is present in stock, the exact length up to and including \n is measured, allocated, and copied into the returned line string.
3. Remainder Cleanup (clear_stock): The characters already returned in line are trimmed from stock. Any leftover bytes read past the \n are stored in a newly allocated string for the next call, while the old stock is freed to prevent memory leaks and minimize RAM usage. If nothing remains, stock is freed and reset to NULL.
Why this approach?
• Efficiency: Reading stops immediately once a \n is detected in the buffer, avoiding unnecessary read() syscalls.
• Scalability: Using dynamic string concatenation (ft_strjoin) handles both tiny (BUFFER_SIZE=1) and massive (BUFFER_SIZE=10000000) buffer sizes without stack overflow or fixed-size limitations.

Instructions


Compilation

Compile the mandatory files (get_next_line.c, get_next_line_utils.c) alongside your main.c using cc and the -D BUFFER_SIZE=n flag:
bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
Utilisez le code avec précaution.
(Note: The project can also be compiled without the -D BUFFER_SIZE flag, falling back to the default value defined in get_next_line.h).

Execution & Usage Example

Include the header in your C program and call get_next_line(fd) in a loop until it returns NULL:
c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int	main(void)
{
	int		fd;
	char	*line;

	fd = open("test.txt", O_RDONLY);
	while ((line = get_next_line(fd)) != NULL)
	{
		printf("%s", line);
		free(line);
	}
	close(fd);
	return (0);
}
Run the compiled binary:
bash
./a.out

Resources

• Linux Manual Pages: man 2 read, man 3 malloc, man 3 free.
• C Documentation: Static storage duration variables in C (ISO C standard / cppreference).
• AI Usage: AI assistance was used during development to debug segmentation faults (null-pointer checks in string utilities), identify memory leaks on read() errors and EOF handling, clarify 42 Norminette preprocessor indentation rules, and structure this README.md file.
