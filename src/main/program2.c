#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdio.h>

#include "contracts.h"
#include "common/command.h"

static const char* const LIBRARIES[] = { "lib1.dll", "lib2.dll" };

typedef void (*Function)(void);

typedef struct {
    HMODULE handle;
    SinIntegralFunction sin_integral;
    PiFunction pi;
} Library;

static void load_library(const char* path, Library* library) {
    HMODULE handle = LoadLibraryA(path);
    Function sin_integral = (Function) GetProcAddress(handle, "SinIntegral");
    Function pi = (Function) GetProcAddress(handle, "Pi");

    library->handle = handle;
    library->sin_integral = (SinIntegralFunction) sin_integral;
    library->pi = (PiFunction) pi;
}

int main(void) {
    Library current;
    int index = 0;
    Command command;

    setvbuf(stdout, NULL, _IONBF, 0);

    load_library(LIBRARIES[index], &current);

    printf("Program 2: %s is loaded at runtime\n", LIBRARIES[index]);
    printf("Commands: 0 - switch the library, 1 A B e - SinIntegral(A, B, e), 2 K - Pi(K)\n");

    while (read_command(&command)) {
        switch (command.code) {
            case 0:
                FreeLibrary(current.handle);
                index = 1 - index;
                load_library(LIBRARIES[index], &current);
                printf("Switched to %s\n", LIBRARIES[index]);
                break;
            case 1:
                printf("SinIntegral(%g, %g, %g) = %.6f\n", command.A, command.B, command.e,
                       current.sin_integral(command.A, command.B, command.e));
                break;
            case 2:
                printf("Pi(%d) = %.6f\n", command.K, current.pi(command.K));
                break;
            default:
                break;
        }
    }

    FreeLibrary(current.handle);
    return 0;
}
