#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int has_unique_digits(int number, int length) {
    int seen[10] = {0};
    int count = 0;

    if (number <= 0) return 0;
    while (number > 0) {
        int digit = number % 10;
        if (seen[digit]) return 0;
        seen[digit] = 1;
        count++;
        number /= 10;
    }
    return count == length;
}

int make_number(int length) {
    int number;
    do {
        number = 0;
        for (int i = 0; i < length; i++) {
            int digit;
            if (i == 0) digit = rand() % 9 + 1;
            else digit = rand() % 10;
            number = number * 10 + digit;
        }
    } while (!has_unique_digits(number, length));
    return number;
}

void check_guess(int secret, int guess, int length, int *bulls, int *cows) {
    int secret_digits[5], guess_digits[5];
    *bulls = 0;
    *cows = 0;

    for (int i = length - 1; i >= 0; i--) {
        secret_digits[i] = secret % 10;
        guess_digits[i] = guess % 10;
        secret /= 10;
        guess /= 10;
    }

    for (int i = 0; i < length; i++) {
        if (secret_digits[i] == guess_digits[i]) {
            (*bulls)++;
        } else {
            for (int j = 0; j < length; j++) {
                if (guess_digits[i] == secret_digits[j]) {
                    (*cows)++;
                    break;
                }
            }
        }
    }
}

int main(void) {
    int length, secret, guess, bulls, cows, tries = 0;
    srand((unsigned)time(NULL));

    printf("Выберите длину числа (от 2 до 5): ");
    if (scanf("%d", &length) != 1 || length < 2 || length > 5) {
        printf("Неверная длина числа\n");
        return 1;
    }

    secret = make_number(length);
    printf("Угадайте число. Цифры не должны повторяться.\n");

    while (1) {
        printf("Ваш вариант: ");
        if (scanf("%d", &guess) != 1) {
            printf("Ошибка ввода\n");
            return 1;
        }
        if (!has_unique_digits(guess, length)) {
            printf("Введите %d цифр без повторений.\n", length);
            continue;
        }

        tries++;
        check_guess(secret, guess, length, &bulls, &cows);
        printf("Быки: %d, коровы: %d\n", bulls, cows);
        if (bulls == length) {
            printf("Вы угадали! Попыток: %d\n", tries);
            break;
        }
    }
    return 0;
}
