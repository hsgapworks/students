#include <stdio.h>
#include <math.h>

// Тип указателя на функцию расчёта ряда Тейлора
// Параметры: x, точность eps, макс. слагаемых max_n, указатель для записи числа использованных слагаемых
typedef double (*TaylorFunc)(double, double, int, int*);

// 1. sin(x)
double taylor_sin(double x, double eps, int max_n, int* used_n) {
    double sum = 0.0;
    double term = x;
    int n = 1;
    
    while (n <= max_n && fabs(term) >= eps) {
        sum += term;
        term = -term * x * x / ((2 * n) * (2 * n + 1));
        n++;
    }
    *used_n = n - 1;
    return sum;
}

// 2. cos(x)
double taylor_cos(double x, double eps, int max_n, int* used_n) {
    double sum = 0.0;
    double term = 1.0;
    int n = 1;
    
    while (n <= max_n && fabs(term) >= eps) {
        sum += term;
        term = -term * x * x / ((2 * n - 1) * (2 * n));
        n++;
    }
    *used_n = n - 1;
    return sum;
}

// 3. exp(x)
double taylor_exp(double x, double eps, int max_n, int* used_n) {
    double sum = 0.0;
    double term = 1.0;
    int n = 1;
    
    while (n <= max_n && fabs(term) >= eps) {
        sum += term;
        term = term * x / n;
        n++;
    }
    *used_n = n - 1;
    return sum;
}

// 4. Уникальная функция №1: tg(x) для |x| < pi/2
double taylor_tan(double x, double eps, int max_n, int* used_n) {
    // Коэффициенты разложения tg(x) по нечетным степеням x^(2k-1)
    double coeffs[] = {
        1.0, 
        1.0 / 3.0, 
        2.0 / 15.0, 
        17.0 / 315.0, 
        62.0 / 2835.0, 
        1382.0 / 155925.0, 
        21844.0 / 6081075.0, 
        929569.0 / 638512875.0
    };
    int max_coeffs = 8;
    
    double sum = 0.0;
    double x_pow = x;
    int n = 0;

    while (n < max_n && n < max_coeffs) {
        double term = coeffs[n] * x_pow;
        if (fabs(term) < eps && n > 0) break;
        sum += term;
        x_pow *= x * x;
        n++;
    }
    *used_n = n;
    return sum;
}

int main() {
    int mode, func_choice;
    double x;

    // Массивы указателей на функции (наши и стандартные из math.h)
    TaylorFunc taylor_funcs[] = {taylor_sin, taylor_cos, taylor_exp, taylor_tan};
    double (*std_funcs[])(double) = {sin, cos, exp, tan};

    printf("Выберите функцию:\n1 - sin(x)\n2 - cos(x)\n3 - exp(x)\n4 - tg(x)\nВаш выбор: ");
    scanf("%d", &func_choice);
    if (func_choice < 1 || func_choice > 4) {
        printf("Неверный выбор функции.\n");
        return 1;
    }
    func_choice--; // перевод в индекс массива (0..3)

    printf("Введите точку x: ");
    scanf("%lf", &x);

    if (func_choice == 3 && fabs(x) >= 1.570796) {
        printf("Внимание: ряд для tg(x) сходится только при |x| < pi/2 (~1.57)!\n");
    }

    printf("Выберите режим работы:\n1 - Однократный расчет\n2 - Серийный эксперимент\nВаш выбор: ");
    scanf("%d", &mode);

    double exact = std_funcs[func_choice](x);

    if (mode == 1) {
        double eps;
        int max_n, used_n = 0;
        printf("Введите точность (>= 0.000001): ");
        scanf("%lf", &eps);
        printf("Введите число элементов ряда N (1..1000): ");
        scanf("%d", &max_n);

        double approx = taylor_funcs[func_choice](x, eps, max_n, &used_n);
        printf("\nЭталонное значение: %.8f\n", exact);
        printf("Вычисленная оценка: %.8f\n", approx);
        printf("Разница:            %.8f\n", fabs(exact - approx));
        printf("Вычислено слагаемых: %d\n", used_n);

    } else if (mode == 2) {
        int n_max, used_n = 0;
        printf("Введите число экспериментов NMax (1..25): ");
        scanf("%d", &n_max);

        printf("\nЭталонное значение: %.8f\n\n", exact);
        printf("%-12s | %-18s | %-18s\n", "Слагаемых", "Оценка", "Разница");
        printf("----------------------------------------------------\n");

        for (int i = 1; i <= n_max; i++) {
            // Передаем eps = 0.0, чтобы цикл шел строго до i слагаемых
            double approx = taylor_funcs[func_choice](x, 0.0, i, &used_n);
            printf("%-12d | %-18.8f | %-18.8f\n", i, approx, fabs(exact - approx));
        }
    } else {
        printf("Неверный режим.\n");
    }

    return 0;
}
