#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <string.h>

typedef struct {
    char barcode[5]; /* 4 цифры + '\0' */
    char name[40];
    int price;       /* цена за единицу без скидки, руб. */
    int discount;    /* скидка в %, 1..50 */
} Product;

typedef struct {
    int product_index;
    int quantity;
} ReceiptItem;

static int find_product(const Product* db, int db_size, const char* code) {
    for (int i = 0; i < db_size; ++i) {
        if (strcmp(db[i].barcode, code) == 0) {
            return i;
        }
    }
    return -1;
}

static int unit_discounted_price(const Product* p) {
    int discounted = (p->price * (100 - p->discount)) / 100;
    return discounted > 0 ? discounted : 1;
}

int main(void) {
    setlocale(LC_ALL, "Russian");
    Product db[] = {
        {"1001", "Хлеб",    60,  10},
        {"1002", "Молоко",  90,  15},
        {"1003", "Сыр",     350, 20},
        {"1004", "Кофе",    500, 25}
    };
    int db_size = (int)(sizeof(db) / sizeof(db[0]));

    ReceiptItem receipt[64];
    int receipt_size = 0;
    int last_scanned = -1;
    int choice;

    while (1) {
        printf("\n1. Сканировать товар\n");
        printf("2. Вывести описание отсканированного товара\n");
        printf("3. Добавить товар в чек\n");
        printf("4. Сформировать чек\n");
        printf("5. Рассчитать итоговую сумму к оплате\n");
        printf("0. Выход\n");
        printf("Выбор: ");
        if (scanf("%d", &choice) != 1) {
            break;
        }

        if (choice == 0) {
            break;
        }
        else if (choice == 1) {
            char code[16];
            printf("Введите штрих-код (4 цифры): ");
            scanf("%15s", code);
            int idx = find_product(db, db_size, code);
            if (idx < 0) {
                printf("Товар не найден.\n");
            }
            else {
                last_scanned = idx;
                printf("Отсканирован: %s\n", db[idx].name);
            }
        }
        else if (choice == 2) {
            if (last_scanned < 0) {
                printf("Товар ещё не сканировался.\n");
            }
            else {
                const Product* p = &db[last_scanned];
                printf("Товар: %s | Штрих-код: %s | Цена: %d руб. | Скидка: %d%% | Со скидкой: %d руб.\n",
                    p->name, p->barcode, p->price, p->discount, unit_discounted_price(p));
            }
        }
        else if (choice == 3) {
            if (last_scanned < 0) {
                printf("Сначала отсканируйте товар (пункт 1).\n");
                continue;
            }
            int found = -1;
            for (int i = 0; i < receipt_size; ++i) {
                if (receipt[i].product_index == last_scanned) {
                    found = i;
                    break;
                }
            }
            if (found >= 0) {
                receipt[found].quantity++;
            }
            else if (receipt_size < 64) {
                receipt[receipt_size].product_index = last_scanned;
                receipt[receipt_size].quantity = 1;
                receipt_size++;
            }
            printf("Добавлено в чек: %s\n", db[last_scanned].name);
        }
        else if (choice == 4) {
            if (receipt_size == 0) {
                printf("Чек пуст.\n");
            }
            else {
                printf("\n--- ЧЕК ---\n");
                for (int i = 0; i < receipt_size; ++i) {
                    const Product* p = &db[receipt[i].product_index];
                    int unit_p = unit_discounted_price(p);
                    int qty = receipt[i].quantity;
                    int total_item = unit_p * qty;
                    printf("%s - %d руб. - %d шт. - %d руб.\n",
                        p->name, unit_p, qty, total_item);
                }
            }
        }
        else if (choice == 5) {
            int total = 0;
            for (int i = 0; i < receipt_size; ++i) {
                const Product* p = &db[receipt[i].product_index];
                total += unit_discounted_price(p) * receipt[i].quantity;
            }
            printf("Итого к оплате: %d руб.\n", total);
        }
    }

    return 0;
}