#include <stdio.h>
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Тип указателя на функцию разложения в ряд Тейлора
typedef double (*TaylorFunc)(double x, double eps, int max_n, int *used_n);

// Эталонные функции (встроенные)
double ref_sin(double x) { return sin(x); }
double ref_cos(double x) { return cos(x); }
double ref_exp(double x) { return exp(x); }
double ref_sec(double x) { return 1.0 / cos(x); }

// 1. Ряд Тейлора для sin(x)
double taylor_sin(double x, double eps, int max_n, int *used_n) {
    double term = x;
    double sum = term;
    int count = 1;

    while (count < max_n && fabs(term) >= eps) {
        term = -term * x * x / ((2 * count) * (2 * count + 1));
        sum += term;
        count++;
    }
    *used_n = count;
    return sum;
}

// 2. Ряд Тейлора для cos(x)
double taylor_cos(double x, double eps, int max_n, int *used_n) {
    double term = 1.0;
    double sum = term;
    int count = 1;

    while (count < max_n && fabs(term) >= eps) {
        term = -term * x * x / ((2 * count - 1) * (2 * count));
        sum += term;
        count++;
    }
    *used_n = count;
    return sum;
}

// 3. Ряд Тейлора для exp(x)
double taylor_exp(double x, double eps, int max_n, int *used_n) {
    double term = 1.0;
    double sum = term;
    int count = 1;

    while (count < max_n && fabs(term) >= eps) {
        term = term * x / count;
        sum += term;
        count++;
    }
    *used_n = count;
    return sum;
}

// 4. Ряд Тейлора (Маклорена) для sec(x) через числа Эйлера E_{2k}
// Сходится при |x| < pi/2: sec(x) = sum_{k=0}^{\infty} (|E_{2k}| / (2k)!) * x^{2k}
double taylor_sec(double x, double eps, int max_n, int *used_n) {
    // Предвычисленные коэффициенты c_k = |E_{2k}| / (2k)! для k = 0..14
    // (для больших k вычисляются рекуррентно через предыдущие)
    double c[30];
    c[0] = 1.0;

    double sum = 1.0;
    double x2 = x * x;
    double x_pow = 1.0;
    int count = 1;

    while (count < max_n) {
        int k = count;
        if (k < 30) {
            // Рекуррентная формула для коэффициентов секанса:
            // c[k] = sum_{j=0}^{k-1} (-1)^{k-1-j} * c[j] / (2*(k-j))!
            double s = 0.0;
            double fact = 1.0;
            double sign = 1.0;
            for (int m = 1; m <= k; m++) {
                fact *= (2 * m - 1) * (2 * m);
                s += sign * c[k - m] / fact;
                sign = -sign;
            }
            c[k] = s;
        }
        x_pow *= x2;
        double term = (k < 30 ? c[k] : c[29]) * x_pow;
        sum += term;
        count++;
        if (fabs(term) < eps) break;
    }

    *used_n = count;
    return sum;
}

int main() {
    int mode, func_choice;
    double x;

    printf("Vyberite rezhim raboty:\n");
    printf("1 - Odnokratnyy raschet funkcii\n");
    printf("2 - Seriynyy eksperiment\n");
    printf("Vash vybor: ");
    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        printf("Oshibka: nevernyy rezhim!\n");
        return 1;
    }

    printf("\nVyberite funkciyu:\n");
    printf("1 - sin(x)\n");
    printf("2 - cos(x)\n");
    printf("3 - exp(x)\n");
    printf("4 - sec(x)\n");
    printf("Vash vybor: ");
    if (scanf("%d", &func_choice) != 1 || func_choice < 1 || func_choice > 4) {
        printf("Oshibka: nevernyy vybor funkcii!\n");
        return 1;
    }

    printf("\nVvedite tochku x: ");
    scanf("%lf", &x);

    if (func_choice == 4 && fabs(x) >= M_PI / 2.0) {
        printf("Oshibka: dlya sec(x) ryad skhoditsya tolko pri |x| < %.4f!\n", M_PI / 2.0);
        return 1;
    }

    // Указатели на выбранную функцию Тейлора и эталонную функцию
    TaylorFunc t_func = NULL;
    double (*r_func)(double) = NULL;

    switch (func_choice) {
        case 1: t_func = taylor_sin; r_func = ref_sin; break;
        case 2: t_func = taylor_cos; r_func = ref_cos; break;
        case 3: t_func = taylor_exp; r_func = ref_exp; break;
        case 4: t_func = taylor_sec; r_func = ref_sec; break;
    }

    double ref_val = r_func(x);

    if (mode == 1) {
        double eps;
        int n;
        printf("Vvedite tochnost (ot 0.000001 i bolshe): ");
        scanf("%lf", &eps);
        if (eps < 0.000001) {
            printf("Oshibka: tochnost dolzhna byt >= 0.000001!\n");
            return 1;
        }

        printf("Vvedite chislo elementov ryada N (ot 1 do 1000): ");
        scanf("%d", &n);
        if (n < 1 || n > 1000) {
            printf("Oshibka: N dolzhno byt ot 1 do 1000!\n");
            return 1;
        }

        int used_n = 0;
        double approx_val = t_func(x, eps, n, &used_n);
        double diff = fabs(approx_val - ref_val);

        printf("\n--- Rezultaty rascheta ---\n");
        printf("Etalonnoe znachenie:   %.10f\n", ref_val);
        printf("Vychislennaya ocenka:  %.10f\n", approx_val);
        printf("Raznica:               %.10f\n", diff);
        printf("Vychisleno slagaemykh: %d\n", used_n);

    } else {
        int n_max;
        printf("Vvedite chislo eksperimentov NMax (ot 1 do 25): ");
        scanf("%d", &n_max);
        if (n_max < 1 || n_max > 25) {
            printf("Oshibka: NMax dolzhno byt ot 1 do 25!\n");
            return 1;
        }

        printf("\nEtalonnoe znachenie: %.10f\n\n", ref_val);
        printf("%-10s | %-18s | %-18s\n", "Slagaemyh", "Ocenka", "Raznica");
        printf("----------------------------------------------------\n");

        for (int i = 1; i <= n_max; i++) {
            int used_n = 0;
            // Передаем eps = 0.0, чтобы ряд считался строго до i слагаемых
            double approx_val = t_func(x, 0.0, i, &used_n);
            double diff = fabs(approx_val - ref_val);
            printf("%-10d | %-18.10f | %-18.10f\n", i, approx_val, diff);
        }
    }

    return 0;
}
