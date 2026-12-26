#include <stdio.h>
#include <ctype.h>

int main() {
    int ch;
    int words = 0;
    int numbers = 0;
    int in_word = 0;
    int in_number = 0;

    printf("Vvedite stroku (slova i chisla cherez probel):\n");

    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (ch == ' ' || ch == '\t') {
            in_word = 0;
            in_number = 0;
        } else if (isdigit((unsigned char)ch)) {
            if (!in_number && !in_word) {
                numbers++;
                in_number = 1;
            }
        } else {
            // Считаем любую последовательность не-цифр и не-пробелов словом
            // (поддерживает и латиницу, и кириллицу в любой кодировке)
            if (!in_word && !in_number) {
                words++;
                in_word = 1;
            }
        }
    }

    printf("Slov: %d\n", words);
    printf("Chisel: %d\n", numbers);

    return 0;
}
