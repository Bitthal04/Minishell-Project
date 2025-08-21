# MiniShell in C

A simple command-line shell implemented in C.  
This project mimics basic functionality of a Unix shell using system calls like `fork()`, `execvp()`, and `wait()`.

---

## Features ✅
- Custom **input parsing** using `strtok`
- Built-in commands:
  - `cd <dir>` → change directory
  - `exit` → exit the shell
- Execution of external commands (e.g., `ls`, `pwd`, `gcc`, etc.)
- Handles errors gracefully (prints message if command execution fails)

---

## How It Works ⚙️
1. The shell runs in a **loop** and displays a prompt (`minishell^`).
2. It **reads user input** with `fgets()` and trims the newline.
3. Input is **tokenized** into command + arguments using `strtok`.
4. - If the command is `exit`, the shell terminates.
   - If the command is `cd`, it uses `chdir()` to change the directory.
   - Otherwise, the shell **forks a child process** and uses `execvp()` to execute the external command.
5. The parent process waits (`wait()`) until the child process finishes.

---

## Example Run 🖥️
```bash
minishell^ pwd
/home/user

minishell^ ls
file1.c  file2.txt  minishell

minishell^ cd ..
minishell^ pwd
/home

minishell^ exit
