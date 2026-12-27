#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <locale.h>
#include <io.h>

#define MAX_FILES 1000

struct FileInfo {
    char name[260];
    long long size;
};

// сортировка пузырьком
void bubble_sort(struct FileInfo arr[], int n, int order) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if ((order == 1 && arr[j].size > arr[j + 1].size) ||
                (order == 2 && arr[j].size < arr[j + 1].size)) {
                struct FileInfo temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

// сортировка выбором
void selection_sort(struct FileInfo arr[], int n, int order) {
    for (int i = 0; i < n - 1; i++) {
        int idx = i;
        for (int j = i + 1; j < n; j++) {
            if ((order == 1 && arr[j].size < arr[idx].size) ||
                (order == 2 && arr[j].size > arr[idx].size)) {
                idx = j;
            }
        }
        if (idx != i) {
            struct FileInfo temp = arr[i];
            arr[i] = arr[idx];
            arr[idx] = temp;
        }
    }
}

// сортировка вставками
void insertion_sort(struct FileInfo arr[], int n, int order) {
    for (int i = 1; i < n; i++) {
        struct FileInfo key = arr[i];
        int j = i - 1;
        while (j >= 0 && ((order == 1 && arr[j].size > key.size) ||
            (order == 2 && arr[j].size < key.size))) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    char path[260];
    char mask[300];
    struct FileInfo files[MAX_FILES];
    struct FileInfo sorted[MAX_FILES];
    int count = 0;

    printf("Введите путь к каталогу: ");
    fgets(path, sizeof(path), stdin);

    // убираем перенос строки в конце
    int len = strlen(path);
    if (len > 0 && path[len - 1] == '\n') {
        path[len - 1] = '\0';
        len--;
    }

    // формируем маску поиска всех файлов в папке
    if (len > 0 && (path[len - 1] == '\\' || path[len - 1] == '/')) {
        sprintf(mask, "%s*", path);
    }
    else {
        sprintf(mask, "%s\\*", path);
    }

    struct _finddata_t info;
    intptr_t handle = _findfirst(mask, &info);

    if (handle == -1) {
        printf("Не удалось открыть каталог\n");
        return 0;
    }

    // считываем файлы из каталога
    do {
        if (!(info.attrib & _A_SUBDIR)) {
            if (count < MAX_FILES) {
                strcpy(files[count].name, info.name);
                files[count].size = info.size;
                count++;
            }
        }
    } while (_findnext(handle, &info) == 0);

    _findclose(handle);

    if (count == 0) {
        printf("В каталоге нет файлов\n");
        return 0;
    }

    printf("Найдено файлов: %d\n", count);

    int method = -1;
    while (method != 0) {
        printf("\nВыберите метод сортировки:\n");
        printf("1 - Пузырьком\n");
        printf("2 - Выбором\n");
        printf("3 - Вставками\n");
        printf("0 - Выход\n");
        printf("Выбор: ");
        scanf("%d", &method);

        if (method == 0) {
            break;
        }
        if (method < 1 || method > 3) {
            printf("Неверный пункт меню\n");
            continue;
        }

        int order;
        printf("Порядок (1 - по возрастанию, 2 - по убыванию): ");
        scanf("%d", &order);

        if (order != 1 && order != 2) {
            printf("Неверный порядок сортировки\n");
            continue;
        }

        // копируем исходный массив, чтобы каждый раз сортировать заново
        for (int i = 0; i < count; i++) {
            sorted[i] = files[i];
        }

        clock_t start = clock();
        if (method == 1) {
            bubble_sort(sorted, count, order);
        }
        else if (method == 2) {
            selection_sort(sorted, count, order);
        }
        else if (method == 3) {
            insertion_sort(sorted, count, order);
        }
        double t = (double)(clock() - start) / CLOCKS_PER_SEC;

        printf("\nОтсортированные файлы:\n");
        for (int i = 0; i < count; i++) {
            printf("%s - %lld байт\n", sorted[i].name, sorted[i].size);
        }
        printf("Время сортировки: %.6f сек.\n", t);
    }

    return 0;
}