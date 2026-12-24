*This project has been created as part of the 42 curriculum by lkloters.*

# minishell

## Description

minishell is a small Unix shell written in C, modeled on bash. The goal of the project is to understand how a shell works internally: reading and parsing user input, managing processes and file descriptors, and handling signals.

The shell reads a line with `readline`, splits it into tokens (lexer), checks the syntax and builds a list of commands (parser), expands variables and quotes (expander), and finally executes the commands, connected by pipes and redirections where needed.

### Features

- Interactive prompt with working command history
- Execution of external commands via `$PATH`, or by relative / absolute path
- Builtins:
  - `echo` (with option `-n`)
  - `cd` (relative and absolute paths, `-` and `~`)
  - `pwd`
  - `export` (with and without arguments, supports `+=`)
  - `unset`
  - `env`
  - `exit`
- Redirections: `<`, `>`, `>>` and heredoc `<<`
- Pipes `|`: the output of each command is passed to the input of the next one
- Single quotes `'` and double quotes `"`
- Expansion of environment variables (`$VAR`) and the last exit status (`$?`)
- Signal handling: <kbd>Ctrl+C</kbd>, <kbd>Ctrl+D</kbd> and <kbd>Ctrl+\\</kbd> behave like in bash
- Interactive and non-interactive mode

### Project structure

| Folder | Content |
| --- | --- |
| `srcs/lexer` | splits the input line into tokens |
| `srcs/parsing` | syntax check and building of the command list |
| `srcs/expander` | `$` expansion and quote removal |
| `srcs/execution` | running builtins and external programs |
| `srcs/builtin` | builtin commands and heredoc |
| `srcs/io`, `srcs/pipes` | redirections and pipes |
| `srcs/env` | environment variable handling |
| `srcs/signals` | signal handlers |
| `libft` | own C library (libft, ft_printf, ft_fprintf, get_next_line) |

## Instructions

### Requirements

- `cc` and `make`
- the `readline` library
  - on macOS, install it with Homebrew (`brew install readline`); the Makefile finds it automatically

### Compilation

```bash
git clone git@github.com:blueyaGIT/minishell.git
cd minishell
make
```

This builds `libft` and the `minishell` executable.

Other Makefile rules: `make clean` (remove object files), `make fclean` (also remove the executable and `libft.a`), `make re` (rebuild everything).

### Execution

```bash
./minishell
```

Example session:

```bash
minishell$ echo "Hello $USER" | cat -e
minishell$ ls -l > out.txt
minishell$ cat << EOF
> some text
> EOF
minishell$ exit
```

## Resources

- [Bash Reference Manual](https://www.gnu.org/software/bash/manual/bash.html), used as the reference for expected behavior
- [GNU Readline Library](https://tiswww.case.edu/php/chet/readline/rltop.html)
- Linux manual pages: `fork(2)`, `execve(2)`, `pipe(2)`, `dup2(2)`, `waitpid(2)`, `signal(7)`, `sigaction(2)`
- [Writing Your Own Shell](https://www.cs.purdue.edu/homes/grr/SystemsProgrammingBook/Book/Chapter5-WritingYourOwnShell.pdf), Purdue University
- The 42 minishell subject PDF

### Use of AI

AI was used as a support tool for:

- debugging the build setup (missing functions in the `libft` Makefile caused linker errors)
- help with Git (synchronising the local and remote repository)
- structuring and proofreading this README

The design and implementation of the shell itself (lexer, parser, expander, execution, builtins, signals) were written without AI-generated code.
