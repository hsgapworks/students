#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>

#define N 6

struct Product {
    char code[4];
    char name[40];
    int price;
    int discount;
};

int main() {
    setlocale(LC_ALL, "Russian");

    // список товаров
    struct Product products[N] = {
        { {'1', '0', '0', '1'}, "Молоко", 100, 10 },
        { {'1', '0', '0', '2'}, "Хлеб", 60, 5 },
        { {'1', '0', '0', '3'}, "Сыр", 300, 15 },
        { {'1', '0', '0', '4'}, "Яблоки", 120, 10 },
        { {'1', '0', '0', '5'}, "Кофе", 400, 20 },
        { {'1', '0', '0', '6'}, "Шоколад", 160, 25 }
    };

    int count[N] = { 0 }; // сколько каждого товара в чеке
    int current = -1; // индекс отсканированного товара
    int choice = -1;

    printf("Штрих-коды товаров: 1001 - 1006\n");

    while (choice != 0) {
        printf("\nМеню:\n");
        printf("1 - Сканировать товар\n");
        printf("2 - Описание отсканированного товара\n");
        printf("3 - Добавить товар в чек\n");
        printf("4 - Сформировать чек\n");
        printf("5 - Итоговая сумма к оплате\n");
        printf("0 - Выход\n");
        printf("Выбор: ");
        scanf("%d", &choice);

        if (choice == 1) {
            char input[20];
            printf("Введите штрих-код (4 цифры): ");
            scanf("%s", input);

            // проверяем, что ввели 4 цифры
            int ok = 1;
            if (strlen(input) != 4) {
                ok = 0;
            }
            else {
                for (int i = 0; i < 4; i++) {
                    if (input[i] < '0' || input[i] > '9') {
                        ok = 0;
                        break;
                    }
                }
            }

            if (!ok) {
                printf("Неверный штрих-код\n");
                continue;
            }

            // ищем товар в базе
            current = -1;
            for (int i = 0; i < N; i++) {
                int same = 1;
                for (int j = 0; j < 4; j++) {
                    if (products[i].code[j] != input[j]) {
                        same = 0;
                        break;
                    }
                }
                if (same) {
                    current = i;
                    break;
                }
            }

            if (current != -1) {
                printf("Отсканирован: %s\n", products[current].name);
            }
            else {
                printf("Товар не найден\n");
            }
        }
        else if (choice == 2) {
            if (current == -1) {
                printf("Товар еще не отсканирован\n");
            }
            else {
                printf("Штрих-код: ");
                for (int i = 0; i < 4; i++) {
                    printf("%c", products[current].code[i]);
                }
                printf("\nНазвание: %s\n", products[current].name);
                printf("Цена: %d руб.\n", products[current].price);
                printf("Скидка: %d%%\n", products[current].discount);
            }
        }
        else if (choice == 3) {
            if (current == -1) {
                printf("Сначала отсканируйте товар\n");
            }
            else {
                count[current]++;
                printf("Добавлено в чек (%s, %d шт.)\n", products[current].name, count[current]);
            }
        }
        else if (choice == 4) {
            // проверяем, есть ли товары в чеке
            int empty = 1;
            for (int i = 0; i < N; i++) {
                if (count[i] > 0) {
                    empty = 0;
                    break;
                }
            }

            if (empty) {
                printf("Чек пустой\n");
            }
            else {
                int total = 0;
                int total_disc = 0;

                printf("\nЧек:\n");
                for (int i = 0; i < N; i++) {
                    if (count[i] > 0) {
                        int sum = products[i].price * count[i];
                        int disc = sum * products[i].discount / 100;

                        total += sum;
                        total_disc += disc;

                        printf("%s - %d руб. - %d шт. - %d руб.\n",
                            products[i].name, products[i].price, count[i], sum);
                    }
                }

                printf("\nОбщая стоимость: %d руб.\n", total);
                printf("Скидка: %d руб.\n", total_disc);
                printf("К оплате: %d руб.\n", total - total_disc);
            }
        }
        else if (choice == 5) {
            int empty = 1;
            int total = 0;
            int total_disc = 0;

            // считаем общую сумму и скидку
            for (int i = 0; i < N; i++) {
                if (count[i] > 0) {
                    empty = 0;
                    int sum = products[i].price * count[i];
                    total += sum;
                    total_disc += sum * products[i].discount / 100;
                }
            }

            if (empty) {
                printf("Чек пустой\n");
            }
            else {
                printf("Итого к оплате: %d руб.\n", total - total_disc);
            }
        }
        else if (choice != 0) {
            printf("Неверный пункт меню\n");
        }
    }

    return 0;
}