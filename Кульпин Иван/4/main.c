
#include <stdio.h>   // Ввод и вывод информации
#include <stdlib.h>  // Преобразование строк в числа
#include <string.h>  // Работа со строками
#include <ctype.h>   // Проверка символов
#include <errno.h>   // Проверка ошибок преобразования


// Максимальная длина вводимой строки.
#define MAX_INPUT 128

// Максимальное количество разных товаров в одном чеке.
#define MAX_RECEIPT_ITEMS 100

// Максимальное количество одного товара в чеке.
#define MAX_QUANTITY 9999


// Структура, описывающая один товар.
typedef struct {

    char barcode[5];       // Штрих-код из четырех цифр.
    char name[64];         // Наименование товара.
    long long price;       // Цена за одну единицу в рублях.
    int discount;          // Скидка в процентах.

} Product;


// Структура, описывающая одну позицию в чеке.
typedef struct {

    int product_index;     // Номер товара в каталоге.
    int quantity;          // Количество данного товара.

} ReceiptItem;


// Каталог товаров.
// В реальной кассе данные могли бы храниться в файле или базе данных.
Product products[] = {

    {"1234", "Milk",       100, 10},
    {"2345", "Bread",       50,  5},
    {"3456", "Butter",     180, 15},
    {"4567", "Cheese",     350, 20},
    {"5678", "Chocolate",  120, 25},
    {"6789", "Coffee",     500, 30}

};


// Количество товаров в каталоге.
const int PRODUCT_COUNT =
    sizeof(products) / sizeof(products[0]);


// Функция безопасного чтения строки.
// Возвращает:
//  1 — строка успешно прочитана;
//  0 — ввод завершен или произошла ошибка;
// -1 — строка слишком длинная.
int read_line(char *buffer, int size)
{
    if (fgets(buffer, size, stdin) == NULL) {
        return 0;
    }

    // Ищем символ перехода на новую строку.
    char *newline = strchr(buffer, '\n');

    if (newline != NULL) {
        *newline = '\0';
    }
    else if (!feof(stdin)) {

        // Если строка не поместилась в массив,
        // удаляем оставшуюся часть ввода.
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF) {
            // Пропускаем лишние символы.
        }

        return -1;
    }

    // Удаляем символ возврата каретки, если он есть.
    size_t length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\r') {
        buffer[length - 1] = '\0';
    }

    return 1;
}


// Функция проверки и чтения целого числа.
// Используется для выбора пункта меню.
int read_integer(int *number)
{
    char input[MAX_INPUT];

    int status = read_line(input, MAX_INPUT);

    if (status != 1) {
        return status;
    }

    // Не разрешаем пустой ввод.
    if (input[0] == '\0') {
        return -1;
    }

    char *end;

    errno = 0;

    // Преобразуем введенную строку в целое число.
    long value = strtol(input, &end, 10);

    // Проверяем, что преобразование прошло успешно
    // и после числа нет посторонних символов.
    if (errno != 0 || *end != '\0' ||
        value < 0 || value > 5) {
        return -1;
    }

    *number = (int)value;

    return 1;
}


// Выводим каталог товаров.
// Это позволяет пользователю узнать доступные штрих-коды.
void show_catalog(void)
{
    printf("\n============================================\n");
    printf("                PRODUCT CATALOG\n");
    printf("============================================\n");

    printf("%-10s %-15s %-10s %-10s\n",
           "Barcode", "Name", "Price", "Discount");

    printf("--------------------------------------------\n");

    for (int i = 0; i < PRODUCT_COUNT; i++) {

        printf("%-10s %-15s %-10lld %d%%\n",
               products[i].barcode,
               products[i].name,
               products[i].price,
               products[i].discount);
    }

    printf("============================================\n\n");
}


// Ищем товар в каталоге по штрих-коду.
// Возвращаем его индекс или -1, если товар не найден.
int find_product(const char *barcode)
{
    for (int i = 0; i < PRODUCT_COUNT; i++) {

        if (strcmp(products[i].barcode, barcode) == 0) {
            return i;
        }
    }

    return -1;
}


// Проверяем правильность штрих-кода.
int validate_barcode(const char *barcode)
{
    // Штрих-код должен состоять ровно из четырех символов.
    if (strlen(barcode) != 4) {
        return 0;
    }

    // Каждый символ должен быть цифрой.
    for (int i = 0; i < 4; i++) {

        if (barcode[i] < '0' || barcode[i] > '9') {
            return 0;
        }
    }

    return 1;
}


// Операция 1. Сканирование товара.
int scan_product(void)
{
    char barcode[MAX_INPUT];

    printf("\nEnter product barcode (4 digits): ");

    int status = read_line(barcode, MAX_INPUT);

    if (status == 0) {
        return -2;
    }

    if (status == -1) {
        printf("Error: input is too long.\n");
        return -1;
    }

    // Проверяем формат штрих-кода.
    if (!validate_barcode(barcode)) {

        printf("Error: barcode must contain exactly 4 digits.\n");

        return -1;
    }

    // Ищем товар в каталоге.
    int index = find_product(barcode);

    if (index == -1) {

        printf("Error: product with this barcode was not found.\n");

        return -1;
    }

    printf("Product successfully scanned!\n");

    return index;
}


// Операция 2. Выводим описание отсканированного товара.
void show_product(int index)
{
    if (index == -1) {

        printf("\nNo product has been scanned yet.\n");

        return;
    }

    Product p = products[index];

    printf("\n====================================\n");
    printf("           PRODUCT INFORMATION\n");
    printf("====================================\n");

    printf("Barcode: %s\n", p.barcode);
    printf("Name: %s\n", p.name);
    printf("Unit price: %lld rubles\n", p.price);
    printf("Discount: %d%%\n", p.discount);

    printf("====================================\n");
}


// Операция 3. Добавляем товар в чек.
int add_to_receipt(
    ReceiptItem receipt[],
    int *receipt_count,
    int product_index)
{
    if (product_index == -1) {

        printf("\nError: scan a product first.\n");

        return 0;
    }

    // Проверяем, есть ли такой товар в чеке.
    for (int i = 0; i < *receipt_count; i++) {

        if (receipt[i].product_index == product_index) {

            // Если товар уже есть, увеличиваем количество.
            if (receipt[i].quantity >= MAX_QUANTITY) {

                printf("Error: maximum quantity reached.\n");

                return 0;
            }

            receipt[i].quantity++;

            printf("\nProduct added to receipt.\n");
            printf("Current quantity: %d\n",
                   receipt[i].quantity);

            return 1;
        }
    }

    // Если товар новый, проверяем свободное место в чеке.
    if (*receipt_count >= MAX_RECEIPT_ITEMS) {

        printf("Error: receipt contains too many different products.\n");

        return 0;
    }

    // Создаем новую позицию в чеке.
    receipt[*receipt_count].product_index = product_index;
    receipt[*receipt_count].quantity = 1;

    (*receipt_count)++;

    printf("\nProduct added to receipt.\n");
    printf("Current quantity: 1\n");

    return 1;
}


// Рассчитываем стоимость, скидку и итоговую сумму.
void calculate_totals(
    const ReceiptItem receipt[],
    int receipt_count,
    long long *subtotal,
    long long *total_discount,
    long long *final_total)
{
    *subtotal = 0;
    *total_discount = 0;

    // Перебираем все позиции чека.
    for (int i = 0; i < receipt_count; i++) {

        Product p = products[receipt[i].product_index];

        // Стоимость всех единиц данного товара без скидки.
        long long item_total =
            p.price * receipt[i].quantity;

        // Рассчитываем скидку на всю позицию.
        // +50 обеспечивает округление до ближайшего рубля.
        long long item_discount =
            (item_total * p.discount + 50) / 100;

        // Добавляем стоимость и скидку к общим значениям.
        *subtotal += item_total;
        *total_discount += item_discount;
    }

    // Итоговая стоимость после применения всех скидок.
    *final_total = *subtotal - *total_discount;
}


// Операция 4. Формируем и выводим чек.
void print_receipt(
    const ReceiptItem receipt[],
    int receipt_count)
{
    long long subtotal;
    long long total_discount;
    long long final_total;

    // Получаем итоговые суммы.
    calculate_totals(
        receipt,
        receipt_count,
        &subtotal,
        &total_discount,
        &final_total
    );

    printf("\n\n============================================\n");
    printf("                 CASH RECEIPT\n");
    printf("============================================\n");

    printf("%-15s %7s %5s %10s\n",
           "Product", "Price", "Qty", "Total");

    printf("--------------------------------------------\n");

    // Выводим каждую позицию чека.
    for (int i = 0; i < receipt_count; i++) {

        Product p = products[receipt[i].product_index];

        long long item_total =
            p.price * receipt[i].quantity;

        long long item_discount =
            (item_total * p.discount + 50) / 100;

        long long item_final =
            item_total - item_discount;

        printf("%-15s %7lld %5d %10lld\n",
               p.name,
               p.price,
               receipt[i].quantity,
               item_total);

        printf("  Discount: %d%% (-%lld rubles)\n",
               p.discount,
               item_discount);

        printf("  After discount: %lld rubles\n\n",
               item_final);
    }

    printf("--------------------------------------------\n");

    printf("Total before discounts: %lld rubles\n",
           subtotal);

    printf("Total discount: %lld rubles\n",
           total_discount);

    printf("TOTAL TO PAY: %lld rubles\n",
           final_total);

    printf("============================================\n");
}


// Операция 5. Отдельно рассчитываем итоговую сумму к оплате.
void calculate_payment(
    const ReceiptItem receipt[],
    int receipt_count)
{
    long long subtotal;
    long long total_discount;
    long long final_total;

    calculate_totals(
        receipt,
        receipt_count,
        &subtotal,
        &total_discount,
        &final_total
    );

    printf("\n====================================\n");
    printf("           PAYMENT\n");
    printf("====================================\n");

    printf("Total before discounts: %lld rubles\n",
           subtotal);

    printf("Total discount: %lld rubles\n",
           total_discount);

    printf("------------------------------------\n");

    printf("AMOUNT TO PAY: %lld rubles\n",
           final_total);

    printf("====================================\n");
}


// Главная функция программы.
int main(void)
{
    // Массив, в котором будут храниться позиции чека.
    ReceiptItem receipt[MAX_RECEIPT_ITEMS];

    // Количество разных товаров в чеке.
    int receipt_count = 0;

    // Индекс последнего отсканированного товара.
    // -1 означает, что пока ничего не сканировали.
    int scanned_product = -1;

    // Флаг показывает, сформирован ли чек.
    int receipt_formed = 0;

    int choice;

    printf("====================================\n");
    printf("          ELECTRONIC CASH REGISTER\n");
    printf("====================================\n");

    // Показываем доступные товары.
    show_catalog();

    // Основной цикл работы кассы.
    while (1) {

        printf("\n============== MENU ==============\n");
        printf("1. Scan product\n");
        printf("2. Show scanned product\n");
        printf("3. Add product to receipt\n");
        printf("4. Form receipt\n");
        printf("5. Calculate final payment\n");
        printf("0. Exit\n");
        printf("==================================\n");

        printf("Choose operation: ");

        // Получаем номер операции.
        int status = read_integer(&choice);

        if (status == 0) {

            printf("\nInput interrupted.\n");

            return 1;
        }

        if (status == -1) {

            printf("Error: enter an integer from 0 to 5.\n");

            continue;
        }

        // Выход из программы.
        if (choice == 0) {

            if (receipt_count > 0 && !receipt_formed) {
                printf("Warning: the receipt has not been formed!\n");
            }

            printf("Program terminated.\n");

            break;
        }

        // После формирования чека нельзя изменять покупки.
        if (receipt_formed) {

            if (choice == 5) {

                calculate_payment(receipt, receipt_count);

            }
            else {

                printf("The receipt has already been formed.\n");
                printf("No further changes are allowed.\n");
            }

            continue;
        }

        // Операция 1. Сканирование товара.
        if (choice == 1) {

            int result = scan_product();

            if (result == -2) {
                printf("Input interrupted.\n");
                return 1;
            }

            if (result != -1) {
                scanned_product = result;
            }
        }

        // Операция 2. Описание отсканированного товара.
        else if (choice == 2) {

            show_product(scanned_product);
        }

        // Операция 3. Добавление товара в чек.
        else if (choice == 3) {

            if (add_to_receipt(
                    receipt,
                    &receipt_count,
                    scanned_product)) {

                // После добавления требуется новое сканирование.
                scanned_product = -1;
            }
        }

        // Операция 4. Формирование чека.
        else if (choice == 4) {

            if (receipt_count == 0) {

                printf("Error: the receipt must contain at least one item.\n");

            }
            else {

                print_receipt(receipt, receipt_count);

                receipt_formed = 1;

                printf("\nReceipt successfully formed!\n");
            }
        }

        // Операция 5. Расчет итоговой суммы.
        else if (choice == 5) {

            printf("First, form the receipt using operation 4.\n");
        }
    }

    return 0;
}
