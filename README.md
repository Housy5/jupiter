
# Jupiter

**Jupiter** is a lightweight C utility library that provides dynamic arrays, string manipulation, and basic input/output functionality.

The library is designed to simplify common C programming tasks while keeping things simple, flexible, and easy to integrate into existing projects.

## Features

- **Dynamic Arrays** – Generic dynamic array macros for managing collections of elements.
- **Dynamic Strings** – A custom string type with automatic capacity management.
- **String Manipulation** – Append, merge, split, search, compare, copy, and substring operations.
- **String Utilities** – Convert strings to uppercase or lowercase and check prefixes and suffixes.
- **Input / Output** – Simple functions for reading user input and printing strings.
- **Memory Management** – Functions and macros for clearing and freeing allocated memory.
- **Header-only Integration** – Implementation can be included directly by defining `JUPITER_IMPLEMENTATION`.

## Getting Started

### Installation

Simply add `jupiter.h` to your project.

### Including Jupiter

In one source file, define `JUPITER_IMPLEMENTATION` before including the header:

```c
#define JUPITER_IMPLEMENTATION
#include "jupiter.h"
```

In other source files, include the header normally:

```c
#include "jupiter.h"
```

This ensures that the implementation is only compiled once.

## Dynamic Arrays

Jupiter provides a collection of macros for working with dynamic arrays.

The expected array structure is:

```c
typedef struct {
    size_t size;
    size_t cap;
    Type* items;
} DynamicArray;
```

### Available Macros

| Macro | Description |
|---|---|
| `get(array, index)` | Access an element |
| `da_reserve(array, capacity)` | Reserve a specific capacity |
| `da_append(array, value)` | Append an element |
| `da_insert(array, index, value)` | Insert an element |
| `da_remove(array, index)` | Remove an element |
| `da_pop(array)` | Remove and return the last element |
| `da_poll(array)` | Remove and return the last element |
| `da_peek_stack(array)` | Access the last element |
| `da_peek_queue(array)` | Access the first element |
| `da_clear(array)` | Reset the array size |
| `da_free(array)` | Free the array memory |

### Example

```c
typedef struct {
    size_t size;
    size_t cap;
    int* items;
} IntArray;

IntArray numbers = {0};

da_append(&numbers, 10);
da_append(&numbers, 20);
da_append(&numbers, 30);

printf("%d\n", get(&numbers, 1));

da_free(&numbers);
```

## Dynamic Strings

Jupiter provides a custom dynamic string implementation.

### String Types

```c
typedef struct {
    size_t size;
    size_t cap;
    char* items;
} jstr;

typedef jstr* JS;
```

`JS` is a pointer to a dynamically allocated `jstr`.

### Creating and Freeing Strings

```c
JS name = js_new("Jupiter");
JS empty = js_empty();

js_free(name);
js_free(empty);
```

### String Manipulation

| Function | Description |
|---|---|
| `js_new()` | Create a string from a C string |
| `js_empty()` | Create an empty string |
| `js_free()` | Free a string |
| `js_copy()` | Create a copy |
| `js_append()` | Append another JS string |
| `js_append_cstr()` | Append a C string |
| `js_append_char()` | Append a character |
| `js_merge()` | Append and consume the source string |
| `js_lower()` | Convert to lowercase |
| `js_upper()` | Convert to uppercase |
| `js_substr()` | Create a substring |
| `js_chop()` | Create a substring and consume the original |
| `js_split()` | Split a string into a list |

### Example

```c
JS message = js_new("Hello");

js_append_cstr(message, ", Jupiter!");
js_println(message);

js_free(message);
```

Output:

```text
Hello, Jupiter!
```

## String Searching and Comparison

Jupiter includes several functions for searching and comparing strings.

| Function | Description |
|---|---|
| `js_find_char()` | Find a character |
| `js_find_str()` | Find another JS string |
| `js_find_cstr()` | Find a C string |
| `js_equals()` | Compare two JS strings |
| `js_equals_ic()` | Compare strings ignoring case |
| `js_equals_cstr()` | Compare against a C string |
| `js_equals_cstric()` | Compare against a C string ignoring case |
| `js_startswith()` | Check whether a string starts with another |
| `js_startswith_cstr()` | Check a C string prefix |
| `js_endswith()` | Check whether a string ends with another |
| `js_endswith_cstr()` | Check a C string suffix |

Search functions return the index of the match or `SIZE_MAX` when no match is found.

## String Lists

Jupiter also provides `js_list`, a dynamic list of `JS` strings.

```c
js_list* list = js_list_new();

JS first = js_new("Hello");
JS second = js_new("World");

da_append(list, first);
da_append(list, second);

js_list_print(list);

js_list_free(list);
```

Additional functions:

- `js_list_new()` – Create a new string list.
- `js_list_free()` – Free the list.
- `js_list_print()` – Print all elements.
- `js_list_clear()` – Clear the list.
- `js_split()` – Split a string using a delimiter.

## Input and Output

Jupiter provides simple functions for console input and output.

| Function | Description |
|---|---|
| `js_readline()` | Read a line from standard input |
| `js_prompt()` | Display a JS string and read input |
| `js_prompt_cstr()` | Display a C string and read input |
| `js_print()` | Print a string |
| `js_println()` | Print a string followed by a newline |
| `js_print_consume()` | Print and free a string |
| `js_println_consume()` | Print, add a newline, and free a string |

### Example

```c
JS name = js_prompt_cstr("What is your name? ");

js_println(name);

js_free(name);
```

## Memory Management

Jupiter uses manual memory management, following C conventions.

Important considerations:

- Strings created with `js_new()` and `js_empty()` must eventually be freed with `js_free()`.
- Dynamic arrays must be freed using `da_free()`.
- `js_merge()` consumes the source string.
- `js_chop()` consumes the original string.
- Functions ending in `_consume` free the string after printing it.
- `js_split()` returns a list containing dynamically allocated strings. Free the individual strings before freeing the list.

Always ensure allocated memory is properly released.

## Requirements

- A C compiler supporting C99 or later.
- Standard C library.

## Project Structure

```text
your-project/
│
├── jupiter.h
└── main.c
```

## License

Jupiter is dedicated to the **Public Domain**.

You are free to use, copy, modify, distribute, and use this software for any purpose, including commercial applications, without restriction.

No permission is required.

## AI Disclosure

This README.md was written with the assistance of artificial intelligence (AI).

The project source code was provided by the project author.
