
#include <stdio.h>      // Ввод и вывод данных.
#include <stdlib.h>     // Преобразование строк в числа.
#include <string.h>     // Работа со строками.
#include <ctype.h>      // Проверка символов.
#include <math.h>       // Математические функции.
#include <errno.h>      // Проверка ошибок преобразования.
#include <float.h>      // Константы вещественных чисел.
#include <limits.h>     // Границы целых чисел.


// ============================================================
// 1. КОНСТАНТЫ ПРОГРАММЫ
// ============================================================

// Максимальная длина строки пользовательского ввода.
#define MAX_INPUT 128

// Минимальная точность, разрешённая по условию.
#define MIN_EPSILON 0.000001

// Максимальное количество слагаемых в режиме 1.
#define MAX_TERMS 1000

// Максимальное количество экспериментов в режиме 2.
#define MAX_EXPERIMENTS 25

// Ограничение аргумента для sin, cos и exp.
#define MAX_ARGUMENT 100.0


// ============================================================
// 2. ТИПЫ УКАЗАТЕЛЕЙ НА ФУНКЦИИ
// ============================================================

// Указатель на функцию эталонного вычисления.
// Принимает число double и возвращает double.
typedef double (*ExactFunction)(double);

// Указатель на функцию первого слагаемого.
typedef double (*FirstTermFunction)(double);

// Указатель на функцию следующего слагаемого.
// Аргументы: x, предыдущее слагаемое, индекс.
typedef double (*NextTermFunction)(double, double, int);

// Указатель на функцию оценки остатка ряда.
// Она оценивает ошибку после добавления текущего слагаемого.
typedef double (*RemainderFunction)(
    double, double, double, int
);


// ============================================================
// 3. СТРУКТУРА МАТЕМАТИЧЕСКОЙ ФУНКЦИИ
// ============================================================

// В структуре храним всю информацию о каждой функции.
// Благодаря этому один алгоритм сможет работать
// с разными математическими функциями.

typedef struct {

    const char *name;

    ExactFunction exact;

    FirstTermFunction first_term;

    NextTermFunction next_term;

    RemainderFunction remainder;

} FunctionInfo;


// ============================================================
// 4. МАТЕМАТИЧЕСКИЕ ФУНКЦИИ: SIN(X)
// ============================================================

// Эталонное значение синуса.
double exact_sin(double x)
{
    return sin(x);
}

// Первое слагаемое ряда синуса.
double first_sin(double x)
{
    return x;
}

// Следующее слагаемое синуса:
//
// a(k+1) = -a(k) * x^2 / ((2k+2)(2k+3))

double next_sin(double x, double previous, int k)
{
    double denominator =
        (2.0 * k + 2.0) * (2.0 * k + 3.0);

    return -previous * x * x / denominator;
}

// Оценка остатка ряда синуса.
//
// Ряд знакопеременный.
// Если следующие слагаемые уменьшаются,
// модуль первого пропущенного слагаемого
// ограничивает остаток ряда.

double remainder_sin(
    double x,
    double previous,
    double next,
    int next_index)
{
    (void)x;
    (void)next_index;

    if (fabs(next) <= fabs(previous)) {
        return fabs(next);
    }

    return INFINITY;
}


// ============================================================
// 5. МАТЕМАТИЧЕСКИЕ ФУНКЦИИ: COS(X)
// ============================================================

// Эталонное значение косинуса.
double exact_cos(double x)
{
    return cos(x);
}

// Первое слагаемое косинуса.
double first_cos(double x)
{
    (void)x;

    return 1.0;
}

// Следующее слагаемое косинуса:
//
// a(k+1) = -a(k) * x^2 / ((2k+1)(2k+2))

double next_cos(double x, double previous, int k)
{
    double denominator =
        (2.0 * k + 1.0) * (2.0 * k + 2.0);

    return -previous * x * x / denominator;
}

// Оценка остатка ряда косинуса.
double remainder_cos(
    double x,
    double previous,
    double next,
    int next_index)
{
    (void)x;
    (void)next_index;

    if (fabs(next) <= fabs(previous)) {
        return fabs(next);
    }

    return INFINITY;
}


// ============================================================
// 6. МАТЕМАТИЧЕСКИЕ ФУНКЦИИ: EXP(X)
// ============================================================

// Эталонное значение экспоненты.
double exact_exp(double x)
{
    return exp(x);
}

// Первое слагаемое экспоненты.
double first_exp(double x)
{
    (void)x;

    return 1.0;
}

// Следующее слагаемое:
//
// a(k+1) = a(k) * x / (k+1)

double next_exp(double x, double previous, int k)
{
    return previous * x / (k + 1.0);
}

// Оценка остатка ряда экспоненты.
//
// В отличие от синуса и косинуса,
// ряд экспоненты не является знакопеременным
// при положительном x.
//
// Поэтому используем оценку через геометрическую прогрессию.
//
// Если отношение последующих слагаемых меньше единицы,
// остаток можно ограничить сверху.

double remainder_exp(
    double x,
    double previous,
    double next,
    int next_index)
{
    (void)previous;

    double ratio =
        fabs(x) / (next_index + 1.0);

    if (ratio >= 1.0) {
        return INFINITY;
    }

    return fabs(next) / (1.0 - ratio);
}


// ============================================================
// 7. МАТЕМАТИЧЕСКИЕ ФУНКЦИИ: ARCTAN(X)
// ============================================================

// Эталонное значение арктангенса.
double exact_atan(double x)
{
    return atan(x);
}


// Функция преобразования аргумента арктангенса.
//
// Используем тождество:
//
// atan(x) = 2 * atan(x / (1 + sqrt(1 + x^2)))
//
// Повторяем преобразование, пока аргумент
// не станет достаточно маленьким.
//
// Это ускоряет сходимость ряда.
//
// factor хранит количество применённых удвоений.

void reduce_atan_argument(
    double x,
    double *z,
    double *factor)
{
    *z = x;
    *factor = 1.0;

    // Повторяем преобразование до достижения
    // удобного диапазона аргумента.
    while (fabs(*z) > 0.25) {

        double denominator =
            1.0 + hypot(1.0, *z);

        *z = *z / denominator;

        *factor *= 2.0;
    }
}


// Первое слагаемое ряда арктангенса.
//
// atan(x) = factor * (z - z^3/3 + z^5/5 - ...)

double first_atan(double x)
{
    double z;
    double factor;

    reduce_atan_argument(x, &z, &factor);

    return factor * z;
}


// Следующее слагаемое арктангенса.
//
// a(k+1) = -a(k) * z^2 * (2k+1)/(2k+3)

double next_atan(double x, double previous, int k)
{
    double z;
    double factor;

    reduce_atan_argument(x, &z, &factor);

    (void)factor;

    double numerator = 2.0 * k + 1.0;

    double denominator = 2.0 * k + 3.0;

    return -previous * z * z * numerator / denominator;
}


// Оценка остатка ряда арктангенса.
//
// После преобразования |z| <= 0.25.
// Слагаемые убывают и чередуются по знаку.
// Поэтому модуль первого пропущенного слагаемого
// ограничивает остаток ряда.

double remainder_atan(
    double x,
    double previous,
    double next,
    int next_index)
{
    (void)x;
    (void)previous;
    (void)next_index;

    return fabs(next);
}


// ============================================================
// 8. СПИСОК ДОСТУПНЫХ ФУНКЦИЙ
// ============================================================

// Здесь связываем математические функции
// с их алгоритмами вычисления.

FunctionInfo functions[] = {

    {
        "sin(x)",
        exact_sin,
        first_sin,
        next_sin,
        remainder_sin
    },

    {
        "cos(x)",
        exact_cos,
        first_cos,
        next_cos,
        remainder_cos
    },

    {
        "exp(x)",
        exact_exp,
        first_exp,
        next_exp,
        remainder_exp
    },

    {
        "arctan(x)",
        exact_atan,
        first_atan,
        next_atan,
        remainder_atan
    }

};


// Вычисляем количество функций автоматически.
const int FUNCTION_COUNT =
    sizeof(functions) / sizeof(functions[0]);


// ============================================================
// 9. БЕЗОПАСНОЕ ЧТЕНИЕ СТРОК
// ============================================================

// Читаем строку из терминала.
// Возвращаем:
//  1 — успешно;
//  0 — конец ввода;
// -1 — слишком длинная строка.

int read_line(char *buffer, int size)
{
    if (fgets(buffer, size, stdin) == NULL) {
        return 0;
    }

    char *newline = strchr(buffer, '\n');

    if (newline != NULL) {

        *newline = '\0';

    }
    else if (!feof(stdin)) {

        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF) {
            // Удаляем остаток слишком длинной строки.
        }

        return -1;
    }

    // Удаляем возможный символ возврата каретки.
    size_t length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\r') {
        buffer[length - 1] = '\0';
    }

    return 1;
}


// ============================================================
// 10. ЧТЕНИЕ ЦЕЛЫХ ЧИСЕЛ
// ============================================================

int read_integer(int *number)
{
    char input[MAX_INPUT];

    int status = read_line(input, MAX_INPUT);

    if (status != 1) {
        return status;
    }

    if (input[0] == '\0') {
        return -1;
    }

    char *end;

    errno = 0;

    long value = strtol(input, &end, 10);

    // Пропускаем пробелы в конце.
    while (isspace((unsigned char)*end)) {
        end++;
    }

    // Проверяем правильность преобразования.
    if (errno != 0 || *end != '\0' ||
        value < INT_MIN || value > INT_MAX) {

        return -1;
    }

    *number = (int)value;

    return 1;
}


// ============================================================
// 11. ЧТЕНИЕ ВЕЩЕСТВЕННЫХ ЧИСЕЛ
// ============================================================

int read_double(double *number)
{
    char input[MAX_INPUT];

    int status = read_line(input, MAX_INPUT);

    if (status != 1) {
        return status;
    }

    if (input[0] == '\0') {
        return -1;
    }

    char *end;

    errno = 0;

    double value = strtod(input, &end);

    // Разрешаем пробелы после числа.
    while (isspace((unsigned char)*end)) {
        end++;
    }

    // Не принимаем NaN, бесконечность
    // и некорректные значения.
    if (errno == ERANGE || *end != '\0' ||
        !isfinite(value)) {

        return -1;
    }

    *number = value;

    return 1;
}


// ============================================================
// 12. УНИВЕРСАЛЬНЫЙ ВВОД ЦЕЛЫХ ЧИСЕЛ
// ============================================================

int input_integer(
    const char *message,
    int min,
    int max,
    int *result)
{
    int value;

    while (1) {

        printf("%s", message);

        int status = read_integer(&value);

        if (status == 0) {
            return 0;
        }

        if (status == -1 || value < min || value > max) {

            printf("Error: enter an integer from %d to %d.\n",
                   min, max);

            continue;
        }

        *result = value;

        return 1;
    }
}


// ============================================================
// 13. УНИВЕРСАЛЬНЫЙ ВВОД ВЕЩЕСТВЕННЫХ ЧИСЕЛ
// ============================================================

int input_double(const char *message, double *result)
{
    while (1) {

        printf("%s", message);

        double value;

        int status = read_double(&value);

        if (status == 0) {
            return 0;
        }

        if (status == -1) {

            printf("Error: enter a valid finite number.\n");

            continue;
        }

        *result = value;

        return 1;
    }
}


// ============================================================
// 14. ВЫБОР МАТЕМАТИЧЕСКОЙ ФУНКЦИИ
// ============================================================

int select_function(int *selected)
{
    printf("\n====================================\n");
    printf("          FUNCTION SELECTION\n");
    printf("====================================\n");

    for (int i = 0; i < FUNCTION_COUNT; i++) {

        printf("%d. %s\n", i + 1, functions[i].name);

    }

    printf("====================================\n");

    return input_integer(
        "Choose function: ",
        1,
        FUNCTION_COUNT,
        selected
    );
}


// ============================================================
// 15. ПРОВЕРКА ДОПУСТИМОСТИ АРГУМЕНТА
// ============================================================

int validate_argument(int function_index, double x)
{
    // Для sin, cos и exp используем ограничение,
    // чтобы избежать чрезмерного роста промежуточных
    // значений и проблем численной устойчивости.
    //
    // Для arctan такого ограничения нет.

    if (function_index != 3 && fabs(x) > MAX_ARGUMENT) {

        printf("Error: for numerical stability, ");
        printf("use x in the range [-100, 100].\n");

        return 0;
    }

    return 1;
}


// ============================================================
// 16. ВЫЧИСЛЕНИЕ ПЕРВЫХ N СЛАГАЕМЫХ
// ============================================================

// Функция для серийного эксперимента.
//
// Вычисляет сумму первых N слагаемых ряда.

int calculate_n_terms(
    const FunctionInfo *function,
    double x,
    int n,
    double *result)
{
    // Получаем первое слагаемое.
    double term = function->first_term(x);

    if (!isfinite(term)) {
        return 0;
    }

    // Начальная сумма.
    double sum = term;

    // Вычисляем оставшиеся слагаемые.
    for (int k = 0; k < n - 1; k++) {

        term = function->next_term(x, term, k);

        // Защита от переполнения.
        if (!isfinite(term)) {
            return 0;
        }

        sum += term;

        if (!isfinite(sum)) {
            return 0;
        }
    }

    *result = sum;

    return 1;
}


// ============================================================
// 17. СТРУКТУРА РЕЗУЛЬТАТА ВЫЧИСЛЕНИЙ
// ============================================================

typedef struct {

    double approximation;

    int terms_used;

    int converged;

    int success;

} CalculationResult;


// ============================================================
// 18. ВЫЧИСЛЕНИЕ РЯДА ДО ДОСТИЖЕНИЯ ТОЧНОСТИ
// ============================================================

// Вычисляем ряд до достижения заданной точности
// или до исчерпания максимального количества слагаемых.
//
// В отличие от простого сравнения с эталонным значением,
// здесь используем математическую оценку остатка ряда.

CalculationResult calculate_until_precision(
    const FunctionInfo *function,
    double x,
    double epsilon,
    int max_terms)
{
    CalculationResult result;

    result.approximation = 0.0;
    result.terms_used = 0;
    result.converged = 0;
    result.success = 0;

    // Первое слагаемое.
    double term = function->first_term(x);

    if (!isfinite(term)) {
        return result;
    }

    double sum = term;

    result.terms_used = 1;

    // Проверяем, достаточно ли одного слагаемого.
    if (max_terms == 1) {

        result.approximation = sum;
        result.success = 1;

        return result;
    }

    // Основной цикл вычисления.
    for (int k = 0; k < max_terms - 1; k++) {

        // Получаем следующее слагаемое.
        double next = function->next_term(x, term, k);

        if (!isfinite(next)) {
            return result;
        }

        // Вычисляем оценку остатка.
        double error_estimate =
            function->remainder(x, term, next, k + 1);

        // Если оценка остатка достаточно мала,
        // дальнейшие вычисления не требуются.
        if (error_estimate <= epsilon) {

            result.converged = 1;

            break;
        }

        // Добавляем следующее слагаемое.
        sum += next;

        if (!isfinite(sum)) {
            return result;
        }

        term = next;

        result.terms_used++;
    }

    result.approximation = sum;

    result.success = 1;

    return result;
}


// ============================================================
// 19. РЕЖИМ 1 — ОДНОКРАТНЫЙ РАСЧЁТ
// ============================================================

int single_calculation(void)
{
    int function_number;

    double x;
    double epsilon;

    int max_terms;

    printf("\n====================================\n");
    printf("          SINGLE CALCULATION\n");
    printf("====================================\n");

    // Выбираем функцию.
    if (!select_function(&function_number)) {
        return 0;
    }

    // Получаем адрес выбранной структуры.
    const FunctionInfo *function =
        &functions[function_number - 1];

    // Вводим аргумент.
    if (!input_double("Enter x: ", &x)) {
        return 0;
    }

    // Проверяем допустимость аргумента.
    if (!validate_argument(function_number - 1, x)) {
        return 1;
    }

    // Вводим точность.
    while (1) {

        if (!input_double(
                "Enter epsilon (>= 0.000001): ",
                &epsilon)) {

            return 0;
        }

        if (epsilon < MIN_EPSILON) {

            printf("Error: epsilon must be at least 0.000001.\n");

            continue;
        }

        break;
    }

    // Вводим максимальное количество слагаемых.
    if (!input_integer(
            "Enter maximum number of terms (1-1000): ",
            1,
            MAX_TERMS,
            &max_terms)) {

        return 0;
    }

    // Получаем эталонное значение.
    double reference = function->exact(x);

    if (!isfinite(reference)) {

        printf("Error: reference value is outside numerical range.\n");

        return 1;
    }

    // Выполняем вычисление ряда.
    CalculationResult result =
        calculate_until_precision(
            function,
            x,
            epsilon,
            max_terms
        );

    if (!result.success) {

        printf("Error: numerical overflow during calculation.\n");

        return 1;
    }

    // Вычисляем разницу между результатами.
    double difference = result.approximation - reference;

    // Вычисляем абсолютную ошибку.
    double absolute_error = fabs(difference);

    // Выводим результаты.
    printf("\n====================================\n");
    printf("          CALCULATION RESULT\n");
    printf("====================================\n");

    printf("Function: %s\n", function->name);

    printf("X = %.10g\n", x);

    printf("Reference value: %.12g\n", reference);

    printf("Taylor approximation: %.12g\n",
           result.approximation);

    printf("Difference: %+.12g\n", difference);

    printf("Absolute error: %.12g\n", absolute_error);

    printf("Number of terms: %d\n", result.terms_used);

    printf("====================================\n");

    if (result.converged) {

        printf("Required precision has been reached.\n");

    }
    else {

        printf("Maximum number of terms reached.\n");

        printf("Required precision was not guaranteed.\n");
    }

    printf("====================================\n");

    return 1;
}


// ============================================================
// 20. РЕЖИМ 2 — СЕРИЙНЫЙ ЭКСПЕРИМЕНТ
// ============================================================

int series_experiment(void)
{
    int function_number;

    double x;

    int n_max;

    printf("\n====================================\n");
    printf("           SERIES EXPERIMENT\n");
    printf("====================================\n");

    // Выбираем функцию.
    if (!select_function(&function_number)) {
        return 0;
    }

    const FunctionInfo *function =
        &functions[function_number - 1];

    // Вводим аргумент.
    if (!input_double("Enter x: ", &x)) {
        return 0;
    }

    // Проверяем допустимость аргумента.
    if (!validate_argument(function_number - 1, x)) {
        return 1;
    }

    // Вводим число экспериментов.
    if (!input_integer(
            "Enter number of experiments (1-25): ",
            1,
            MAX_EXPERIMENTS,
            &n_max)) {

        return 0;
    }

    // Эталонное значение.
    double reference = function->exact(x);

    if (!isfinite(reference)) {

        printf("Error: reference value is outside numerical range.\n");

        return 1;
    }

    printf("\n====================================\n");
    printf("          EXPERIMENT RESULTS\n");
    printf("====================================\n");

    printf("Function: %s\n", function->name);

    printf("X = %.10g\n", x);

    printf("Reference value: %.12g\n", reference);

    printf("----------------------------------------------------------\n");

    // Заголовки таблицы.
    printf("%-12s %-22s %-22s\n",
           "Terms",
           "Approximation",
           "Difference");

    printf("----------------------------------------------------------\n");

    // Проводим NMax экспериментов.
    for (int n = 1; n <= n_max; n++) {

        double approximation;

        // Суммируем первые n слагаемых.
        if (!calculate_n_terms(
                function,
                x,
                n,
                &approximation)) {

            printf("%-12d Calculation overflow!\n", n);

            continue;
        }

        // Считаем разницу с эталоном.
        double difference = approximation - reference;

        printf("%-12d %-22.12g %+.12g\n",
               n,
               approximation,
               difference);
    }

    printf("----------------------------------------------------------\n");

    printf("Experiment completed.\n");

    printf("====================================\n");

    return 1;
}


// ============================================================
// 21. ГЛАВНАЯ ФУНКЦИЯ ПРОГРАММЫ
// ============================================================

int main(void)
{
    int choice;

    printf("====================================\n");
    printf("       TAYLOR SERIES CALCULATOR\n");
    printf("====================================\n");

    // Главный цикл программы.
    while (1) {

        printf("\n=============== MENU ===============\n");

        printf("1. Single calculation\n");

        printf("2. Series experiment\n");

        printf("0. Exit\n");

        printf("====================================\n");

        // Получаем выбор пользователя.
        int status = input_integer(
            "Choose operation: ",
            0,
            2,
            &choice
        );

        if (!status) {

            printf("\nInput interrupted.\n");

            return 1;
        }

        // Выход из программы.
        if (choice == 0) {

            printf("Program terminated.\n");

            break;
        }

        // Первый режим.
        if (choice == 1) {

            if (!single_calculation()) {

                printf("\nInput interrupted.\n");

                return 1;
            }
        }

        // Второй режим.
        else if (choice == 2) {

            if (!series_experiment()) {

                printf("\nInput interrupted.\n");

                return 1;
            }
        }
    }

    return 0;
}
