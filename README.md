_This project has been created as part of the 42 curriculum by bduffey._

<div align="center">

### 📄 Custom `get_next_line` Implementation  
#### Reading a file line-by-line, from scratch in C.

<img src="https://img.shields.io/badge/language-C-blue?style=for-the-badge"/>
<img src="https://img.shields.io/badge/build-Makefile-green?style=for-the-badge"/>
<img src="https://img.shields.io/badge/school-42-black?style=for-the-badge"/>

</div>

---

## 📚 Overview / Description

`get_next_line` is a function that reads a file descriptor **line by line**, returning one line per call until the end of the file is reached.

The goal of this project is to understand:

- Static variables
- File descriptors
- Buffer management
- Memory allocation and leaks
- Reading system calls (`read`)
- Efficient string manipulation

Unlike standard library functions, this implementation builds line-based reading from scratch using low-level system calls.

---

## ⚡ Function Prototype

```c
int get_next_line(int fd, char **line);
```

---

## 🧠 How It Works 

The function reads from a file descriptor using a buffer of size `BUFFER_SIZE`.

Each call:

1. Reads from the file using `read()`
2. Stores leftover data using a static buffer
3. Extracts one full line (ending in `\n` or EOF)
4. Returns the line through `char **line`

### Return Values

| Value | Meaning |
|------|--------|
| `1` | A line has been read |
| `0` | End of file reached |
| `-1` | Error occurred |

---

## 🔧 Buffer Behavior

BUFFER_SIZE = N

- Controls how many bytes are read at once
- Can be adjusted at compile time:
- -D BUFFER_SIZE=42

---

## 📂 Project Structure
```
.
├── includes/
│   └── get_next_line.h
├── src/
│   ├── get_next_line.c
│   ├── get_next_line_utils.c
│   ├── ...
├── Makefile
└── README.md
```
---

## 🧩 Allowed Functions

Only these external functions are used:

- read
- malloc
- free

---

## 🚀 Compilation Instructions

git clone https://github.com/bduffey/get_next_line.git
cd get_next_line

Compile with a buffer size:

make BUFFER_SIZE=42

Or default build:

make

---
```
## 🧪 Instructions / Example Usage

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int fd;
    char *line;

    fd = open("test.txt", O_RDONLY);
    if (fd < 0)
        return (1);

    while (get_next_line(fd, &line) > 0)
    {
        printf("%s", line);
        free(line);
    }
    free(line);
    close(fd);
    return (0);
}

---
```

## 📌 Key Concepts Learned

- Persistent memory using static variables
- Stream-based file reading
- Buffer concatenation and management
- Handling edge cases (EOF, empty files, large lines)
- Memory safety and leak prevention

---

## 📖 Resources

- https://man7.org/linux/man-pages/man2/read.2.html
  (Linux manual for the read system call)

- https://en.cppreference.com/w/c/memory/malloc
  (Dynamic memory allocation in C)

- https://www.gnu.org/software/libc/manual/html_node/Line-Input.html
  (Line-based input handling concepts)

---

## 🤖 AI Assistance Disclosure

This README was created with assistance from AI tools.

AI was used for:

- Structuring documentation
- Improving readability and formatting
- Gathering and organizing technical references

All implementation work and project logic were developed independently as part of the 42 curriculum.

---

<div align="center">

### 💻 Built by `bduffey`

One line at a time... literally.

</div>
