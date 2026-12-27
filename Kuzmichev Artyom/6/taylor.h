#ifndef TAYLOR_H
#define TAYLOR_H

struct TaylorRes {
    double reference;
    double sum;
    int n;
};

struct TaylorRes TaylorSin(double x0, double accuracy, int elements, char printall);
struct TaylorRes TaylorCos(double x0, double accuracy, int elements, char printall);
struct TaylorRes TaylorExp(double x0, double accuracy, int elements, char printall);
struct TaylorRes TaylorAsinh(double x0, double accuracy, int elements, char printall);

#endif
