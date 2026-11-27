#include <math.h>

#define CONTRACTS_EXPORTS
#include "contracts.h"

float SinIntegral(float A, float B, float e) {
    long long steps = (long long) ceil(((double) B - A) / e);
    double sum = 0.0;

    for (long long i = 0; i < steps; i++) {
        double x_left = A + i * (double) e;
        double x_right = fmin(x_left + e, B);
        double h = (sin(x_left) + sin(x_right)) / 2.0;
        sum += h * (x_right - x_left);
    }

    return (float) sum;
}

float Pi(int K) {
    double half_pi = 1.0;

    for (long long n = 1; n <= K; n++) {
        double member_of_expression = 4.0 * (double) n * (double) n;
        half_pi *= member_of_expression / (member_of_expression - 1.0);
    }

    return (float) (2.0 * half_pi);
}
