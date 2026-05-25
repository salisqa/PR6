#pragma once

#ifdef MATHLIBRARY_EXPORTS
#define MATHLIBRARY_API __declspec(dllexport)
#else
#define MATHLIBRARY_API __declspec(dllimport)
#endif

extern "C" {
    MATHLIBRARY_API double Add(double a, double b);
    MATHLIBRARY_API double Multiply(double a, double b);

    MATHLIBRARY_API double Subtract(double a, double b);
    MATHLIBRARY_API double Divide(double a, double b);
}