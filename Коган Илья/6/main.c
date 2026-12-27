#include <stdio.h>
#include <math.h>

typedef double (*TaylorFunction)(double, int);
typedef double (*ReferenceFunction)(double);

double sin_taylor(double x, int n) {
    double sum = 0.0;
    double term = x;
    for (int k = 0; k < n; k++) {
        sum += term;
        term *= -x * x / ((2.0 * k + 2) * (2.0 * k + 3));
    }
    return sum;
}

double cos_taylor(double x, int n) {
    double sum = 0.0;
    double term = 1.0;
    for (int k = 0; k < n; k++) {
        sum += term;
        term *= -x * x / ((2.0 * k + 1) * (2.0 * k + 2));
    }
    return sum;
}

double exp_taylor(double x, int n) {
    double sum = 0.0;
    double term = 1.0;
    for (int k = 0; k < n; k++) {
        sum += term;
        term *= x / (k + 1);
    }
    return sum;
}

double ln_one_plus_x_taylor(double x, int n) {
    double sum = 0.0;
    double power = x;
    for (int k = 1; k <= n; k++) {
        if (k % 2 == 1) sum += power / k;
        else sum -= power / k;
        power *= x;
    }
    return sum;
}

double reference_sin(double x) { return sin(x); }
double reference_cos(double x) { return cos(x); }
double reference_exp(double x) { return exp(x); }
double reference_ln_one_plus_x(double x) { return log(1.0 + x); }

int read_int(int min, int max) {
    int value;
    while (1) {
        if (scanf("%d", &value) == 1 && value >= min && value <= max) return value;
        printf("Введите целое число от %d до %d: ", min, max);
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
}

double read_double(void) {
    double value;
    while (scanf("%lf", &value) != 1) {
        printf("Введите число: ");
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    return value;
}

void choose_function(int *choice, double *x, TaylorFunction *taylor, ReferenceFunction *reference) {
    printf("\nВыберите функцию:\n");
    printf("1 - sin(x)\n2 - cos(x)\n3 - exp(x)\n4 - ln(1+x)\nВаш выбор: ");
    *choice = read_int(1, 4);

    TaylorFunction taylor_functions[4] = {sin_taylor, cos_taylor, exp_taylor, ln_one_plus_x_taylor};
    ReferenceFunction reference_functions[4] = {reference_sin, reference_cos, reference_exp, reference_ln_one_plus_x};
    *taylor = taylor_functions[*choice - 1];
    *reference = reference_functions[*choice - 1];

    printf("Введите x: ");
    *x = read_double();
    if (*choice == 4) {
        while (*x <= -1.0 || *x > 1.0) {
            printf("Для этой функции нужно -1 < x <= 1. Введите x ещё раз: ");
            *x = read_double();
        }
    }
}

void one_calculation(void) {
    int choice;
    double x;
    TaylorFunction taylor;
    ReferenceFunction reference_function;
    choose_function(&choice, &x, &taylor, &reference_function);

    printf("Введите точность (не меньше 0.000001): ");
    double precision = read_double();
    while (precision < 0.000001) {
        printf("Точность должна быть не меньше 0.000001: ");
        precision = read_double();
    }

    printf("Максимальное число слагаемых (1-1000): ");
    int max_terms = read_int(1, 1000);
    double reference = reference_function(x);
    double result = 0.0;
    double difference = 0.0;
    int used = 0;

    for (int n = 1; n <= max_terms; n++) {
        result = taylor(x, n);
        difference = fabs(result - reference);
        used = n;
        if (difference <= precision) break;
    }

    printf("Точное значение: %.12f\n", reference);
    printf("Значение по ряду: %.12f\n", result);
    printf("Разница: %.12e\n", difference);
    printf("Вычислено слагаемых: %d\n", used);
    if (difference <= precision) printf("Нужная точность достигнута.\n");
    else printf("Достигнуто максимальное число слагаемых.\n");
}

void series_experiment(void) {
    int choice;
    double x;
    TaylorFunction taylor;
    ReferenceFunction reference_function;
    choose_function(&choice, &x, &taylor, &reference_function);

    printf("Число экспериментов (1-25): ");
    int count = read_int(1, 25);
    double reference = reference_function(x);

    printf("Точное значение: %.12f\n", reference);
    printf("Слагаемых\tПриближение\t\tРазница\n");
    for (int n = 1; n <= count; n++) {
        double result = taylor(x, n);
        printf("%d\t%.12f\t%.6e\n", n, result, fabs(result - reference));
    }
}

int main(void) {
    int mode;
    while (1) {
        printf("\nВычисление функций рядом Тейлора\n");
        printf("1 - один расчёт\n2 - серия расчётов\n3 - выход\nВаш выбор: ");
        mode = read_int(1, 3);
        if (mode == 1) one_calculation();
        else if (mode == 2) series_experiment();
        else break;
    }
    return 0;
}
