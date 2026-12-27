
#include <stdio.h>   // Ввод и вывод информации
#include <stdlib.h>  // Генерация случайных чисел
#include <time.h>    // Получение текущего времени
#include <string.h> // Работа со строками
#include <ctype.h>  // Проверка символов


#define MAX_INPUT 128


// Функция безопасного чтения строки.
// Возвращает 1, если строка прочитана успешно,
// и 0, если произошла ошибка ввода.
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
        // очищаем оставшуюся часть ввода.
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF) {
            // Пропускаем лишние символы.
        }

        return -1;
    }

    // Удаляем символ возврата каретки, если он присутствует.
    size_t length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\r') {
        buffer[length - 1] = '\0';
    }

    return 1;
}


// Функция проверки правильности длины числа.
// Пользователь должен ввести число от 2 до 5.
int read_length(int *n)
{
    char input[MAX_INPUT];

    while (1) {

        printf("Choose number length (2-5): ");

        int status = read_line(input, MAX_INPUT);

        if (status == 0) {
            return 0;
        }

        if (status == -1) {
            printf("Error: input is too long.\n");
            continue;
        }

        // Проверяем, что введена ровно одна цифра.
        if (input[0] >= '2' && input[0] <= '5' &&
            input[1] == '\0') {

            *n = input[0] - '0';

            return 1;
        }

        printf("Error: enter one number from 2 to 5.\n");
    }
}


// Проверяем, что все цифры числа различны.
int has_unique_digits(const char *number, int n)
{
    for (int i = 0; i < n; i++) {

        for (int j = i + 1; j < n; j++) {

            if (number[i] == number[j]) {
                return 0;
            }
        }
    }

    return 1;
}


// Проверяем пользовательскую попытку.
int validate_guess(const char *guess, int n)
{
    // Проверяем длину введенной строки.
    if ((int)strlen(guess) != n) {
        return 0;
    }

    // Первая цифра не должна быть нулем.
    if (guess[0] == '0') {
        return 0;
    }

    // Проверяем, что каждый символ является цифрой.
    for (int i = 0; i < n; i++) {

        if (!isdigit((unsigned char)guess[i])) {
            return 0;
        }
    }

    // Проверяем отсутствие повторяющихся цифр.
    if (!has_unique_digits(guess, n)) {
        return 0;
    }

    return 1;
}


// Компьютер генерирует случайное число.
void generate_secret(char secret[], int n)
{
    // Первая цифра выбирается от 1 до 9,
    // чтобы число имело нужную длину.
    secret[0] = '1' + rand() % 9;

    // Генерируем остальные цифры.
    for (int i = 1; i < n; i++) {

        int unique;

        do {
            unique = 1;

            // Выбираем случайную цифру от 0 до 9.
            secret[i] = '0' + rand() % 10;

            // Проверяем, не встречалась ли она раньше.
            for (int j = 0; j < i; j++) {

                if (secret[i] == secret[j]) {
                    unique = 0;
                    break;
                }
            }

        } while (!unique);
    }

    // Завершаем строку специальным нулевым символом.
    secret[n] = '\0';
}


// Подсчитываем количество быков и коров.
void calculate_result(const char secret[], const char guess[],
                      int n, int *bulls, int *cows)
{
    *bulls = 0;
    *cows = 0;

    // Сравниваем каждую цифру попытки
    // с каждой цифрой загаданного числа.
    for (int i = 0; i < n; i++) {

        for (int j = 0; j < n; j++) {

            if (guess[i] == secret[j]) {

                // Если совпадают позиции,
                // это бык.
                if (i == j) {
                    (*bulls)++;
                }

                // Если цифра есть, но позиция другая,
                // это корова.
                else {
                    (*cows)++;
                }
            }
        }
    }
}


// Главная функция программы.
int main(void)
{
    int n;
    int attempts = 0;

    char secret[6];
    char guess[MAX_INPUT];

    int bulls;
    int cows;

    // Инициализируем генератор случайных чисел.
    // Благодаря этому при каждом запуске
    // компьютер будет загадывать разные числа.
    srand((unsigned int)time(NULL));

    printf("====================================\n");
    printf("          BULLS AND COWS\n");
    printf("====================================\n\n");

    // Выбираем длину загаданного числа.
    if (!read_length(&n)) {
        printf("Input interrupted.\n");
        return 1;
    }

    // Компьютер загадывает число.
    generate_secret(secret, n);

    printf("\nThe computer has chosen a number.\n");
    printf("Try to guess it!\n");

    printf("Remember: all digits are different.\n\n");

    // Основной игровой цикл.
    while (1) {

        printf("Enter your guess (%d digits): ", n);

        int status = read_line(guess, MAX_INPUT);

        if (status == 0) {
            printf("\nInput interrupted.\n");
            return 1;
        }

        if (status == -1) {
            printf("Error: input is too long.\n\n");
            continue;
        }

        // Проверяем правильность попытки.
        if (!validate_guess(guess, n)) {

            printf("Invalid input!\n");
            printf("Enter exactly %d different digits.\n", n);
            printf("The first digit cannot be zero.\n\n");

            // Неправильный ввод не засчитываем как попытку.
            continue;
        }

        // Увеличиваем количество попыток.
        attempts++;

        // Вычисляем быков и коров.
        calculate_result(secret, guess, n, &bulls, &cows);

        printf("Bulls: %d\n", bulls);
        printf("Cows: %d\n\n", cows);

        // Если все цифры угаданы на своих местах,
        // игра завершена.
        if (bulls == n) {
            break;
        }
    }

    // Выводим итог игры.
    printf("====================================\n");
    printf("           CONGRATULATIONS!\n");
    printf("====================================\n");

    printf("You guessed the number: %s\n", secret);
    printf("Number of attempts: %d\n", attempts);

    printf("====================================\n");

    return 0;
}
