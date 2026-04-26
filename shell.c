#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define LSH_TOK_DELIM " \t\r\n\a"

/* Function prototypes */
int lsh_cd(char **args);
int lsh_help(char **args);
int lsh_exit(char **args);
int lsh_launch(char **args);
char **lsh_split_line(char *line);
char *lsh_read_line(void);
int lsh_num_builts();
int lsh_execute(char **args);
void lsh_loop(void);

/* Built-in command strings */
char *builtin_str[] = {
    "cd",
    "help",
    "exit"
};

/* Array of built-in function pointers */
int (*builtin_func[]) (char **) = {
    &lsh_cd,
    &lsh_help,
    &lsh_exit
};

/* Returns the number of built-in commands */
int lsh_num_builts() {
    return sizeof(builtin_str) / sizeof(char *);
}

/* Built-in command: change directory */
int lsh_cd(char **args)
{
    if (args[1] == NULL) {
        fprintf(stderr, "lsh: expected argument to \"cd\"\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("lsh");
        }
    }
    return 1;
}

/* Built-in command: show help information */
int lsh_help(char **args)
{
    (void)args;

    printf("\nLSH - Simple Linux Shell\n");
    printf("---\n");
    printf("A minimal Unix-like shell written in C.\n\n");

    printf("Features:\n");
    printf("- Execute system commands (ls, pwd, etc.)\n");
    printf("- Built-in commands:\n");
    printf("- Process creation using fork()\n");
    printf("- Program execution using execvp()\n\n");

    printf("Built-in commands:\n");
    printf(" cd - change directory\n");
    printf(" help - show this help message\n");
    printf(" exit - exit the shell\n\n");

    printf("Type commands and press Enter to execute.\n\n");

    return 1;
}

/* Built-in command: exit the shell */
int lsh_exit(char **args)
{
    (void)args;
    return 0;
}

/* Launch a program (for non-built-in commands) */
int lsh_launch(char **args) {
    pid_t pid;
    int status;

    pid = fork();
    if (pid == 0) {
        /* Child process */
        if (execvp(args[0], args) == -1) {
            perror("lsh");
        }
        exit(EXIT_FAILURE);
    } else if (pid < 0) {
        /* Forking error */
        perror("lsh");
    } else {
        /* Parent process - wait for child */
        do {
            waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }

    return 1;
}

/* Read a line of input from stdin */
char *lsh_read_line(void) {
    char *line = NULL;
    ssize_t bufsize = 0;

    if (getline(&line, &bufsize, stdin) == -1) {
        if (feof(stdin))
            exit(EXIT_SUCCESS);
        else {
            perror("lsh");
            exit(EXIT_FAILURE);
        }
    }

    return line;
}

/* Split a line into tokens (arguments) */
char **lsh_split_line(char *line) {
    int buffer_size = 1024;
    int index = 0;
    char **tokens = malloc(buffer_size * sizeof(char *));
    char *token;

    if (!tokens) {
        fprintf(stderr, "lsh: allocation error\n");
        exit(EXIT_FAILURE);
    }

    token = strtok(line, LSH_TOK_DELIM);
    while (token != NULL) {
        tokens[index++] = token;

        if (index >= buffer_size) {
            buffer_size *= 2;
            tokens = realloc(tokens, buffer_size * sizeof(char *));
            if (!tokens) {
                fprintf(stderr, "lsh: allocation error\n");
                exit(EXIT_FAILURE);
            }
        }

        token = strtok(NULL, LSH_TOK_DELIM);
    }
    tokens[index] = NULL;
    return tokens;
}

/* Execute a command (built-in or external) */
int lsh_execute(char **args) {
    int i;

    if (args[0] == NULL) {
        return 1;
    }

    for (i = 0; i < lsh_num_builts(); i++) {
        if (strcmp(args[0], builtin_str[i]) == 0) {
            return (*builtin_func[i])(args);
        }
    }

    return lsh_launch(args);
}

/* Main shell loop */
void lsh_loop(void) {
    int status = 1;
    char **args;
    char *line;

    do {
        printf("lsh > ");
        line = lsh_read_line();
        args = lsh_split_line(line);
        status = lsh_execute(args);

        free(line);
        free(args);
    } while (status);
}

/* Main entry point */
int main(int argc, char **argv) {
    (void)argc;
    (void)argv;

    lsh_loop();
    return EXIT_SUCCESS;
}