#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Product// товар магазина: штрих-код, название, цена, скидка, количество в чеке
{
    char bar[5]; // штрих-код: 4 цифры и ноль-символ в конце
    char name[50]; // наименование
    double price; // цена за единицу
    int discount; // скидка в процентах (от 1 до 50)
    int counts; // сколько штук добавлено в чек
};

int main()
{
    struct Product store[6] = {
        { "0001", "Milk", 60.0, 20, 0 },
        { "0002", "Bread", 45.0, 100, 0 },
        { "0003", "Eggs", 100.0, 5, 0 },
        { "0004", "Cheese", 290.0, 15, 0 },
        { "0005", "Chicken", 300.0, 10, 0 },
        { "0006", "Cottage cheese", 80.0, 50, 0 }
    };
    int store_size = 6;

    int current = -1; // индекс отсканированного товара (-1 — ничего не отсканировано)

    while (1)
    {
        printf("\n1 - skan, 2 - opisanie, 3 - v chek, 4 - chek, 5 - itog, 0 - vihod\n");

        int menu = 0; // пункт меню (начальное значение по замечанию ревью)
        int ok = scanf("%d", &menu);

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { } // чистка буфера
        if (ch == EOF) // ввод кончился (Ctrl+Z) — выходим, а не крутим цикл
        {
            return 1;
        }

        if (ok != 1) // вместо числа ввели буквы
        {
            printf("Wrong data\n");
            continue;
        }

        if (menu == 1) // сканировать товар
        {
            printf("Vvedi barcode (4 cifry): ");

            char choice[10] = ""; // начальное значение по замечанию ревью
            int res = scanf("%9s", choice);

            while ((ch = getchar()) != '\n' && ch != EOF) { }
            if (ch == EOF) 
            {
                return 1;
            }

            int valid = (res == 1 && strlen(choice) == 4);// scanf вернул 1, если прочитал хоть что-то
            for (int i = 0; valid && i < 4; i++)
            {
                if (choice[i] < '0' || choice[i] > '9')
                {
                    valid = 0;
                }
            }

            if (!valid)
            {
                printf("Wrong data\n");
                continue;
            }
            
            int found = -1; // флаг: нашли или нет
            for (int i = 0; i < store_size; i++)
            {
                if (strcmp(choice, store[i].bar) == 0)
                {
                    found = i;
                }
            }

            if (found == -1)
            {
                printf("Tovar s takim barcode ne nayden\n");
            }
            else
            {
                current = found; // запоминаем отсканированный товар
                printf("Scan ok\n");
            }
        }
        else if (menu == 2) // описание отсканированного товара
        {
            if (current == -1)
            {
                printf("Snachala otscaniruite tovar\n");
            }
            else
            {
                printf("%s - Name, %.2f - Price, %d - Discount\n",
                    store[current].name, store[current].price, store[current].discount);
            }
        }
        else if (menu == 3) // добавить отсканированный товар в чек
        {
            if (current == -1)
            {
                printf("Snachala otscaniruite tovar\n");
            }
            else
            {
                store[current].counts++;
                printf("%s dobavlen v chek\n", store[current].name);
            }
        }
        else if (menu == 4) // сформировать чек
        {
            double sum = 0.0; // общая стоимость товаров
            double sum_discount = 0.0; // суммарная скидка
            int empty = 1; // чек пока пустой

            for (int i = 0; i < store_size; i++)
            {
                if (store[i].counts > 0)
                {
                    empty = 0;
                    sum = sum + store[i].counts * store[i].price;
                    sum_discount = sum_discount + store[i].counts * store[i].price * store[i].discount / 100.0;
                }
            }

            if (empty) // чек не менее чем из одной записи
            {
                printf("Chek pust, pokupka ne sovershena\n");
            }
            else
            {
                printf("Name | Price | Counts | Total\n");

                for (int i = 0; i < store_size; i++)
                {
                    if (store[i].counts > 0)
                    {
                        printf("%s | %.2f | %d | %.2f\n",
                            store[i].name, store[i].price, store[i].counts,
                            store[i].counts * store[i].price);
                    }
                }

                printf("Total: %.2f, Discount: %.2f\n", sum, sum_discount);
            }
        }
        else if (menu == 5) // рассчитать итоговую сумму к оплате
        {
            double sum = 0.0;
            double sum_discount = 0.0;

            for (int i = 0; i < store_size; i++)
            {
                if (store[i].counts > 0)
                {
                    sum = sum + store[i].counts * store[i].price;
                    sum_discount = sum_discount + store[i].counts * store[i].price * store[i].discount / 100.0;
                }
            }

            if (sum == 0.0)
            {
                printf("Chek pust, pokupka ne sovershena\n");
            }
            else
            {
                printf("K oplate: %.2f (bez skidki: %.2f, skidka: %.2f)\n",
                    sum - sum_discount, sum, sum_discount);
            }
        }
        else if (menu == 0) // выход
        {
            break;
        }
        else
        {
            printf("Wrong data\n");
        }
    }

    return 0;
}
