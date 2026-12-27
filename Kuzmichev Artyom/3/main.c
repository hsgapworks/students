/* Игра "Быки и коровы" */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

int NumberLength;
int number[5];

void clear_input() {
    while (getchar() != '\n'); // выбросить мусор до конца строки
}

int random_range(int from, int to) {
    return from + rand() % (to - from + 1);
}

int IsInNumber (int digit) {
    for (int n = 0; n <= NumberLength - 1; n++) {
        if (number[n] == digit)
            return 1;
    }

    return 0;
}

struct GuessRes {
    int cows;
    int oxen;
};

struct GuessRes CheckGuess (int guess[NumberLength]) {
    int cows = 0;
    int oxen = 0;

    for (int n = 0; n <= NumberLength - 1; n++) {
        if (guess[n] == number[n])
            oxen++;
        else if (IsInNumber(guess[n])) {
            cows++;
        } else {
            continue;
        }
    }

    struct GuessRes result = {cows, oxen};
    return result;
}

void GenerateNumber (int length) {
    number[0] = random_range(1, 9);
    int next_num;

    for (int n = 1; n <= length - 1; n++) {
        do {
            next_num = random_range(0, 9);                
        } while (IsInNumber(next_num));

        number[n] = next_num;
    }
}

int main(void) {
    srand(time(NULL) << 16); // + getpid()

    do {
        struct GuessRes result;

        printf("Enter a length of a number (2-5 digits)>>> ");
        do {
            scanf("%d", &NumberLength);
            clear_input();
        } while (NumberLength < 2 || NumberLength > 5);

        char input[16]; // буфер с запасом (вместо char input[NumberLength])
        int guess[NumberLength];

        printf("Generating the best number for you, wait a second please ;)\n");
        GenerateNumber(NumberLength);

        // for (int i = 0; i <= NumberLength - 1; i++)
        //     printf("%d", number[i]);
        // printf("\n");

        printf("Done! Good luck. ");

        do {
            int valid = 0;
            while (!valid) {
                printf("Guess the number >>> ");
                if (fgets(input, sizeof(input), stdin) == NULL)
                    continue;

                // дочищаем, если слишком длинная строка
                if (strchr(input, '\n') == NULL) {
                    clear_input();
                    printf("Error: enter exactly %d digits.\n", NumberLength);
                    continue;
                }
                input[strcspn(input, "\r\n")] = 0; // убираем enter в конце

                if ((int)strlen(input) != NumberLength) {
                    printf("Error: enter exactly %d digits.\n", NumberLength);
                    continue;
                }

                valid = 1;
                for (int i = 0; i < NumberLength; i++) {
                    if (!isdigit((unsigned char)input[i])) {
                        valid = 0;
                        break;
                    }
                    for (int j = 0; j < i; j++) {
                        if (input[i] == input[j]) {
                            valid = 0;
                            break;
                        }
                    }
                    if (!valid) break;
                }

                if (!valid) {
                    printf("Error: use only unique digits.\n");
                }
            }

            for (int i = 0; i < NumberLength; i++)
                guess[i] = input[i] - '0';

            result = CheckGuess(guess);
            printf("Cows: %d; Oxen: %d\n", result.cows, result.oxen);
        } while (result.oxen != NumberLength);


        printf("\nCongratulations! You catched all the oxen.\nENTER to play again. Any other key to exit.\n");
    } while (getchar() == '\n');
}
