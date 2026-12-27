#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include "taylor.h"

// выбор функции через указатели
int choose_function(TaylorFunc* t_func, MathFunc* m_func) {
    int f;
    printf("\nВыберите функцию:\n");
    printf("1 - sin(x)\n");
    printf("2 - cos(x)\n");
    printf("3 - exp(x)\n");
    printf("4 - ch(x)\n");
    printf("Выбор: ");
    scanf("%d", &f);

    if (f == 1) {
        *t_func = my_sin;
        *m_func = sin;
        return 1;
    }
    if (f == 2) {
        *t_func = my_cos;
        *m_func = cos;
        return 1;
    }
    if (f == 3) {
        *t_func = my_exp;
        *m_func = exp;
        return 1;
    }
    if (f == 4) {
        *t_func = my_ch;
        *m_func = cosh;
        return 1;
    }

    printf("Неверный номер функции\n");
    return 0;
}

// режим 1: однократный расчет
void run_mode1(TaylorFunc t_func, MathFunc m_func) {
    double x, eps;
    int n;

    printf("Введите x: ");
    scanf("%lf", &x);

    printf("Введите точность (от 0.000001): ");
    scanf("%lf", &eps);
    if (eps < 0.000001) {
        printf("Точность должна быть не меньше 0.000001\n");
        return;
    }

    printf("Введите число слагаемых N (от 1 до 1000): ");
    scanf("%d", &n);
    if (n < 1 || n > 1000) {
        printf("N должно быть от 1 до 1000\n");
        return;
    }

    int used = 0;
    double approx = t_func(x, eps, n, &used);
    double exact = m_func(x);
    double diff = fabs(approx - exact);

    printf("\nЭталонное значение: %.10lf\n", exact);
    printf("Вычисленное значение: %.10lf\n", approx);
    printf("Разница: %.10lf\n", diff);
    printf("Вычислено слагаемых: %d\n", used);
}

// режим 2: серийный эксперимент
void run_mode2(TaylorFunc t_func, MathFunc m_func) {
    double x;
    int n_max;

    printf("Введите x: ");
    scanf("%lf", &x);

    printf("Введите число экспериментов NMax (от 1 до 25): ");
    scanf("%d", &n_max);
    if (n_max < 1 || n_max > 25) {
        printf("NMax должно быть от 1 до 25\n");
        return;
    }

    double exact = m_func(x);
    printf("\nЭталонное значение: %.10lf\n\n", exact);
    printf("%-12s %-20s %-20s\n", "Слагаемых", "Оценка", "Разница");

    for (int k = 1; k <= n_max; k++) {
        int used = 0;
        double approx = t_func(x, -1.0, k, &used); // -1 чтобы считать ровно k слагаемых
        double diff = fabs(approx - exact);
        printf("%-12d %-20.10lf %-20.10lf\n", k, approx, diff);
    }
}

int main() {
    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C"); // чтобы дробные числа вводились через точку

    int mode = -1;
    while (mode != 0) {
        printf("\nРежим работы:\n");
        printf("1 - Однократный расчет\n");
        printf("2 - Серийный эксперимент\n");
        printf("0 - Выход\n");
        printf("Выбор: ");
        scanf("%d", &mode);

        if (mode == 0) {
            break;
        }
        if (mode != 1 && mode != 2) {
            printf("Неверный режим\n");
            continue;
        }

        TaylorFunc t_func = NULL;
        MathFunc m_func = NULL;

        if (!choose_function(&t_func, &m_func)) {
            continue;
        }

        if (mode == 1) {
            run_mode1(t_func, m_func);
        }
        else {
            run_mode2(t_func, m_func);
        }
    }

    return 0;
}