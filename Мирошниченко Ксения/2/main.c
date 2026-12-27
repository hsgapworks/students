#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL)); // генератор случайных чисел

    int mode;
    printf("Выберите режим (1 - угадываете вы, 2 - угадывает программа): ");
    scanf("%d", &mode);

    if (mode == 1) {
        // загадываем число от 1 до 1000
        int secret = rand() % 1000 + 1;
        int guess = 0;
        int tries = 0;

        printf("Программа загадала число от 1 до 1000.\n");

        while (guess != secret) {
            printf("Ваш вариант: ");
            scanf("%d", &guess);
            tries++;

            if (guess < secret) {
                printf("загаданное число больше\n");
            }
            else if (guess > secret) {
                printf("загаданное число меньше\n");
            }
            else {
                printf("угадали\n");
            }
        }

        printf("Число попыток: %d\n", tries);
    }
    else if (mode == 2) {
        int secret;
        printf("Загадайте и введите число от 1 до 1000: ");
        scanf("%d", &secret);

        if (secret < 1 || secret > 1000) {
            printf("Число должно быть от 1 до 1000\n");
        }
        else {
            int low = 1, high = 1000;
            int tries = 0;
            char ans = 0;

            printf("Отвечайте: > (ваше число больше), < (меньше), = (угадано)\n");

            // угадываем делением отрезка пополам
            while (low <= high) {
                int mid = (low + high) / 2;
                tries++;

                printf("Это %d? ", mid);
                scanf(" %c", &ans); // пробел чтобы пропустить перенос строки

                if (ans == '=') {
                    printf("Программа угадала число!\n");
                    printf("Число попыток: %d\n", tries);
                    break;
                }
                else if (ans == '>') {
                    low = mid + 1;
                }
                else if (ans == '<') {
                    high = mid - 1;
                }
                else {
                    printf("Введите >, < или =\n");
                    tries--; // не считаем ошибочный ввод
                }
            }

            if (ans != '=') {
                printf("Не удалось угадать, проверьте ответы\n");
            }
        }
    }
    else {
        printf("Неверный режим\n");
    }

    return 0;
}