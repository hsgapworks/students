#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static void flush_line(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static void make_secret(char* buf, int n) {
    int d[10] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9 };
    for (int i = 9; i > 0; i--) {
        int j = rand() % (i + 1);
        int t = d[i];
        d[i] = d[j];
        d[j] = t;
    }
    if (d[0] == 0) {
        for (int i = 1; i < 10; i++) {
            if (d[i] != 0) {
                int t = d[0];
                d[0] = d[i];
                d[i] = t;
                break;
            }
        }
    }
    for (int i = 0; i < n; i++) {
        buf[i] = (char)('0' + d[i]);
    }
    buf[n] = '\0';
}

static int check_input(const char* s, int n) {
    if ((int)strlen(s) != n) return 0;
    for (int i = 0; i < n; i++) {
        if (s[i] < '0' || s[i] > '9') return 0;
        for (int j = i + 1; j < n; j++) {
            if (s[i] == s[j]) return 0;
        }
    }
    return 1;
}

int main(void) {
    setlocale(LC_ALL, "Russian");
    int n = 0;
    char secret[8];
    char guess[32];

    srand((unsigned)time(NULL));
    printf("Длина n (2..5): ");
    if (scanf("%d", &n) != 1 || n < 2 || n > 5) {
        flush_line();
        printf("Неверная длина\n");
        return 1;
    }

    make_secret(secret, n);

    while (1) {
        int bulls = 0, cows = 0;
        printf("Попытка: ");
        if (scanf("%31s", guess) != 1) {
            return 1;
        }
        if (!check_input(guess, n)) {
            printf("Нужно %d разных цифр\n", n);
            continue;
        }

        for (int i = 0; i < n; i++) {
            if (guess[i] == secret[i]) {
                bulls++;
            }
            else {
                for (int j = 0; j < n; j++) {
                    if (i != j && guess[i] == secret[j]) {
                        cows++;
                    }
                }
            }
        }

        printf("Быки: %d, коровы: %d\n", bulls, cows);
        if (bulls == n) {
            printf("Угадано! Число: %s\n", secret);
            break;
        }
    }

    return 0;
}