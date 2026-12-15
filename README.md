*This project has been created as part of the 42 curriculum by alsmith.*

# Get Next Line

## Description

Get Next Line is a project from the 42 curriculum whose objective is to implement a function in C that reads and returns one line at a time from a file descriptor.

```c
char *get_next_line(int fd);
```

Repeated calls to the function allow the caller to read a text file or standard input line by line. Each returned line includes the newline character (`\n`), when present. The function returns `NULL` when there is nothing left to read or when an error occurs.

The project consists of a mandatory part and a bonus part. The bonus extends the function to manage multiple file descriptors independently using only one static variable.

The main learning objectives are:

- Understanding static variables and their lifetime.
- Working with file descriptors and the `read()` function.
- Managing buffers, strings and dynamic memory allocation.
- Handling end-of-file conditions and reading errors.
- Reading efficiently without loading the entire file in advance.
- Preserving independent reading states for multiple file descriptors (bonus).

## Instructions

### Project structure

```text
.
├── get_next_line.c
├── get_next_line_utils.c
├── get_next_line.h
├── get_next_line_bonus.c
├── get_next_line_utils_bonus.c
├── get_next_line_bonus.h
└── README.md
```

### Compilation — Mandatory

Create a separate test file named `main.c` containing a `main()` function that calls `get_next_line()`.

Compile with a custom buffer size:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl
```

Alternatively, compile using the default buffer size defined in the header:

```bash
cc -Wall -Wextra -Werror main.c get_next_line.c get_next_line_utils.c -o gnl
```

Run the test program:

```bash
./gnl
```

`BUFFER_SIZE` determines the maximum number of bytes requested from `read()` at a time. It does not determine the maximum length of a returned line.

### Compilation — Bonus

Create a separate test file named `main_bonus.c` that includes `get_next_line_bonus.h` and calls `get_next_line()` using multiple file descriptors.

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main_bonus.c get_next_line_bonus.c get_next_line_utils_bonus.c -o gnl_bonus
./gnl_bonus
```

The `-D BUFFER_SIZE=42` option can also be omitted to use the default buffer size defined in the bonus header. Compile the mandatory and bonus versions separately, since both implement the same function.

### Usage

Include `get_next_line.h` in the calling program. Pass a valid file descriptor to `get_next_line()` and call the function repeatedly until it returns `NULL`. Free each successfully returned line after using it. File descriptor `0` can be used to read from standard input.

For example, given a text file containing:

```text
Hello
Welcome to 42
Get Next Line
```

Assuming the last line has no terminating newline, the expected results are:

| Call | Return value |
| --- | --- |
| First | `"Hello\n"` |
| Second | `"Welcome to 42\n"` |
| Third | `"Get Next Line"` |
| Fourth | `NULL` |

## Algorithm

> Implementation note: this section describes the planned static-buffer approach. Review and adapt it to match the final implementation before submission.

### Static buffer approach

The selected approach uses a static buffer to preserve unread data between successive calls to `get_next_line()`, together with a dynamically allocated string to accumulate the current line.

The intended algorithm works as follows:

1. Check the input and examine any characters remaining in the static buffer from the previous call.
2. If necessary, read a new chunk of data from the file descriptor using `read()`, with `BUFFER_SIZE` as the requested size.
3. Search the available characters for a newline. Accumulate the characters belonging to the current line, including the newline if present.
4. If the current chunk does not contain a newline, continue reading and accumulating data until a newline, the end of the file or an error is encountered.
5. Preserve any characters following the newline in the static buffer for the next function call.
6. Return the completed line. At the end of the file, return any remaining non-empty line, or `NULL` if no characters remain. On error, release temporary allocations, discard invalid retained state and return `NULL`.

### Why this algorithm?

A static variable retains its value between function calls, unlike an ordinary local variable. This makes it possible to preserve characters already read from the file descriptor but not yet returned to the caller.

Since `read()` operates on bytes rather than complete lines, a single reading operation can contain part of a line, an entire line or multiple lines. Preserving unused characters avoids losing data and eliminates the need to reposition the file descriptor using `lseek()`, which is forbidden by the subject.

Reading in chunks also avoids deliberately loading the entire file into memory before returning the first line. Dynamic allocation allows the returned line to be longer than `BUFFER_SIZE`.

Memory management is essential: temporary allocations must be released when no longer needed, and ownership of each returned line is transferred to the caller. Repeated string concatenation may introduce copying overhead for very long lines, depending on how the accumulation is implemented.

## Bonus part

### Requirements

- Use only one static variable in `get_next_line()`.
- Manage multiple file descriptors simultaneously without mixing their contents or losing their individual reading states.
- Submit the three `_bonus` files at the root of the repository, in addition to the mandatory files.

The bonus is assessed only if all mandatory requirements are satisfied without malfunctioning.

### Multiple file descriptor approach

The bonus extends the static-buffer approach by maintaining a separate reading state for each file descriptor within a single static variable. One way to achieve this is to use a static array of buffers indexed by the file descriptor (`fd`). An array counts as one static variable even though it contains multiple elements.

The intended algorithm follows the same steps as the mandatory version, with the following differences:

1. Validate the file descriptor, including its range if an array is used.
2. Select the retained buffer associated with that file descriptor.
3. Read and accumulate the next line using only the selected descriptor and its buffer.
4. Preserve any unread characters in the corresponding buffer for future calls.
5. At end-of-file or on error, handle the state of that descriptor without affecting the others.

This allows calls to alternate between different file descriptors while preserving their independent reading states. Each returned line is dynamically allocated and must still be freed by the caller.

### Example

Assume three open files have been assigned file descriptors 3, 4 and 5, each containing two lines.

| Call | Return value |
| --- | --- |
| `get_next_line(3)` | `"A1\n"` |
| `get_next_line(4)` | `"B1\n"` |
| `get_next_line(5)` | `"C1\n"` |
| `get_next_line(3)` | `"A2\n"` |
| `get_next_line(4)` | `"B2\n"` |
| `get_next_line(5)` | `"C2\n"` |
| `get_next_line(3)` | `NULL` |
| `get_next_line(4)` | `NULL` |
| `get_next_line(5)` | `NULL` |

## Testing

Recommended test cases include:

- Empty files and files containing only a newline.
- Single-line and multi-line files.
- Files with and without a final newline.
- Consecutive empty lines.
- Lines shorter than, equal to or longer than `BUFFER_SIZE`.
- Different buffer sizes, including `1`, `42`, `9999` and `10000000`.
- Invalid file descriptors and reading errors.
- Reading from standard input.
- Memory leaks and invalid memory accesses.

### Additional bonus tests

- Alternate calls between two or more open file descriptors.
- Read files with different line lengths and different numbers of lines.
- Reach end-of-file on one descriptor while continuing to read from others.
- Trigger a reading error on one descriptor and verify that the others remain unaffected.
- Interleave standard input and regular files.
- Repeat the tests with different buffer sizes and check for memory leaks and invalid memory accesses.

## Resources

### Documentation

- 42 Get Next Line subject, version 14.3.
- [`read()` — Linux manual](https://man7.org/linux/man-pages/man2/read.2.html)
- [`open()` — Linux manual](https://man7.org/linux/man-pages/man2/open.2.html)
- [`malloc()` and `free()` — Linux manual](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [Storage duration and linkage in C — cppreference](https://en.cppreference.com/w/c/language/storage_duration.html)
- [C strings — cppreference](https://en.cppreference.com/w/c/string/byte.html)
- [Handling a File by its Descriptor in C](https://www.codequoi.com/en/handling-a-file-by-its-descriptor-in-c/)
- [Local, Global and Static Variables in C](https://www.codequoi.com/en/local-global-static-variables-in-c/)

### Use of AI

ChatGPT and Deepseek were used as learning and documentation aids to clarify the behaviour of `read()`, static buffers, preservation of unread characters between function calls and the organisation of the main function. ChatGPT in particular also provided illustrative code examples during the exploration of the implementation and assisted in drafting and structuring this README according to the subject requirements, including the documentation of the bonus part.
