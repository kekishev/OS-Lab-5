#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "command.h"

#define SEPARATORS " \t\r\n"
#define MAX_TOKENS 4
#define MAX_STEPS 1e9

static int to_float(const char* text, float* value) {
    char* end;

    errno = 0;
    *value = strtof(text, &end);

    return end != text && *end == '\0' && errno == 0 && isfinite(*value);
}

static int to_natural(const char* text, int* value) {
    char* end;

    errno = 0;
    long long number = strtoll(text, &end, 10);

    if (end == text || *end != '\0' || errno != 0 || number < 1 || number > INT_MAX) {
        return 0;
    }

    *value = (int) number;
    return 1;
}

static int parse(char* line, Command* command) {
    char* tokens[MAX_TOKENS];
    int count = 0;

    for (char* token = strtok(line, SEPARATORS); token != NULL; token = strtok(NULL, SEPARATORS)) {
        if (count == MAX_TOKENS) {
            return 0;
        }
        tokens[count++] = token;
    }

    if (count == 1 && strcmp(tokens[0], "0") == 0) {
        command->code = 0;
        return 1;
    }

    if (count == 4 && strcmp(tokens[0], "1") == 0) {
        command->code = 1;
        return to_float(tokens[1], &command->A) && to_float(tokens[2], &command->B) &&
               to_float(tokens[3], &command->e) && command->e > 0 &&
               fabs((double) command->B - command->A) / command->e <= MAX_STEPS;
    }

    if (count == 2 && strcmp(tokens[0], "2") == 0) {
        command->code = 2;
        return to_natural(tokens[1], &command->K);
    }

    return 0;
}

int read_command(Command* command) {
    char line[256];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (line[strspn(line, SEPARATORS)] == '\0') {
            continue;
        }

        if (parse(line, command)) {
            return 1;
        }

        printf("Wrong input. Use: 0 | 1 A B e (e > 0, (B - A) / e <= 1e9) | 2 K (natural K)\n");
    }

    return 0;
}
