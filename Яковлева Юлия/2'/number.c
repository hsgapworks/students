#include <stdio.h>

int main(void)
{
    int word_count = 0;
    int number_count = 0;

    int in_word = 0;    /* мы сейчас внутри слова */
    int in_number = 0;  /* мы сейчас внутри числа */

    int c;              /* getchar возвращает int: так ловится EOF */

    while ((c = getchar()) != '\n' && c != EOF)
    {
        int is_sep = (c == ' ' || c == '\t');
        int is_digit = ((c >= '0') && (c <= '9'));
        /* латиница плюс любой байт 128-255 (русские буквы в UTF-8) */
        int is_letter = ((c >= 'a') && (c <= 'z')) ||
                        ((c >= 'A') && (c <= 'Z')) ||
                        (c >= 128);

        if (is_sep)
        {
            in_word = 0;
            in_number = 0;
        }
        else if (is_digit)
        {
            if (!in_number)
            {
                number_count++;
            }
            in_number = 1;
            in_word = 0;
        }
        else
        {
            if (!in_word)
            {
                word_count++;
            }
            in_word = 1;
            in_number = 0;
        }
    }

    printf("Word count: %d\n", word_count);
    printf("Number count: %d\n", number_count);

    return 0;
}
