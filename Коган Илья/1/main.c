#include <stdio.h>

int main(void) {
    double h, w, d;
    double dsp, dvp, wood;
    int shelves;
    double mass;

    printf("Введите высоту, ширину и глубину в метрах: ");
    if (scanf("%lf %lf %lf", &h, &w, &d) != 3) {
        printf("Ошибка ввода\n");
        return 1;
    }

    if (h < 1.8 || h > 2.2 || w < 0.8 || w > 1.2 || d < 0.5 || d > 0.9) {
        printf("Размеры вне допустимого диапазона\n");
        return 1;
    }

    printf("Введите плотности ДСП, ДВП и дерева в кг/м^3: ");
    if (scanf("%lf %lf %lf", &dsp, &dvp, &wood) != 3 || dsp <= 0 || dvp <= 0 || wood <= 0) {
        printf("Неверно введена плотность\n");
        return 1;
    }

    shelves = h > 2.0 ? 5 : 4;

    mass = h * w * 0.005 * dvp;
    mass += 2 * h * d * 0.015 * dsp;
    mass += 2 * w * d * 0.015 * dsp;
    mass += h * w * 0.01 * wood;
    mass += shelves * (w - 0.03) * d * 0.015 * dsp;

    printf("Количество полок: %d\n", shelves);
    printf("Масса шкафа: %.2f кг\n", mass);
    return 0;
}
