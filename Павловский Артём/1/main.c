#include <stdio.h>

int main() {
    double h_cm, w_cm, d_cm;
    double rho_dsp, rho_dvp, rho_wood;

    printf("Введите высоту h (180-220 см), ширину w (80-120 см), глубину d (50-90 см): ");
    if (scanf("%lf %lf %lf", &h_cm, &w_cm, &d_cm) != 3) {
        printf("Ошибка ввода размеров.\n");
        return 1;
    }

    if (h_cm < 180 || h_cm > 220 || w_cm < 80 || w_cm > 120 || d_cm < 50 || d_cm > 90) {
        printf("Размеры выходят за допустимые пределы!\n");
        return 1;
    }

    printf("Введите плотности (кг/м^3) для ДСП, ДВП и дерева: ");
    if (scanf("%lf %lf %lf", &rho_dsp, &rho_dvp, &rho_wood) != 3) {
        printf("Ошибка ввода плотностей.\n");
        return 1;
    }

    // Перевод в метры
    double h = h_cm / 100.0;
    double w = w_cm / 100.0;
    double d = d_cm / 100.0;

    // Толщины в метрах
    double t_dvp = 0.005;   // 5 мм
    double t_dsp = 0.015;   // 15 мм
    double t_wood = 0.01;   // 1 см

    // Объёмы деталей (м^3)
    double v_back = h * w * t_dvp;                  // Задняя стенка (ДВП)
    double v_sides = 2 * (h * d * t_dsp);           // Две боковины (ДСП)
    double v_lids = 2 * (w * d * t_dsp);            // Верхняя и нижняя крышки (ДСП)
    double v_doors = h * w * t_wood;                // Две двери общей шириной w (дерево)

    // Количество внутренних полок через каждые 40 см (0.4 м)
    // Внутренняя ширина между боковинами: w - 2 * t_dsp
    int shelves_count = (int)(h_cm / 40.0);
    if ((int)h_cm % 40 == 0) {
        shelves_count--; // Верхняя полка совпадает с крышкой
    }
    double v_shelves = shelves_count * ((w - 2 * t_dsp) * d * t_dsp);

    // Общая масса
    double total_mass = v_back * rho_dvp + 
                        (v_sides + v_lids + v_shelves) * rho_dsp + 
                        v_doors * rho_wood;

    printf("Количество внутренних полок: %d\n", shelves_count);
    printf("Общая масса шкафа: %.2f кг\n", total_mass);

    return 0;
}
