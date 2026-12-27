#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void user_guesses(void) {
    int secret = rand() % 1000 + 1;
    int guess;
    int tries = 0;

    printf("Я загадал число от 1 до 1000. Попробуйте угадать.\n");
    while (1) {
        printf("Ваш вариант: ");
        if (scanf("%d", &guess) != 1 || guess < 1 || guess > 1000) {
            printf("Введите число от 1 до 1000.\n");
            return;
        }
        tries++;

        if (guess < secret) printf("Загаданное число больше.\n");
        else if (guess > secret) printf("Загаданное число меньше.\n");
        else {
            printf("Угадали! Попыток: %d\n", tries);
            return;
        }
    }
}

void computer_guesses(void) {
    int low = 1, high = 1000;
    int guess, tries = 0;
    char answer;

    int secret;
    printf("Введите загаданное число от 1 до 1000: ");
    if (scanf("%d", &secret) != 1 || secret < 1 || secret > 1000) return;
    while (low <= high) {
        guess = (low + high) / 2;
        printf("Ваше число %d? Введите >, < или =: ", guess);
        if (scanf(" %c", &answer) != 1) return;
        char expected = secret > guess ? '>' : secret < guess ? '<' : '=';
        if (answer != expected) { puts("Сравните ваше число с предложенным ещё раз."); continue; }
        tries++;

        if (answer == '=') {
            printf("Я угадал! Попыток: %d\n", tries);
            return;
        } else if (answer == '>') {
            low = guess + 1;
        } else if (answer == '<') {
            high = guess - 1;
        } else {
            printf("Введите >, < или =.\n");
            tries--;
        }
    }
    printf("Ответы противоречат друг другу.\n");
}

int main(void) {
    int mode;
    srand((unsigned)time(NULL));

    while (1) {
        printf("\n1 - угадывает человек\n2 - угадывает компьютер\n3 - выход\nВыберите режим: ");
        if (scanf("%d", &mode) != 1) return 0;
        if (mode == 1) user_guesses();
        else if (mode == 2) computer_guesses();
        else if (mode == 3) return 0;
        else printf("Нет такого режима.\n");
    }
}
