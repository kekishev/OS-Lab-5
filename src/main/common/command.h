#pragma once

typedef struct {
    int code;
    float A;
    float B;
    float e;
    int K;
} Command;

int read_command(Command* command);
