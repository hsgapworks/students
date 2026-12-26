#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

static void flush_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static void play_mode1(void) {
    int secret = rand() % 1000 + 1;
    int guess = 0;
    int tries = 0;

    printf("Загадано число от 1 до 1000\n");
    while (1) {
        printf("Число: ");
        if (scanf("%d", &guess) != 1) {
            flush_line();
            printf("Введите целое число\n");
            continue;
        }
        tries++;
        if (guess < secret) {
            printf("загаданное число больше\n");
        }
        else if (guess > secret) {
            printf("загаданное число меньше\n");
        }
        else {
            printf("угадали\n");
            break;
        }
    }
    printf("Попыток: %d\n", tries);
}

static void play_mode2(void) {
    int num = 0;
    printf("Загадайте число (1..1000) и введите его: ");
    if (scanf("%d", &num) != 1) {
        flush_line();
        return;
    }
    flush_line();

    int lo = 1, hi = 1000, tries = 0;
    char ans;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;
        tries++;
        printf("Вариант %d (>, < или =): ", mid);
        if (scanf(" %c", &ans) != 1) {
            break;
        }
        flush_line();

        if (ans == '=') {
            break;
        }
        else if (ans == '>') {
            lo = mid + 1;
        }
        else if (ans == '<') {
            hi = mid - 1;
        }
    }

    printf("Попыток: %d\n", tries);
}

int main(void) {
    setlocale(LC_ALL, "Russian");
    int mode = 0;
    srand((unsigned)time(NULL));

    printf("Режим (1 или 2): ");
    if (scanf("%d", &mode) != 1) {
        flush_line();
        return 1;
    }

    if (mode == 1) {
        play_mode1();
    }
    else if (mode == 2) {
        play_mode2();
    }
    else {
        printf("Неверный режим\n");
    }

    return 0;
}