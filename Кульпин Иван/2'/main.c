
#include <stdio.h>   // Ввод и вывод информации
#include <stdint.h>  // Тип uint32_t
#include <string.h>  // Работа со строками

// Максимальная длина вводимой строки в байтах.
// Русские буквы в UTF-8 занимают обычно по 2 байта,
// поэтому размер задается именно в байтах, а не символах.
#define MAX_LINE 4096

// Возможные типы фрагментов строки.
#define INVALID 0
#define WORD 1
#define NUMBER 2


// Функция декодирования одного символа UTF-8.
// Она нужна, чтобы правильно читать русские буквы.
// Обычный char не всегда хранит целую русскую букву:
// в UTF-8 она может занимать несколько байтов.
int decode_utf8(const unsigned char **cursor, uint32_t *codepoint)
{
    const unsigned char *p = *cursor;

    // Если строка закончилась, символа больше нет.
    if (*p == '\0') {
        return 0;
    }

    // Первый байт ASCII-символа.
    if (p[0] <= 0x7F) {
        *codepoint = p[0];
        *cursor = p + 1;
        return 1;
    }

    // Двухбайтовый символ UTF-8.
    if (p[0] >= 0xC2 && p[0] <= 0xDF) {

        if ((p[1] & 0xC0) != 0x80) {
            return 0;
        }

        *codepoint =
            ((uint32_t)(p[0] & 0x1F) << 6) |
            (uint32_t)(p[1] & 0x3F);

        *cursor = p + 2;
        return 1;
    }

    // Трехбайтовый символ UTF-8.
    if (p[0] >= 0xE0 && p[0] <= 0xEF) {

        if (p[1] == '\0' || p[2] == '\0') {
            return 0;
        }

        if ((p[1] & 0xC0) != 0x80 ||
            (p[2] & 0xC0) != 0x80) {
            return 0;
        }

        uint32_t value =
            ((uint32_t)(p[0] & 0x0F) << 12) |
            ((uint32_t)(p[1] & 0x3F) << 6) |
            (uint32_t)(p[2] & 0x3F);

        // Запрещаем некорректные последовательности UTF-8.
        if (value < 0x800 ||
            (value >= 0xD800 && value <= 0xDFFF)) {
            return 0;
        }

        *codepoint = value;
        *cursor = p + 3;
        return 1;
    }

    // Четырехбайтовый символ UTF-8.
    if (p[0] >= 0xF0 && p[0] <= 0xF4) {

        if (p[1] == '\0' || p[2] == '\0' ||
            p[3] == '\0') {
            return 0;
        }

        if ((p[1] & 0xC0) != 0x80 ||
            (p[2] & 0xC0) != 0x80 ||
            (p[3] & 0xC0) != 0x80) {
            return 0;
        }

        uint32_t value =
            ((uint32_t)(p[0] & 0x07) << 18) |
            ((uint32_t)(p[1] & 0x3F) << 12) |
            ((uint32_t)(p[2] & 0x3F) << 6) |
            (uint32_t)(p[3] & 0x3F);

        if (value < 0x10000 || value > 0x10FFFF) {
            return 0;
        }

        *codepoint = value;
        *cursor = p + 4;
        return 1;
    }

    // Если последовательность не соответствует UTF-8,
    // считаем ее некорректной.
    return 0;
}


// Проверяем, является ли символ буквой
// английского или русского алфавита.
int is_letter(uint32_t c)
{
    // Английские заглавные и строчные буквы.
    if ((c >= 'A' && c <= 'Z') ||
        (c >= 'a' && c <= 'z')) {
        return 1;
    }

    // Русские буквы А-Я и а-я.
    if ((c >= 0x0410 && c <= 0x042F) ||
        (c >= 0x0430 && c <= 0x044F)) {
        return 1;
    }

    // Отдельно проверяем буквы Ё и ё.
    if (c == 0x0401 || c == 0x0451) {
        return 1;
    }

    return 0;
}


// Проверяем, является ли символ цифрой.
int is_digit(uint32_t c)
{
    return c >= '0' && c <= '9';
}


// Определяем тип одного фрагмента строки.
// Фрагмент может быть словом, числом или ошибочным вводом.
int classify_token(const unsigned char *token)
{
    int has_letters = 0;
    int has_digits = 0;

    const unsigned char *p = token;

    // Обрабатываем символы фрагмента по одному.
    while (*p != '\0') {

        uint32_t symbol;

        // Пробуем прочитать следующий символ UTF-8.
        if (!decode_utf8(&p, &symbol)) {
            return INVALID;
        }

        if (is_letter(symbol)) {
            has_letters = 1;
        }
        else if (is_digit(symbol)) {
            has_digits = 1;
        }
        else {
            // Символ не относится ни к буквам, ни к цифрам.
            return INVALID;
        }
    }

    // Если встретились одновременно буквы и цифры,
    // такой фрагмент не является ни словом, ни числом.
    if (has_letters && has_digits) {
        return INVALID;
    }

    if (has_letters) {
        return WORD;
    }

    if (has_digits) {
        return NUMBER;
    }

    return INVALID;
}


// Главная функция программы.
int main(void)
{
    char line[MAX_LINE];

    // Счетчики слов, чисел и некорректных фрагментов.
    int word_count = 0;
    int number_count = 0;
    int invalid_count = 0;

    printf("====================================\n");
    printf("       WORDS AND NUMBERS COUNTER\n");
    printf("====================================\n\n");

    printf("Enter a line of text:\n");

    // Получаем всю строку до нажатия Enter.
    if (fgets(line, sizeof(line), stdin) == NULL) {
        printf("Error: input could not be read.\n");
        return 1;
    }

    // Проверяем, поместилась ли вся строка в массив.
    char *newline = strchr(line, '\n');

    if (newline != NULL) {
        *newline = '\0';
    }
    else if (!feof(stdin)) {

        // Если строка слишком длинная,
        // очищаем оставшуюся часть ввода.
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF) {
            // Пропускаем лишние символы.
        }

        printf("Error: input line is too long.\n");
        return 1;
    }

    // Начинаем обработку строки.
    char *p = line;

    while (*p != '\0') {

        // Пропускаем пробелы и табуляции.
        // Несколько разделителей подряд не создают пустых слов.
        while (*p == ' ' || *p == '\t') {
            p++;
        }

        // Если дошли до конца строки, завершаем цикл.
        if (*p == '\0') {
            break;
        }

        // Запоминаем начало очередного фрагмента.
        char *token_start = p;

        // Ищем конец фрагмента.
        // Фрагмент заканчивается пробелом или табуляцией.
        while (*p != '\0' && *p != ' ' && *p != '\t') {
            p++;
        }

        // Временно завершаем фрагмент нулевым символом.
        // Так мы можем передать его отдельной функции.
        char saved_char = *p;
        *p = '\0';

        // Определяем тип фрагмента.
        int type = classify_token(
            (const unsigned char *)token_start
        );

        // Увеличиваем соответствующий счетчик.
        if (type == WORD) {
            word_count++;
        }
        else if (type == NUMBER) {
            number_count++;
        }
        else {
            invalid_count++;

            printf("Invalid fragment: \"%s\"\n", token_start);
        }

        // Восстанавливаем разделитель.
        *p = saved_char;
    }

    // Выводим итоговую статистику.
    printf("\n====================================\n");
    printf("             RESULTS\n");
    printf("====================================\n");

    printf("Number of words: %d\n", word_count);
    printf("Number of numbers: %d\n", number_count);
    printf("Invalid fragments: %d\n", invalid_count);

    printf("====================================\n");

    return 0;
}
