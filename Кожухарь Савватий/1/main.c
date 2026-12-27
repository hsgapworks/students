#include <stdio.h>

int main() {
    double h, w, d; // высота, ширина, глубина в сантиметрах
    double p_dvp, p_dsp, p_wood; // плотности материалов в кг/м^3

    printf("Vvedite vysotu h (180-220 sm): ");
    scanf("%lf", &h);
    printf("Vvedite shirinu w (80-120 sm): ");
    scanf("%lf", &w);
    printf("Vvedite glubinu d (50-90 sm): ");
    scanf("%lf", &d);

    // Проверка корректности размеров по условию
    if (h < 180 || h > 220 || w < 80 || w > 120 || d < 50 || d > 90) {
        printf("Oshibka: razmery vne dopustimogo diapazona!\n");
        return 1;
    }

    printf("Vvedite plotnost DVP (kg/m^3, naprimer 850): ");
    scanf("%lf", &p_dvp);
    printf("Vvedite plotnost DSP (kg/m^3, naprimer 650): ");
    scanf("%lf", &p_dsp);
    printf("Vvedite plotnost dereva (kg/m^3, naprimer 550): ");
    scanf("%lf", &p_wood);

    // Переводим размеры из сантиметров в метры
    double hm = h / 100.0;
    double wm = w / 100.0;
    double dm = d / 100.0;

    // 1. Задняя стенка из ДВП (толщина 5 мм = 0.005 м)
    double v_back = hm * wm * 0.005;
    double m_back = v_back * p_dvp;

    // 2. Две боковины из ДСП (толщина 15 мм = 0.015 м)
    double v_sides = 2 * (hm * dm * 0.015);

    // 3. Верхняя и нижняя крышки из ДСП (толщина 15 мм = 0.015 м)
    double v_caps = 2 * (wm * dm * 0.015);

    // 4. Внутренние полки через каждые 40 см из ДСП (толщина 15 мм = 0.015 м)
    // Ширина полки уменьшена на толщину двух боковин (0.03 м)
    int shelves_count = (int)(h / 40);
    double v_shelves = shelves_count * ((wm - 0.03) * dm * 0.015);

    double m_dsp = (v_sides + v_caps + v_shelves) * p_dsp;

    // 5. Две двери из дерева (общая ширина w, толщина 1 см = 0.01 м)
    double v_doors = hm * wm * 0.01;
    double m_doors = v_doors * p_wood;

    // Общая масса шкафа
    double total_mass = m_back + m_dsp + m_doors;

    printf("\nKolichestvo polok: %d\n", shelves_count);
    printf("Obshchaya massa shkafa: %.2f kg\n", total_mass);

    return 0;
}
