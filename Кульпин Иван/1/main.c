
#include <stdio.h>   // printf, fgets
#include <stdlib.h>  // strtod
#include <ctype.h>   // isspace
#include <errno.h>   // errno, ERANGE
#include <math.h>    // isfinite
#include <float.h>   // DBL_MAX

// Функция для безопасного ввода числа.
// Она проверяет, что пользователь ввел именно число,
// а также что оно находится в допустимом диапазоне.
int read_number(const char *prompt, double min, double max,
                double *result)
{
    char line[128]; // Массив для хранения введенной строки

    while (1) { // Повторяем ввод, пока пользователь не введет правильные данные

        printf("%s", prompt); // Выводим приглашение к вводу

        // Читаем целую строку из консоли.
        // Если ввод завершился (например, Ctrl+Z в Windows),
        // возвращаем 0.
        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 0;
        }

        char *end; // Здесь strtod оставит позицию окончания числа

        errno = 0; // Сбрасываем код предыдущей ошибки

        // Преобразуем строку в число типа double.
        double value = strtod(line, &end);

        // Если ни одного символа числа не найдено,
        // значит пользователь ввел не число.
        if (end == line) {
            printf("Ошибка: необходимо ввести число.\n");
            continue;
        }

        // Пропускаем пробелы после числа.
        while (isspace((unsigned char)*end)) {
            end++;
        }

        // Если после числа остались посторонние символы,
        // например 15abc, отклоняем ввод.
        if (*end != '\0') {
            printf("Ошибка: после числа обнаружены лишние символы.\n");
            continue;
        }

        // Проверяем переполнение при преобразовании
        // и запрещаем бесконечность и NaN.
        if (errno == ERANGE || !isfinite(value)) {
            printf("Ошибка: введено недопустимое число.\n");
            continue;
        }

        // Проверяем допустимый диапазон.
        if (value < min || value > max) {
            printf("Ошибка: допустимый диапазон от %.6g до %.6g.\n",
                   min, max);
            continue;
        }

        // Сохраняем результат по адресу, который передали функции.
        *result = value;

        return 1; // Ввод прошел успешно
    }
}


int main(void)
{
    // Переменные для размеров шкафа.
    // double позволяет хранить не только целые числа,
    // но и дробные значения.
    double h, w, d;

    // Переменные для плотностей материалов.
    double density_fiberboard;
    double density_chipboard;
    double density_wood;

    // Переменные для объемов и масс отдельных деталей.
    double volume_fiberboard;
    double volume_sides;
    double volume_covers;
    double volume_doors;
    double volume_shelves;

    double mass_fiberboard;
    double mass_sides;
    double mass_covers;
    double mass_doors;
    double mass_shelves;

    double total_mass;

    int shelf_count = 0; // Счетчик количества полок

    printf("====================================\n");
    printf("  CALCULATOR: WARDROBE MASS\n");
    printf("====================================\n\n");

    // Ввод размеров шкафа.
    // Все размеры пользователь вводит в сантиметрах.

    if (!read_number("Enter height h (180-220 cm): ",
                     180, 220, &h)) {
        printf("Input interrupted.\n");
        return 1;
    }

    if (!read_number("Enter width w (80-120 cm): ",
                     80, 120, &w)) {
        printf("Input interrupted.\n");
        return 1;
    }

    if (!read_number("Enter depth d (50-90 cm): ",
                     50, 90, &d)) {
        printf("Input interrupted.\n");
        return 1;
    }

    printf("\n--- MATERIAL DENSITIES ---\n");
    printf("Enter densities in kg/m^3.\n\n");

    // Вводим плотности трех материалов.
    // Они должны быть строго положительными.

    if (!read_number("Density of fiberboard (kg/m^3): ",
                     0, DBL_MAX, &density_fiberboard)) {
        printf("Input interrupted.\n");
        return 1;
    }

    if (density_fiberboard == 0) {
        printf("Density must be greater than zero.\n");
        return 1;
    }

    if (!read_number("Density of chipboard (kg/m^3): ",
                     0, DBL_MAX, &density_chipboard)) {
        printf("Input interrupted.\n");
        return 1;
    }

    if (density_chipboard == 0) {
        printf("Density must be greater than zero.\n");
        return 1;
    }

    if (!read_number("Density of wood (kg/m^3): ",
                     0, DBL_MAX, &density_wood)) {
        printf("Input interrupted.\n");
        return 1;
    }

    if (density_wood == 0) {
        printf("Density must be greater than zero.\n");
        return 1;
    }

    // Переводим размеры шкафа из сантиметров в метры.
    h = h / 100.0;
    w = w / 100.0;
    d = d / 100.0;

    // Определяем количество полок.
    // Первая полка находится на высоте 40 см,
    // последующие располагаются через каждые 40 см.
    // Полку на уровне верхней крышки не устанавливаем.

    for (double position = 40.0; position < h * 100.0;
         position += 40.0) {
        shelf_count++;
    }

    // Вычисляем объем задней стенки.
    // Толщина ДВП составляет 5 мм = 0.005 м.
    volume_fiberboard = h * w * 0.005;

    // Объем двух боковин.
    // Толщина ДСП составляет 15 мм = 0.015 м.
    volume_sides = 2.0 * h * d * 0.015;

    // Объем верхней и нижней крышек.
    volume_covers = 2.0 * w * d * 0.015;

    // Объем двух дверей.
    // Их общая ширина равна ширине шкафа.
    // Толщина дерева составляет 1 см = 0.01 м.
    volume_doors = h * w * 0.01;

    // Объем всех полок.
    // Вычитаем толщину двух боковин из общей ширины.
    volume_shelves =
        shelf_count * (w - 2.0 * 0.015) * d * 0.015;

    // Вычисляем массы деталей по формуле m = density * volume.

    mass_fiberboard = density_fiberboard * volume_fiberboard;

    mass_sides = density_chipboard * volume_sides;

    mass_covers = density_chipboard * volume_covers;

    mass_doors = density_wood * volume_doors;

    mass_shelves = density_chipboard * volume_shelves;

    // Складываем массы всех деталей.
    total_mass = mass_fiberboard + mass_sides +
                 mass_covers + mass_doors + mass_shelves;

    // Дополнительная проверка результата.
    if (!isfinite(total_mass)) {
        printf("Error: calculated mass is out of range.\n");
        return 1;
    }

    // Выводим результаты.
    printf("\n====================================\n");
    printf("          CALCULATION RESULT\n");
    printf("====================================\n");

    printf("Shelf count: %d\n", shelf_count);

    printf("\nMass of wardrobe components:\n");

    printf("Back wall (fiberboard): %.3f kg\n", mass_fiberboard);
    printf("Two sides (chipboard): %.3f kg\n", mass_sides);
    printf("Top and bottom (chipboard): %.3f kg\n", mass_covers);
    printf("Two doors (wood): %.3f kg\n", mass_doors);
    printf("Shelves (chipboard): %.3f kg\n", mass_shelves);

    printf("------------------------------------\n");
    printf("TOTAL WARDROBE MASS: %.3f kg\n", total_mass);
    printf("====================================\n");

    return 0; // Сообщаем, что программа завершилась успешно
}
