#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_LINE 1024
char error_message[30] = "An error has occurred\n";
char *paths[100];
int path_count = 0;

void print_error() {
    if (write(STDERR_FILENO, error_message, strlen(error_message)) < 0) {
        /* nothing more we can report if stderr itself fails */
    }
}

char **split_line(char *line, const char *delim) {
    char **tokens = malloc(100 * sizeof(char *));
    int pos = 0;
    char *token = strtok(line, delim);
    while (token != NULL) {
        tokens[pos++] = token;
        token = strtok(NULL, delim);
    }
    tokens[pos] = NULL;
    return tokens;
}

void set_path(char **args) {
    path_count = 0;
    for (int i = 1; args[i] != NULL; i++) {
        paths[path_count++] = strdup(args[i]);
    }
}

void run_command(char **args, char *redir) {
    if (args[0] == NULL) return;
    if (strcmp(args[0], "cd") == 0) {
        if (args[1] == NULL || args[2] != NULL || chdir(args[1]) != 0) print_error();
        return;
    }
    if (strcmp(args[0], "exit") == 0) {
        if (args[1] != NULL) print_error();
        else exit(0);
        return;
    }
    if (strcmp(args[0], "path") == 0) {
        set_path(args);
        return;
    }

    for (int i = 0; i < path_count; i++) {
        char full[200];
        snprintf(full, sizeof(full), "%s/%s", paths[i], args[0]);
        if (access(full, X_OK) == 0) {
            pid_t pid = fork();
            if (pid == 0) {
                if (redir) {
                    int fd = open(redir, O_WRONLY | O_CREAT | O_TRUNC, 0666);
                    dup2(fd, STDOUT_FILENO);
                    dup2(fd, STDERR_FILENO);
                    close(fd);
                }
                execv(full, args);
                exit(1);
            } else {
                waitpid(pid, NULL, 0);
            }
            return;
        }
    }
    print_error();
}

void parse_line(char *line) {
    char **commands = split_line(line, "&");
    for (int i = 0; commands[i] != NULL; i++) {
        char *cmd = commands[i];
        char *redir = strchr(cmd, '>');
        char *outfile = NULL;
        if (redir != NULL) {
            *redir = '\0';
            outfile = strtok(redir + 1, " \t\r\n");
            if (strtok(NULL, " \t\r\n") != NULL || outfile == NULL) {
                print_error();
                continue;
            }
        }
        char **args = split_line(cmd, " \t\r\n");
        run_command(args, outfile);
        free(args);
    }
    free(commands);
}

int main(int argc, char *argv[]) {
    paths[path_count++] = "/bin";
    FILE *input = stdin;
    if (argc == 2) {
        input = fopen(argv[1], "r");
        if (!input) {
            print_error();
            exit(1);
        }
    } else if (argc > 2) {
        print_error();
        exit(1);
    }

    char line[MAX_LINE];
    while (1) {
        if (input == stdin) printf("wish> ");
        if (!fgets(line, MAX_LINE, input)) break;
        parse_line(line);
    }

    return 0;
}

