#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Проверка, что все цифры в массиве уникальны
bool has_unique_digits(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (arr[i] == arr[j]) return false;
        }
    }
    return true;
}

int main() {
    int n;
    srand((unsigned int)time(NULL));

    printf("Введите длину загадываемого числа n (от 2 до 5): ");
    scanf("%d", &n);
    if (n < 2 || n > 5) {
        printf("Длина должна быть от 2 до 5!\n");
        return 1;
    }

    // Генерация числа с неповторяющимися цифрами
    int secret[5];
    bool used[10] = {false};
    for (int i = 0; i < n; i++) {
        int digit;
        do {
            digit = rand() % 10;
            // Первая цифра не должна быть 0, чтобы число оставалось n-значным
        } while (used[digit] || (i == 0 && digit == 0));
        
        secret[i] = digit;
        used[digit] = true;
    }

    int bulls = 0, cows = 0, attempts = 0;
    printf("Число загадано! Вводите %d-значные числа с неповторяющимися цифрами.\n", n);

    while (bulls < n) {
        int input;
        printf("Ваша попытка: ");
        scanf("%d", &input);

        int guess[5];
        int temp = input;
        for (int i = n - 1; i >= 0; i--) {
            guess[i] = temp % 10;
            temp /= 10;
        }

        if (temp != 0 || guess[0] == 0 || !has_unique_digits(guess, n)) {
            printf("Ошибка: введите корректное %d-значное число без повторяющихся цифр.\n", n);
            continue;
        }

        attempts++;
        bulls = 0;
        cows = 0;

        for (int i = 0; i < n; i++) {
            if (guess[i] == secret[i]) {
                bulls++;
            } else {
                for (int j = 0; j < n; j++) {
                    if (guess[i] == secret[j]) {
                        cows++;
                    }
                }
            }
        }

        printf("Результат: %d бык(ов), %d коров(ы)\n", bulls, cows);
    }

    printf("Поздравляем! Вы отгадали число за %d попыток.\n", attempts);
    return 0;
}
