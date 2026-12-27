#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int read_length(void)// чтение длины числа: только от 2 до 5
{
    int x; // введённая длина

    while (1)
    {
        printf("Vvedi dlinu (2-5): ");

        int ok = scanf("%d", &x); // 1, если прочитано число

        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) { } // чистка буфера

        if (ok == EOF) // ввод кончился (Ctrl+Z) — выходим
        {
            return 0;
        }

        if (ok == 1 && x >= 2 && x <= 5)
        {
            return x;
        }

        printf("Wrong data\n");
    }
}

int main()
{
    srand((unsigned)time(NULL));

    int n = read_length(); // длина загаданного числа

    if (n == 0) // EOF при вводе длины
    {
        return 1;
    }

    int secret[5]; // загаданное число
    int used[10] = { 0 }; //1 — цифра d уже занята

   
    for (int i = 0; i < n; i++) //цифры без повторов
    {
        int d;

        do
        {
            d = rand() % 10;
        }
        while (used[d] || (i == 0 && d == 0)); // без повторов, первая не ноль

        secret[i] = d;
        used[d] = 1;
    }

    while (1)
    {
        printf("Vvedi %d raznyh cifr: ", n);

        int guess[5]; // попытка игрока
        int index = 0; // сколько цифр уже записали
        int bad = 0; // встретилась буква или лишняя цифра
        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF)
        {
            if (ch >= '0' && ch <= '9' && index < n) // защита от переполнения
            {
                guess[index] = ch - '0'; // символ '5' -> число 5
                index++;
            }
            else
            {
                bad = 1;
            }
        }

        if (ch == EOF) // ввод оборвался — выходим
        {
            return 1;
        }

        int ok = (index == n) && !bad; // проверка ввода: ровно n цифр и все разные

        for (int i = 0; ok && i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                if (guess[i] == guess[j])
                {
                    ok = 0;
                }
            }
        }

        if (!ok)
        {
            printf("Wrong data\n");
            continue;
        }

        int bulls = 0; // быки: цифра и позиция угаданы
        int cows = 0; // коровы: цифра есть, но не на месте

        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                if (secret[i] == guess[j])
                {
                    if (i == j)
                    {
                        bulls++;
                    }
                    else
                    {
                        cows++;
                    }
                }
            }
        }

        if (bulls == n)
        {
            printf("You win!\n");
            break;
        }

        printf("Bulls: %d, Cows: %d\n", bulls, cows);
    }

    return 0;
}


