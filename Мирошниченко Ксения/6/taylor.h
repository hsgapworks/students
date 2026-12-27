#ifndef TAYLOR_H
#define TAYLOR_H

// типы указателей на функции
typedef double (*TaylorFunc)(double x, double eps, int max_n, int* used);
typedef double (*MathFunc)(double x);

double my_sin(double x, double eps, int max_n, int* used);
double my_cos(double x, double eps, int max_n, int* used);
double my_exp(double x, double eps, int max_n, int* used);
double my_ch(double x, double eps, int max_n, int* used);

#endif