*This activity has been created as part of the 42 curriculum by <maramos>.*

# ft_printf - Recoding printf

## Description

**ft_printf** is a project in the 42 curriculum where the goal is to recode the famous `printf()` function from the C standard library (`libc`) and pack it into a static library (`libftprintf.a`).

The main challenge here is learning how to handle a variable number of arguments in C using **variadic functions** (`stdarg.h`). Since the original `printf()` is heavily used for debugging and formatting output, building my own version gives me a solid tool I can later add directly to my `libft` and reuse in upcoming 42 projects.

### What's inside

Unlike the original `printf()`, this version does not handle buffer management, but it mimics its behavior and return value (total number of characters printed) for the following conversions:

* **Characters & Strings:**
  * `%c` — Prints a single character.
  * `%s` — Prints a string (handles `NULL` safely).
  * `%%` — Prints a literal percent sign.
* **Pointers:**
  * `%p` — Prints a `void *` pointer address in hexadecimal format (prefixed with `0x`).
* **Numbers:**
  * `%d` — Prints a decimal (base 10) number.
  * `%i` — Prints an integer in base 10.
  * `%u` — Prints an unsigned decimal (base 10) number.
  * `%x` — Prints a number in lowercase hexadecimal (base 16) format.
  * `%X` — Prints a number in uppercase hexadecimal (base 16) format.

## Algorithm and Data Structure

* **Algorithm (Linear Parsing & Recursive Conversion):** 
  The function reads the `format` string sequentially from left to right. Regular characters are written directly to standard output (`fd 1`) using `write()`, incrementing a byte counter. Whenever a `%` is encountered, the parser checks the next character and calls the matching conversion handler using `va_arg` to extract the next argument. For numbers (`%d`, `%i`, `%u`, `%x`, `%X`, `%p`), recursive division and modulo operations are used to print digits from left to right without needing to allocate temporary strings on the heap.
* **Data Structure:** 
  Because buffer management is excluded by the subject, no dynamic data structures (like linked lists or growing buffers) are needed. Everything relies on the standard `va_list` structure from `<stdarg.h>` (`va_start`, `va_arg`, `va_end`) to step through variadic arguments, paired with simple integer counters to keep track of the exact number of printed characters.

## Instructions

### Compilation

Clone the repository and run `make` at the root to build `libftprintf.a`:

```bash
git clone <https://github.com/42learners/Common-Core---Printf-4d902cdd-59d3-4bd2-a6c9-ddfc6364c33e>
cd ft_printf
make
```

### Makefile rules

| Command | What it does |
| :--- | :--- |
| `make` / `make all` | Compiles the project and creates `libftprintf.a`. |
| `make clean` | Deletes all `.o` object files. |
| `make fclean` | Deletes `.o` files and `libftprintf.a`. |
| `make re` | Recompiles everything from scratch (`fclean` + `all`). |

### Usage

Include `"ft_printf.h"` in your `.c` file and pass `libftprintf.a` when compiling:

#include "ft_printf.h"

int main(void)
{
    int count;

    count = ft_printf("Hello %s! Number: %d | Hex: %x\n", "42", 42, 42);
    ft_printf("Printed %d characters.\n", count);
    return (0);
}


bash
cc -Wall -Wextra -Werror main.c libftprintf.a -o program
./program


## Resources

* **man pages:** My primary reference to understand exact `printf` edge cases, return values, and how `va_list` macros work (`man 3 printf`, `man 3 stdarg`).
* **42 Norminette:** Used throughout development to make sure all files follow 42's coding standard.
* **Peer-to-peer & testers:** Discussing tricky edge cases with peers (like `NULL` strings, `0` values, or `INT_MIN` / `LONG_MAX` pointer limits) and testing with community testers (`Testeursdesfous`, `42-cli`).

### AI Usage

I used AI as a rubber duck and documentation helper while working on this project—mostly to double-check tricky edge cases (such as `NULL` pointers in `%p` or `NULL` strings in `%s`), clarify how variadic promotion rules work in C, and help format this README cleanly. All C code was written and debugged manually.
