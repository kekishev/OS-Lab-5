#include <stdio.h>

#include "contracts.h"
#include "common/command.h"

int main(void) {
    Command command;

    setvbuf(stdout, NULL, _IONBF, 0);

    printf("Program 1: lib1.dll is linked at compile time\n");
    printf("Commands: 1 A B e - SinIntegral(A, B, e), 2 K - Pi(K)\n");

    while (read_command(&command)) {
        switch (command.code) {
            case 0:
                printf("Program 1 cannot switch libraries\n");
                break;
            case 1:
                printf("SinIntegral(%g, %g, %g) = %.6f\n", command.A, command.B, command.e,
                       SinIntegral(command.A, command.B, command.e));
                break;
            case 2:
                printf("Pi(%d) = %.6f\n", command.K, Pi(command.K));
                break;
            default:
                break;
        }
    }

    return 0;
}
