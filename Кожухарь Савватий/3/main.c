#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int n;
    int secret[5];
    int used[10] = {0};

    srand(time(NULL));

    printf("Vvedite dlinu chisla n (ot 2 do 5): ");
    scanf("%d", &n);

    if (n < 2 || n > 5) {
        printf("Oshibka: dlina dolzhna byt ot 2 do 5!\n");
        return 1;
    }

    // Генерация n-значного числа с неповторяющимися цифрами
    for (int i = 0; i < n; i++) {
        int digit;
        do {
            digit = rand() % 10;
        } while (used[digit] || (i == 0 && digit == 0)); // первая цифра не 0
        
        secret[i] = digit;
        used[digit] = 1;
    }

    printf("Chislo zagadano! Poprobuyte ugadat.\n");

    int guess_num;
    int guess[5];
    int bulls = 0;

    while (bulls != n) {
        printf("\nVvedite vash variant (%d-znachnoe chislo): ", n);
        scanf("%d", &guess_num);

        // Разбиваем введенное число на отдельные цифры справа налево
        int temp = guess_num;
        for (int i = n - 1; i >= 0; i--) {
            guess[i] = temp % 10;
            temp /= 10;
        }

        // Проверка, что число действительно n-значное (нет лишних цифр)
        if (temp != 0 || guess[0] == 0) {
            printf("Oshibka: nuzhno vvesti imenno %d-znachnoe chislo!\n", n);
            continue;
        }

        bulls = 0;
        int cows = 0;

        for (int i = 0; i < n; i++) {
            if (guess[i] == secret[i]) {
                bulls++;
            } else {
                for (int j = 0; j < n; j++) {
                    if (guess[i] == secret[j]) {
                        cows++;
                        break;
                    }
                }
            }
        }

        printf("Rezultat: korovy = %d, byki = %d\n", cows, bulls);
    }

    printf("\nPozdravlyayu! Vy ugadali chislo!\n");
    return 0;
}
