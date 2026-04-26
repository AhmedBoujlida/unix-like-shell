# unix-like-shell
# LSH - Simple Linux Shell

A minimal, educational Unix-like shell written in C. This shell demonstrates core concepts of process management, command execution, and user input handling in Linux/Unix environments.

## Overview

LSH (Linux SHell) is a simple command-line interpreter that implements basic shell functionality including:
- Executing system commands
- Built-in command support
- Process creation using `fork()`
- Program execution using `execvp()`

## Features

- **External Command Execution** - Run any system command available in the PATH (ls, pwd, echo, cat, etc.)
- **Built-in Commands** - Native support for essential shell commands
- **Command Parsing** - Tokenizes input with support for spaces, tabs, and newlines
- **Process Management** - Uses `fork()` for process creation and `waitpid()` for parent process synchronization
- **Error Handling** - Basic error reporting with `perror()` and custom messages

## Built-in Commands

| Command | Description |
|---------|-------------|
| `cd <directory>` | Change the current working directory |
| `help` | Display help information about the shell |
| `exit` | Exit the shell |

## Requirements

- Linux/Unix operating system (or WSL on Windows)
- GCC compiler
- Standard C libraries:
  - `stdio.h`
  - `stdlib.h`
  - `string.h`
  - `unistd.h`
  - `sys/wait.h`

## Installation

1. Save the source code to a file named `lsh.c`

2. Compile the program using GCC:
```bash
gcc -o lsh lsh.c
