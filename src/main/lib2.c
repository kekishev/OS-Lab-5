#include <math.h>

#define CONTRACTS_EXPORTS
#include "contracts.h"

float SinIntegral(float A, float B, float e) {
    if (A > B) {
        return -SinIntegral(B, A, e);
    }

    long long steps = (long long) ceil(((double) B - A) / e);
    double sum = 0.0;

    for (long long i = 0; i < steps; i++) {
        double left = A + i * (double) e;
        double right = fmin(left + e, B);
        sum += (sin(left) + sin(right)) / 2.0 * (right - left);
    }

    return (float) sum;
}

float Pi(int K) {
    double product = 1.0;

    for (long long n = 1; n <= K; n++) {
        double square = 4.0 * (double) n * (double) n;
        product *= square / (square - 1.0);
    }

    return (float) (2.0 * product);
}
