#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_TOKENS 100
#define MAX_LINE 1024

int main() {
    char line[MAX_LINE];
    char *tokens[MAX_TOKENS];
    char *token;
    int count;

    while (1) {
        // Print prompt
        printf("$ ");
        fflush(stdout);

        // Read input (stop on EOF, e.g. Ctrl+D)
        if (!fgets(line, sizeof(line), stdin)) {
            printf("\n");
            break;
        }

        // Tokenize input
        count = 0;
        char *ptr = line;
        while ((token = strsep(&ptr, " \t\n")) != NULL) {
            if (*token == '\0') continue; // skip empty tokens
            tokens[count++] = token;
        }
        tokens[count] = NULL; // execvp needs NULL-terminated array

        if (count == 0) continue; // ignore blank lines

        // Fork a child process
        pid_t pid = fork();
        if (pid == 0) {
            // Child: run the command
            execvp(tokens[0], tokens);
            perror("execvp"); // runs only if execvp fails
            exit(1);
        } else if (pid > 0) {
            // Parent: wait for child to finish
            wait(NULL);
        } else {
            perror("fork");
        }
    }
    return 0;
}