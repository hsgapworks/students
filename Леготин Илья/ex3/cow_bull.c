#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// получение случайного числа от 2 до 5
#include "../ex3/common/imanum.c"

// проверка чисел и вывод кол-ва
#include "../ex3/common/cheki.c"



int main() 
{
    // больше случайности
    int nh = time(NULL) % 100 + 1;
    srand(nh*time(NULL));


    // переменая кол-ва символов
    int r;

    printf("Inpur n: ");
    scanf("%d", &r);


    

    // строка с правиьным ответом
    int *righ = image_num(r), answ[r];
    if (!righ) return 1;
    for(int i = 0; i<r; i++)
    {
        answ[i] = righ[i];
        // printf("%d\n", answ[i]);
    }
    free(righ);


    // хиты
    char ht = 0;
    while (1)
    {
        int *rig = malloc(r * sizeof(int));

        printf("Input your answer: ");
            for (int i = 0; i < r; i++) {
            scanf("%1d", &rig[i]);
        }

        
        if(memcmp(rig, answ, r*sizeof(int)) == 0)
        {
            free(rig);
            printf("You won! Your scor: %hd.\n", ht);

            break;
        }
        else
        {
            ht += 1;
            cheki(rig, answ, r);
            free(rig);
            continue;
        }
    }

    return 0;
}