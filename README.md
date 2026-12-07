*This project has been created as part of the 42 curriculum by eldsahag.*

# ft_printf

## Description
**ft_printf** is a C library project from the 42 curriculum that recreates the standard `printf()` function from `libc`. The primary objective of this project is to learn how variadic functions work in C (`va_list`, `va_start`, `va_arg`, `va_end`) and to build a modular, extensible formatting engine that writes directly to standard output without internal buffer management.

### Supported Conversions (Mandatory Part)
* `%c`: Prints a single character.
* `%s`: Prints a null-terminated string (outputs `(null)` if the pointer is `NULL`).
* `%p`: Prints a `void *` pointer address in lowercase hexadecimal prefixed with `0x` (outputs `(nil)` if the pointer is `NULL`).
* `%d`: Prints a signed decimal (base 10) integer.
* `%i`: Prints a signed integer in base 10.
* `%u`: Prints an unsigned decimal (base 10) integer.
* `%x`: Prints an unsigned hexadecimal (base 16) number in lowercase (`0-9a-f`).
* `%X`: Prints an unsigned hexadecimal (base 16) number in uppercase (`0-9A-F`).
* `%%`: Prints a literal percent sign (`%`).

### Bonus Part
The bonus implementation (`ft_printf_bonus`) extends formatting capabilities by supporting flag combinations, field minimum width, and precision across conversions:
* **Layout & Padding Flags**:
  * `-`: Left-justifies the output within the given field width.
  * `0`: Left-pads numeric conversions with zeros (`0`) instead of spaces when precision is not specified.
  * `.` (Precision): Sets the minimum number of digits for numeric conversions (`%d`, `%i`, `%u`, `%x`, `%X`) or the maximum number of characters printed for `%s`.
  * **Field Minimum Width**: Specifies the minimum number of characters to be printed, padding with spaces or zeros as needed.
* **Sign & Prefix Flags**:
  * `#`: Prepends `0x` or `0X` to non-zero hexadecimal values (`%x` and `%X`).
  * `+`: Forces a plus sign (`+`) to be printed before positive signed numbers (`%d` and `%i`).
  * `' '` (Space): Prepends a blank space before positive signed numbers when the `+` flag is not present.

---

## Instructions

### Compilation
Clone the repository and run `make` at the root directory to compile the static library `libftprintf.a` using `ar rcs`:

```bash
make
```

To compile with the bonus files included in `libftprintf.a`:

```bash
make bonus
```

### Makefile Rules
* `make` / `make all`: Compiles the mandatory `.c` source files into object files and builds `libftprintf.a`.
* `make bonus`: Compiles the bonus `_bonus.c` source files and archives them into `libftprintf.a`.
* `make clean`: Removes all compiled mandatory and bonus `.o` object files.
* `make fclean`: Removes all `.o` object files and `libftprintf.a`.
* `make re`: Runs `fclean` followed by `all` to rebuild the library from scratch.

### Usage
Include `"ft_printf.h"` (or `"ft_printf_bonus.h"` for bonus prototypes) in your C source file and link `libftprintf.a` during compilation:

```c
#include "ft_printf.h"

int main(void)
{
	ft_printf("Hello %s! Number: %d | Hex: %x | Ptr: %p\n", "42", 42, 42, &main);
	return (0);
}
```

Compile your test file with:
```bash
cc -Wall -Wextra -Werror main.c libftprintf.a -o test_printf
./test_printf
```

---

## Algorithm & Data Structure Choices

### Architecture & Dispatching
Rather than allocating temporary heap buffers (`malloc`) for formatting, this implementation uses a **direct streaming write approach** via the `write()` system call.
1. **Linear Format Parsing**: `ft_printf()` initializes a `va_list` and iterates through the `format` string character by character. Normal characters are written immediately with `ft_printchar()`, while encountering `%` triggers conversion parsing and dispatching.
2. **Modular Conversion Dispatch**: Each conversion specifier routes to a dedicated, single-responsibility helper (`ft_printchar`, `ft_printstr`, `ft_print_number`, `ft_print_base`, `ft_print_address`), keeping the codebase clean, Norm-compliant, and easy to extend.
3. **Bonus Flag State Array (`int *f`)**: In the bonus implementation, parsed flags, minimum field width, and precision values are stored in a fixed-size integer state array (`int *f`) passed directly to specialized conversion printers (`ft_print_number_bonus`, `ft_print_hex_bonus`, `ft_printstr_bonus`, etc.) and padded using `ft_print_pad()`. This avoids dynamic memory allocation while cleanly resolving flag precedence (such as `-` overriding `0`, or `+` overriding `' '`).

### Key Algorithmic Choices
* **Universal Recursive Base Converter (`ft_print_base`)**: Instead of writing separate functions for `%u`, `%x`, `%X`, `%p`, and the magnitude of `%d`/`%i`, a single recursive function accepts an `unsigned long long` value, a base character lookup string (e.g., `"0123456789abcdef"`), and the `base_len`. Recursion naturally prints digits from most significant to least significant without requiring stack arrays or dynamic allocation.
* **Overflow-Safe Signed Integers (`ft_print_number`)**: Signed integers (`%d` and `%i`) are cast to `long long` before negating negative values. This cleanly prevents signed integer overflow when handling `INT_MIN` (`-2147483648`) before delegating the positive magnitude to `ft_print_base`.
* **Write Error Propagation**: Every helper checks the return value of `write()` (via `ft_printchar()`) and immediately propagates `-1` upward if an I/O error occurs, ensuring `ft_printf()` accurately returns either the total number of printed characters or `-1`.

---

## Resources
* `man 3 printf` & `man 3 stdarg` — Linux manual pages for standard formatting behavior and variadic argument macros.
* [GNU C Library Manual — Variadic Functions](https://gnu.org) — Reference on `va_list`, `va_start`, `va_arg`, and `va_end` promotion rules.
* [42 Norm Documentation](https://github.com) — Coding standard guidelines for 42 C projects.
* All source files are located in the root directory and strictly follow the **42 Norm (Norminette)**.
* To verify edge cases, memory leaks, and Norm compliance, the community tester [printfTester](https://github.com) was used.

### AI Usage
* **Documentation**: AI was used to structure and format this `README.md` file according to the project subject requirements.

