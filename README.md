*This activity has been created as part of the 42 curriculum by mehkhedhi.*

# ft_printf

## Description

`ft_printf` is a small C library that recreates the mandatory conversion
specifier behavior of the standard `printf` function. It parses a format
string, retrieves variadic arguments, writes the formatted output to standard
output, and returns the number of characters written.

The supported conversions are:

| Conversion | Output |
| --- | --- |
| `%c` | A character |
| `%s` | A string; a null string pointer is printed as `(null)` |
| `%p` | A pointer in hexadecimal; a null pointer is printed as `(nil)` |
| `%d`, `%i` | A signed decimal integer |
| `%u` | An unsigned decimal integer |
| `%x`, `%X` | An unsigned hexadecimal integer, lowercase or uppercase |
| `%%` | A literal percent sign |

This project does not implement optional formatting flags, field width,
precision, or length modifiers.

## Instructions

### Build the library

Run `make` from the repository root. This compiles the source files and creates
the static library `libftprintf.a`.

```sh
make
```

The Makefile also provides these cleanup and rebuild targets:

```sh
make clean   # Remove object files
make fclean  # Remove object files and libftprintf.a
make re      # Clean and rebuild the library
```

### Use the library

Include `ft_printf.h` and link your program against `libftprintf.a`:

```c
#include "ft_printf.h"

int	main(void)
{
	ft_printf("Hello, %s! Number: %d\n", "42", 42);
	return (0);
}
```

For example, if the program is saved as `example.c`:

```sh
cc -Wall -Wextra -Werror -I. example.c -L. -lftprintf -o example
./example
```

The repository also contains a standalone comparison program in `main.c`. To
build and run it after building the library:

```sh
cc -Wall -Wextra -Werror main.c -L. -lftprintf -o test_printf
./test_printf
```

## Algorithm and data structures

The main routine scans the format string from left to right. Ordinary
characters are written directly with `write`. When it encounters `%`, it
examines the following character, fetches the corresponding argument from a
`va_list`, and delegates the conversion to a helper function. A running
character count is updated as text is emitted and returned when formatting
finishes.

The implementation uses no complex data structures: `va_list` tracks the
variadic arguments, while temporary character buffers hold the digits of
numbers. Decimal conversions repeatedly divide the value by 10 and collect
remainders; hexadecimal conversions do the same in base 16. Since this
produces digits in reverse order, the helpers write the buffered digits in
reverse to display them in the correct order. Signed decimal conversion also
emits a minus sign for negative values. Hexadecimal conversion selects a
lowercase or uppercase digit table based on the conversion specifier.

Pointer conversion writes the `0x` prefix followed by hexadecimal digits for a
non-null pointer. It handles a null pointer separately using the common Linux
`(nil)` representation. Null format strings are handled defensively by
returning `-1`.

This approach keeps parsing separate from conversion, reuses small helpers,
and uses time proportional to the format and output lengths. Temporary storage
is proportional to the number of digits being converted.

## Resources

### References

- [`printf(3)` — Linux manual page](https://man7.org/linux/man-pages/man3/printf.3.html)
- [`stdarg(3)` — Linux manual page](https://man7.org/linux/man-pages/man3/stdarg.3.html)
- [`write(2)` — Linux manual page](https://man7.org/linux/man-pages/man2/write.2.html)
- [ISO C11 committee draft N1570](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf)

### AI usage

AI assistance was used to create the standalone test program in `main.c`, help
interpret results from external testers (including pointer and null-format
cases), and draft this README. The project author reviewed the generated test
program and documentation.
