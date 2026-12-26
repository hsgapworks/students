#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
static void flush_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int main(void) {
    setlocale(LC_ALL, "Russian");
    double h = 0.0, w = 0.0, d = 0.0;
    /* Плотности в г/см^3 (при необходимости поменяйте под свои данные) */
    double p_dvp = 0.8;
    double p_dsp = 0.65;
    double p_wood = 0.7;

    printf("h (180..220 см): ");
    if (scanf("%lf", &h) != 1) {
        flush_line();
        return 1;
    }
    printf("w (80..120 см): ");
    if (scanf("%lf", &w) != 1) {
        flush_line();
        return 1;
    }
    printf("d (50..90 см): ");
    if (scanf("%lf", &d) != 1) {
        flush_line();
        return 1;
    }

    /* Толщины в см: ДВП 5 мм = 0.5, ДСП 15 мм = 1.5, двери = 1.0 */
    double v_back = h * w * 0.5;
    double v_sides = 2.0 * h * d * 1.5;
    double v_top_bot = 2.0 * w * d * 1.5;
    double v_doors = h * w * 1.0;

    int shelves = (int)(h / 40.0);
    if (shelves < 0) {
        shelves = 0;
    }
    double v_shelves = shelves * w * d * 1.5;

    double mass_g = v_back * p_dvp +
        (v_sides + v_top_bot + v_shelves) * p_dsp +
        v_doors * p_wood;

    printf("Масса: %.2f кг\n", mass_g / 1000.0);
    return 0;
}