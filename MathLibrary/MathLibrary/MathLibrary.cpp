#include "MathLibrary.h"
#include <stdexcept>

double Add(double a, double b) {
    return a + b;
}

double Multiply(double a, double b) {
    return a * b;
}

double Subtract(double a, double b) {
    return a - b;
}

double Divide(double a, double b) {
    if (b == 0) {
        throw std::runtime_error("Попытка деления на 0!");
    }
    return a / b;
}