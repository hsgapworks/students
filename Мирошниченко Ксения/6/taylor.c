#include "taylor.h"
#include <math.h>

// ряд Тейлора для sin(x)
double my_sin(double x, double eps, int max_n, int* used) {
    double term = x;
    double sum = term;
    int n = 1;

    while (n < max_n && (eps < 0 || fabs(term) >= eps)) {
        term = -term * x * x / ((2 * n) * (2 * n + 1));
        sum += term;
        n++;
    }

    *used = n;
    return sum;
}

// ряд Тейлора для cos(x)
double my_cos(double x, double eps, int max_n, int* used) {
    double term = 1.0;
    double sum = term;
    int n = 1;

    while (n < max_n && (eps < 0 || fabs(term) >= eps)) {
        term = -term * x * x / ((2 * n - 1) * (2 * n));
        sum += term;
        n++;
    }

    *used = n;
    return sum;
}

// ряд Тейлора для exp(x)
double my_exp(double x, double eps, int max_n, int* used) {
    double term = 1.0;
    double sum = term;
    int n = 1;

    while (n < max_n && (eps < 0 || fabs(term) >= eps)) {
        term = term * x / n;
        sum += term;
        n++;
    }

    *used = n;
    return sum;
}

// ряд Тейлора для ch(x)
double my_ch(double x, double eps, int max_n, int* used) {
    double term = 1.0;
    double sum = term;
    int n = 1;

    while (n < max_n && (eps < 0 || fabs(term) >= eps)) {
        term = term * x * x / ((2 * n - 1) * (2 * n));
        sum += term;
        n++;
    }

    *used = n;
    return sum;
}