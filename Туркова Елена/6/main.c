#define _CRT_SECURE_NO_WARNINGS
#include <math.h>
#include <stdio.h>
#include <locale.h>

/* Очистка остатка строки после scanf, чтобы не ловить лишний '\n' */
static void clear_stdin(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

/* Коэффициент k-го члена ряда (упрощённый вариант для примера) */
static double sin_coeff(int k) {
    /* Для sin(x) нечётные степени: x^(2k+1) / (2k+1)! */
    (void)k;
    return 1.0;
}

static double cos_coeff(int k) {
    (void)k;
    return 1.0;
}

static double exp_coeff(int k) {
    (void)k;
    return 1.0;
}

static double my_func_coeff(int k) {
    (void)k;
    return 1.0;
}

/* Оценка погрешности на k-м шаге (заглушка / базовая оценка) */
static double simple_err(int k) {
    (void)k;
    return 0.0;
}

/* Подсчёт ряда Тейлора для sin(x) */
static double calc_sin_taylor(double x, double eps, int max_n, int* steps_out) {
    double term = x;
    double sum = term;
    int steps = 1;

    for (int k = 1; k < max_n; k++) {
        if (fabs(term) < eps) {
            break;
        }
        term = -term * x * x / ((2 * k) * (2 * k + 1));
        sum += term;
        steps++;
    }

    *steps_out = steps;
    return sum;
}

static double calc_cos_taylor(double x, double eps, int max_n, int* steps_out) {
    double term = 1.0;
    double sum = term;
    int steps = 1;

    for (int k = 1; k < max_n; k++) {
        if (fabs(term) < eps) {
            break;
        }
        term = -term * x * x / ((2 * k - 1) * (2 * k));
        sum += term;
        steps++;
    }

    *steps_out = steps;
    return sum;
}

static double calc_exp_taylor(double x, double eps, int max_n, int* steps_out) {
    double term = 1.0;
    double sum = term;
    int steps = 1;

    for (int k = 1; k < max_n; k++) {
        if (fabs(term) < eps) {
            break;
        }
        term = term * x / k;
        sum += term;
        steps++;
    }

    *steps_out = steps;
    return sum;
}

/* Пример уникальной функции: sh(x) — замените на свою по номеру в группе */
static double calc_sh_taylor(double x, double eps, int max_n, int* steps_out) {
    double term = x;
    double sum = term;
    int steps = 1;

    for (int k = 1; k < max_n; k++) {
        if (fabs(term) < eps) {
            break;
        }
        term = term * x * x / ((2 * k) * (2 * k + 1));
        sum += term;
        steps++;
    }

    *steps_out = steps;
    return sum;
}

struct func_item {
    const char* name;
    double (*ref_fn)(double);
    double (*taylor_fn)(double, double, int, int*);
    double (*coeff_fn)(int);
    double (*err_fn)(int);
};

static void run_mode1(struct func_item* item, double x) {
    double eps;
    int n;
    int ok;

    printf("Точность (>= 0.000001): ");
    ok = scanf("%lf", &eps);
    clear_stdin();
    if (ok != 1 || eps < 0.000001) {
        printf("Некорректная точность\n");
        return;
    }

    printf("Число слагаемых N (1..1000): ");
    ok = scanf("%d", &n);
    clear_stdin();
    if (ok != 1 || n < 1 || n > 1000) {
        printf("Некорректное N\n");
        return;
    }

    int used = 0;
    double est = item->taylor_fn(x, eps, n, &used);
    double ref = item->ref_fn(x);
    double diff = fabs(est - ref);

    printf("Эталон: %.10f\n", ref);
    printf("Оценка: %.10f\n", est);
    printf("Разница: %.10f\n", diff);
    printf("Слагаемых: %d\n", used);
}

static void run_mode2(struct func_item* item, double x) {
    int nmax;
    int ok;

    printf("Число экспериментов NMax (1..25): ");
    ok = scanf("%d", &nmax);
    clear_stdin();
    if (ok != 1 || nmax < 1 || nmax > 25) {
        printf("Некорректное NMax\n");
        return;
    }

    double ref = item->ref_fn(x);
    printf("Эталон: %.10f\n", ref);
    printf("N\tОценка\t\tРазница\n");

    for (int k = 1; k <= nmax; k++) {
        int used = 0;
        /* Большой eps, чтобы не обрывало раньше k шагов при проверке таблицы */
        double est = item->taylor_fn(x, 0.0, k, &used);
        printf("%d\t%.10f\t%.10f\n", k, est, fabs(est - ref));
    }
}

int main(void) {
    setlocale(LC_ALL, "Russian");
    struct func_item funcs[4] = {
        {"sin", sin, calc_sin_taylor, sin_coeff,
simple_err},
        {"cos", cos, calc_cos_taylor, cos_coeff, simple_err},
        {"exp", exp, calc_exp_taylor, exp_coeff, simple_err},
        {"sh",  sinh, calc_sh_taylor, my_func_coeff, simple_err}
    };

    int mode = 0;
    int f_idx = 0;
    double x = 0.0;
    int res;

    printf("Режим (1 - разовый, 2 - серия): ");
    res = scanf("%d", &mode);
    clear_stdin();
    if (res != 1 || (mode != 1 && mode != 2)) {
        printf("Ошибка ввода режима\n");
        return 1;
    }

    printf("Функция (1 - %s, 2 - %s, 3 - %s, 4 - %s): ",
        funcs[0].name, funcs[1].name, funcs[2].name, funcs[3].name);
    res = scanf("%d", &f_idx);
    clear_stdin();
    if (res != 1 || f_idx < 1 || f_idx > 4) {
        printf("Ошибка выбора функции\n");
        return 1;
    }

    printf("Точка x: ");
    res = scanf("%lf", &x);
    clear_stdin();
    if (res != 1) {
        printf("Ошибка ввода x\n");
        return 1;
    }

    if (mode == 1) {
        run_mode1(&funcs[f_idx - 1], x);
    }
    else {
        run_mode2(&funcs[f_idx - 1], x);
    }

    return 0;
} 