#include <math.h>

#define CONTRACTS_EXPORTS
#include "contracts.h"

// Middle rectangles
float SinIntegral(float A, float B, float e) {
    long long steps = (long long) ceil(((double) B - A) / e);
    double sum = 0.0;

    for (long long i = 0; i < steps; i++) {
        double x_left = A + i * (double) e;
        double x_right = fmin(x_left + e, B);
        double h = sin((x_left + x_right) / 2.0);
        sum += h * (x_right - x_left);
    }

    return (float) sum;
}

float Pi(int K) {
    double sum = 0.0;

    for (int n = 0; n < K; n++) {
        double member_of_series = 1.0 / (2.0 * ((double) n) + 1.0);
        sum += (n % 2 == 0) ? member_of_series : (-1) * member_of_series;
    }

    return (float) (4.0 * sum);
}
