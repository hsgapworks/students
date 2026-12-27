#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

int main() {
    setlocale(LC_ALL, "Russian");

    double h, w, d;
    double dsp = 700, dvp = 800, wood = 550;

    printf("Высота h (180-220 см): ");
    scanf("%lf", &h);
    printf("Ширина w (80-120 см): ");
    scanf("%lf", &w);
    printf("Глубина d (50-90 см): ");
    scanf("%lf", &d);

    if (h < 180 || h > 220 || w < 80 || w > 120 || d < 50 || d > 90) {
        printf("Размеры не подходят под условие\n");
    }
    else {
        // полки каждые 40 см
        int shelves = (int)(h / 40);
        if (h == 200) {
            shelves--;
        }

        // переводим в метры
        h = h / 100;
        w = w / 100;
        d = d / 100;

        double back = h * w * 0.005;
        double sides = h * d * 0.015 * 2;
        double caps = w * d * 0.015 * 2;
        double doors = h * w * 0.01;
        double shelf_v = (w - 0.03) * d * 0.015 * shelves; // минус две боковины по 15 мм

        double mass = back * dvp + (sides + caps + shelf_v) * dsp + doors * wood;

        printf("Полок в шкафу: %d\n", shelves);
        printf("Масса шкафа: %.2f кг\n", mass);
    }

    return 0;
}