#include <stdio.h>
#include <math.h>
#include <float.h>

#define PI_2 6.283185307179586 /* период sin и cos: 2*pi */

typedef double (*coef_func)(int);              /* коэффициент i-го слагаемого */
typedef int    (*degree_func)(int);            /* степень i-го слагаемого */
typedef double (*precision_func)(double, int); /* остаток после i слагаемых */

/* ---------- коэффициенты и степени (только ненулевые слагаемые) ---------- */

double sin_coef(int i) { return (i % 2 == 0) ? 1.0 : -1.0; }
int    sin_degree(int i) { return 2 * i + 1; }

double cos_coef(int i) { return (i % 2 == 0) ? 1.0 : -1.0; }
int    cos_degree(int i) { return 2 * i; }

double exp_coef(int i) { (void)i; return 1.0; }
int    exp_degree(int i) { return i; }

/* x^N / N! рекуррентно: без факториалов, double с первого шага.
   Знак x сохраняется — это нужно для exp при x < 0. */
double pow_factorial(double x, int N)
{
    double p = 1.0;
    for (int i = 1; i <= N; i++)
        p *= x / i;
    return p;
}

/* остаток после i слагаемых: первый опущенный НЕнулевой член */

double sin_precision(double x, int i)
{
    return pow_factorial(fabs(x), sin_degree(i)); /* знакочередующийся ряд */
}

double cos_precision(double x, int i)
{
    return pow_factorial(fabs(x), cos_degree(i));
}

double exp_precision(double x, int i)
{
    if (x < 0) /* при x < 0 ряд знакочередующийся, остаток не больше члена */
        return pow_factorial(fabs(x), i);

    double next = pow_factorial(x, i); /* первый опущенный член |x|^i/i! */
    double q = x / (i + 2.0);          /* отношение следующего члена к нему */

    if (q >= 1.0)                      /* члены ещё растут — рано останавливаться */
        return DBL_MAX;

    return next / (1.0 - q);           /* остаток <= сумма геометрической прогрессии */
}

/* общий механизм: сумма Nmax слагаемых coef(i)*x^degree(i)/degree(i)!
   при stop_on_precision останавливается, когда остаток <= точности */
double taylor(coef_func coef, degree_func degree, precision_func precision,
              double x, int Nmax, double user_precision,
              int* terms_used, int stop_on_precision)
{
    double sum = 0.0;

    for (int i = 0; i < Nmax; i++)
    {
        sum += coef(i) * pow_factorial(x, degree(i));
        ++(*terms_used); /* все слагаемые ненулевые, счёт честный */

        if (stop_on_precision && precision(x, i + 1) <= user_precision)
            break;
    }
    return sum;
}

/* arccos(x) = pi/2 - arcsin(x); ряд сходится при |x| <= 1
   член_k = член_(k-1) * x^2 * (2k-1)^2 / (2k*(2k+1)) — факториалы не нужны
   для x < 0: arccos(x) = pi - arccos(-x) */
double taylor_arccos(double x, double eps, int Nmax, int* terms_used)
{
    double a = fabs(x);
    double sum = M_PI / 2.0;
    double term = a;

    for (int i = 0; i < Nmax; i++)
    {
        sum -= term;
        ++(*terms_used);

        double next = term * a * a * (2.0 * i + 1) * (2.0 * i + 1)
                              / (2.0 * (i + 1) * (2.0 * i + 3));

        /* остаток <= next / (1 - a^2) — сумма геометрической прогрессии */
        if (a < 1.0 && next / (1.0 - a * a) <= eps)
            break;

        term = next;
    }

    return (x < 0) ? M_PI - sum : sum;
}

/* ---------- ввод с переспрашиванием (вместо смерти на ошибке) ---------- */

int read_int(const char* prompt, int lo, int hi, int* value)
{
    while (1)
    {
        int ok, ch;
        printf("%s", prompt);
        ok = scanf("%d", value);

        while ((ch = getchar()) != '\n' && ch != EOF) { }
        if (ch == EOF)
            return 0;

        if (ok != 1 || *value < lo || *value > hi)
        {
            printf("Wrong data\n");
            continue;
        }
        return 1;
    }
}

int read_double(const char* prompt, double lo, double hi, double* value)
{
    while (1)
    {
        int ok, ch;
        printf("%s", prompt);
        ok = scanf("%lf", value);

        while ((ch = getchar()) != '\n' && ch != EOF) { }
        if (ch == EOF)
            return 0;

        if (ok != 1 || *value < lo || *value > hi)
        {
            printf("Wrong data\n");
            continue;
        }
        return 1;
    }
}

int main()
{
    double (*reference_funcs[4])(double) = { sin, cos, exp, acos };
    coef_func      coef_funcs[4]         = { sin_coef, cos_coef, exp_coef, NULL };
    degree_func    degree_funcs[4]       = { sin_degree, cos_degree, exp_degree, NULL };
    precision_func precision_funcs[4]    = { sin_precision, cos_precision, exp_precision, NULL };

    int mode;
    if (!read_int("Choouse mode:\n0.Single calculation\n1.Series experiment\nYour choice: ",
                  0, 1, &mode))
        return 1;

    int index;
    if (!read_int("Choose function:\n0.sin\n1.cos\n2.exp\n3.arccos\nYour choice: ",
                  0, 3, &index))
        return 1;

    double x;
    if (index == 3)
    {
        if (!read_double("Enter x (from -1 to 1): ", -1.0, 1.0, &x))
            return 1;
    }
    else
    {
        if (!read_double("Enter x: ", -DBL_MAX, DBL_MAX, &x))
            return 1;

        if (index == 0 || index == 1)
            x = fmod(x, PI_2); /* приведение аргумента по периоду 2*pi */
    }

    double reference = reference_funcs[index](x); /* эталон от исходного x */

    if (mode == 0) /* однократный расчет */
    {
        double precision;
        if (!read_double("Enter required precision (from 0.000001 and more): ",
                         0.000001, DBL_MAX, &precision))
            return 1;

        int N;
        if (!read_int("Enter the maximum number of terms (from 1 to 1000): ",
                      1, 1000, &N))
            return 1;

        if (index == 3 && fabs(x) > 0.99)
            printf("Vnimanie: pri |x| blizkom k 1 ryad shoditsya medlenno\n");

        int terms_used = 0;
        double result;

        if (index == 3)
            result = taylor_arccos(x, precision, N, &terms_used);
        else if (index == 2 && x < 0)
        {
            /* e^(-a) = 1 / e^a: считаем ряд для a > 0 и берём обратную величину */
            result = taylor(exp_coef, exp_degree, exp_precision,
                            fabs(x), N, precision, &terms_used, 1);
            result = 1.0 / result;
        }
        else
            result = taylor(coef_funcs[index], degree_funcs[index],
                            precision_funcs[index], x, N, precision,
                            &terms_used, 1);

        printf("Reference value: %.10f\n", reference);
        printf("Taylor approximation: %.10f\n", result);
        printf("Diff: %.10f\n", fabs(result - reference));
        printf("Terms used: %d\n", terms_used);
    }
    else /* серийный эксперимент */
    {
        int Nmax;
        if (!read_int("Enter the maximum number of terms (from 1 to 25): ",
                      1, 25, &Nmax))
            return 1;

        printf("Reference value: %.10f\n", reference);
        printf("Terms | Approximation | Diff\n");

        for (int n = 1; n <= Nmax; n++)
        {
            int terms_used = 0;
            double result;

            if (index == 3)
                result = taylor_arccos(x, 0.0, n, &terms_used);
            else if (index == 2 && x < 0)
            {
                result = taylor(exp_coef, exp_degree, exp_precision,
                                fabs(x), n, 0.0, &terms_used, 0);
                result = 1.0 / result;
            }
            else
                result = taylor(coef_funcs[index], degree_funcs[index],
                                precision_funcs[index], x, n, 0.0,
                                &terms_used, 0);

            printf("%5d | %.10f | %.10f\n", terms_used, result,
                   fabs(result - reference));
        }
    }

    return 0;
}
