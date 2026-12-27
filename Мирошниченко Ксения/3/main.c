#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));

    int n;
    printf("Введите длину числа (от 2 до 5): ");
    scanf("%d", &n);

    if (n < 2 || n > 5) {
        printf("Длина должна быть от 2 до 5\n");
        return 0;
    }

    int secret[5];

    // загадываем n-значное число без повторов
    for (int i = 0; i < n; i++) {
        int digit, repeat;
        do {
            repeat = 0;
            if (i == 0) {
                digit = rand() % 9 + 1; // первая цифра не 0
            }
            else {
                digit = rand() % 10;
            }

            for (int j = 0; j < i; j++) {
                if (secret[j] == digit) {
                    repeat = 1;
                    break;
                }
            }
        } while (repeat);

        secret[i] = digit;
    }

    // границы для n-значного числа
    int min = 1;
    for (int i = 1; i < n; i++) {
        min = min * 10;
    }
    int max = min * 10 - 1;

    printf("Компьютер загадал %d-значное число с разными цифрами.\n", n);

    int guess[5];
    int tries = 0;

    while (1) {
        int num;
        printf("Ваш вариант: ");
        scanf("%d", &num);

        if (num < min || num > max) {
            printf("Нужно ввести %d-значное число\n", n);
            continue;
        }

        // разбиваем введенное число на цифры
        int temp = num;
        for (int i = n - 1; i >= 0; i--) {
            guess[i] = temp % 10;
            temp = temp / 10;
        }

        // проверяем, нет ли одинаковых цифр
        int repeat = 0;
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (guess[i] == guess[j]) {
                    repeat = 1;
                    break;
                }
            }
        }

        if (repeat) {
            printf("Цифры не должны повторяться\n");
            continue;
        }

        tries++;

        // считаем быков и коров
        int bulls = 0;
        int cows = 0;

        for (int i = 0; i < n; i++) {
            if (guess[i] == secret[i]) {
                bulls++;
            }
            else {
                for (int j = 0; j < n; j++) {
                    if (guess[i] == secret[j]) {
                        cows++;
                        break;
                    }
                }
            }
        }

        printf("Коровы: %d, Быки: %d\n", cows, bulls);

        if (bulls == n) {
            printf("Вы угадали число! Попыток: %d\n", tries);
            break;
        }
    }

    return 0;
}