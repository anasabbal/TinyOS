/* IMPLEMENTATION GUIDE — user/shell/main.c
 * Goal: provide an interactive command loop using the documented terminal/syscall APIs.
 * Read one line with a fixed maximum length and handle EOF, backspace, newline and line
 * overflow safely. Tokenize without modifying beyond the buffer; initially support simple
 * whitespace-separated argv and no quoting/pipes unless those features are implemented.
 * Resolve built-ins separately from executable paths, launch programs with exec/fork/wait
 * only when those calls exist, report errors, and continue after failed commands. Do not
 * assume PATH, globbing, job control or POSIX shell syntax. Add parser tests for empty
 * input, repeated spaces, too many args, long input and built-ins.
 */
