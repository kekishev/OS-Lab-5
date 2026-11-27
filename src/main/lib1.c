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
        sum += sin((left + right) / 2.0) * (right - left);
    }

    return (float) sum;
}

float Pi(int K) {
    double sum = 0.0;

    for (int n = 0; n < K; n++) {
        double term = 1.0 / (2.0 * n + 1.0);
        sum += (n % 2 == 0) ? term : -term;
    }

    return (float) (4.0 * sum);
}
