#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int mode;
    srand((unsigned int)time(NULL));

    printf("Выберите режим игры:\n");
    printf("1 - Компьютер загадывает число, вы отгадываете\n");
    printf("2 - Вы загадываете число, компьютер отгадывает\n");
    printf("Ваш выбор: ");
    scanf("%d", &mode);

    if (mode == 1) {
        int secret = rand() % 1000 + 1;
        int guess = 0, attempts = 0;

        printf("Я загадал число от 1 до 1000. Попробуйте угадать!\n");
        while (guess != secret) {
            printf("Введите число: ");
            scanf("%d", &guess);
            attempts++;

            if (guess < secret) {
                printf("Загаданное число больше.\n");
            } else if (guess > secret) {
                printf("Загаданное число меньше.\n");
            } else {
                printf("Угадали! Число попыток: %d\n", attempts);
            }
        }
    } else if (mode == 2) {
        int secret, low = 1, high = 1000, guess, attempts = 0;
        char answer;

        printf("Загадайте число от 1 до 1000 и введите его (для контроля): ");
        scanf("%d", &secret);

        printf("Отвечайте на мои предположения символами '>', '<' или '='.\n");
        while (low <= high) {
            guess = low + (high - low) / 2;
            attempts++;
            printf("Попытка %d: это число %d? (>, <, =): ", attempts, guess);
            scanf(" %c", &answer);

            if (answer == '=') {
                printf("Ура! Я угадал число %d за %d попыток.\n", guess, attempts);
                break;
            } else if (answer == '>') {
                low = guess + 1;
            } else if (answer == '<') {
                high = guess - 1;
            } else {
                printf("Некорректный ввод. Используйте только >, < или =.\n");
                attempts--;
            }
        }
    } else {
        printf("Неверный выбор режима.\n");
    }

    return 0;
}
