#pragma once

#ifdef CONTRACTS_EXPORTS
#define CONTRACT __declspec(dllexport)
#else
#define CONTRACT __declspec(dllimport)
#endif

CONTRACT float SinIntegral(float A, float B, float e);
CONTRACT float Pi(int K);

typedef float (*SinIntegralFunction)(float A, float B, float e);
typedef float (*PiFunction)(int K);
