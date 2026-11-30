# hexdump

**Status: Under Active Development**

This project is currently under development. Features, functionality, and implementation may change as development progresses.

A simple command-line hexdump utility written in C.

`hexdump` reads data from a file or standard input and displays its contents in hexadecimal and ASCII format.

## Features

- Display file contents in hexadecimal format.
- Display ASCII representation of readable characters.
- Read data from a file or standard input (`stdin`).
- Limit the number of bytes displayed.
- Support command-line options for file selection.

## Requirements

- GCC or another C compiler
- Linux or Unix-like operating system

## Build

Clone the repository:

```bash
git clone https://github.com/ddaviano/hexdump.git
cd hexdump
```

Compile:

```bash
gcc -Wall -Wextra -Wpedantic -std=c11 hexdump.c -o hexdump
```

## Usage

```bash
./hexdump [OPTIONS] [FILE]
```

You can also read from standard input:

```bash
./hexdump
```

## Options

| Option | Description |
|---|---|
| `-f FILE` | Specify the input file. |
| `-n COUNT` | Limit the number of bytes to display. |

## Examples

Display a file:

```bash
./hexdump file.txt
```

Display only the first 16 bytes:

```bash
./hexdump -n 16 file.txt
```

Specify a file using `-f`:

```bash
./hexdump -f file.txt
```

Read from standard input:

```bash
echo "Hello World" | ./hexdump
```

Read from standard input interactively:

```bash
./hexdump
```

Press `Ctrl+D` to indicate end-of-input.

Read from standard input explicitly:

```bash
cat file.txt | ./hexdump -
```

## Project Structure

```text
hexdump/
├── .gitignore
├── Makefile
├── README.md
└── hexdump.c
```

## License

This project is open source. See the repository for license information.
