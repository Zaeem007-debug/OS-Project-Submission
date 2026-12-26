# Operating Systems Course Projects (C)

[![CI](https://github.com/Zaeem007-debug/OS-Project-Submission/actions/workflows/ci.yml/badge.svg)](https://github.com/Zaeem007-debug/OS-Project-Submission/actions/workflows/ci.yml)

Three small Unix systems-programming projects in C, written for an operating systems course at LUT University in 2025: a line reverser, simplified versions of `cat`, `grep`, `zip` and `unzip`, and a minimal shell called `wish`.

The assignments follow the style of the classic OSTEP (Operating Systems: Three Easy Pieces) projects. Each folder has screenshots of the test runs submitted with the course work.

## Contents

### Project 1: `reverse`

`reverse <input> <output>` reads a file line by line and writes the lines in reverse order.

- Reads lines of any length with `getline`, stores them in a dynamically grown array (`malloc`/`realloc`, capacity doubles), and frees everything at the end.
- Checks argument count, refuses to use the same file for input and output, and reports files that cannot be opened.

### Project 2: Unix utilities

- `my-cat file...`: prints files to standard output.
- `my-grep term [file...]`: prints lines containing `term` (plain substring match); reads standard input when no file is given.
- `my-zip file...`: run-length encoding. Writes each run as a 4-byte integer count followed by the character, to standard output.
- `my-unzip file...`: decodes the `my-zip` format back to text.

### Project 3: `wish` shell

A minimal command-line shell.

- Interactive mode (`wish> ` prompt) and batch mode (`wish script.txt`).
- Built-in commands: `exit`, `cd <dir>`, and `path <dir> ...` to set the search path (default `/bin`).
- Runs external programs with `fork`, `execv` and `waitpid`, searching the configured path with `access`.
- Output redirection with `>`; both standard output and standard error go to the file.
- Commands separated by `&` are accepted, but they run one after another, not in parallel.
- A single error message on standard error for every error, as the assignment specified.

## Building and running

Requires a C compiler (gcc or clang) and `make` on Linux or macOS.

```bash
make            # builds all six programs into bin/ with -Wall -Wextra
make test       # runs the smoke tests in tests/run.sh
make clean
```

Examples:

```bash
bin/reverse "Project 1/input.txt" out.txt
bin/my-zip file.txt > file.z && bin/my-unzip file.z
bin/wish                # interactive shell; type exit to quit
```

GitHub Actions builds everything with both gcc and clang, treating warnings as errors, and runs the smoke tests on every push and pull request.

## Project structure

```
Project 1/   reverse.c, sample input.txt/output.txt, screenshots/
Project 2/   my-cat.c, my-grep.c, my-zip.c, my-unzip.c, output.zip (sample my-zip output), screeenshots/
Project 3/   wish.c, out.txt (sample redirect output), screenshots/
tests/       run.sh: smoke tests for every program (11 checks)
Makefile     builds into bin/
```

## What I learned

- File I/O with the C standard library and POSIX (`fopen`, `getline`, `fread`/`fwrite`, `open`, `dup2`).
- Manual memory management: growing arrays, `strdup`, freeing on every error path.
- Process creation and control with `fork`, `execv` and `waitpid`, and how a shell resolves and launches programs.
- Simple binary file formats (run-length encoding with fixed-size integers).

## Known limitations

- `wish` runs `&`-separated commands sequentially, uses fixed-size buffers (1024-character lines, up to 100 arguments) and does not free path entries when the path is reset.
- `my-grep` and `my-cat` stop at the first file that cannot be opened.
- These are course exercises, not production tools. The smoke tests cover the main behaviour of each program, not every edge case in the assignment specifications.

## License

MIT, see [LICENSE](LICENSE).
