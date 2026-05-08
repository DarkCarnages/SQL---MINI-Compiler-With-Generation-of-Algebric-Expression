#include <stdio.h>

void print_trace(char *action, char *token) {
    static int header_printed = 0;

    if (!header_printed) {
        printf("\n--- PARSING TRACE ---\n");
        printf("%-10s | %-20s\n", "ACTION", "TOKEN");
        printf("-------------------------------\n");
        header_printed = 1;
    }

    printf("%-10s | %-20s\n", action, token);
}