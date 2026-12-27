
#define _WIN32_WINNT 0x0600

#include <stdio.h>      // Ввод и вывод информации.
#include <stdlib.h>     // Выделение памяти, преобразование чисел.
#include <string.h>     // Работа со строками.
#include <wchar.h>      // Работа с широкими строками.
#include <windows.h>    // Работа с файлами и папками Windows.
#include <errno.h>      // Проверка ошибок преобразования.
#include <ctype.h>      // Проверка символов.
#include <limits.h>     // Границы целых чисел.


// ============================================================
// 1. КОНСТАНТЫ ПРОГРАММЫ
// ============================================================

// Максимальная длина введённой строки.
#define MAX_INPUT 2048

// Максимальная длина пути к директории.
#define MAX_PATH_LENGTH 1024

// Максимальное количество файлов в одной директории.
#define INITIAL_CAPACITY 16


// ============================================================
// 2. СТРУКТУРА ФАЙЛА
// ============================================================

// Каждый элемент массива будет представлять один файл.
//
// filename — имя файла.
// size — размер файла в байтах.
//
// Размер храним в unsigned long long,
// потому что обычного int может не хватить
// для больших файлов.

typedef struct {

    wchar_t filename[MAX_PATH];

    unsigned long long size;

} FileInfo;


// ============================================================
// 3. СТРУКТУРА СПИСКА ФАЙЛОВ
// ============================================================

// В этой структуре храним массив файлов.
//
// files — указатель на массив.
// count — текущее количество файлов.
// capacity — выделенная вместимость массива.

typedef struct {

    FileInfo *files;

    size_t count;

    size_t capacity;

} FileList;


// ============================================================
// 4. ЧТЕНИЕ СТРОКИ ПОЛЬЗОВАТЕЛЯ
// ============================================================

// Функция безопасно считывает строку.
//
// Возвращает:
//  1 — строка успешно считана;
//  0 — конец ввода;
// -1 — строка слишком длинная.

int read_line(char *buffer, int size)
{
    if (fgets(buffer, size, stdin) == NULL) {
        return 0;
    }

    char *newline = strchr(buffer, '\n');

    if (newline != NULL) {

        *newline = '\0';

    }
    else if (!feof(stdin)) {

        int ch;

        while ((ch = getchar()) != '\n' && ch != EOF) {
            // Удаляем остаток слишком длинной строки.
        }

        return -1;
    }

    // Удаляем возможный символ возврата каретки.
    size_t length = strlen(buffer);

    if (length > 0 && buffer[length - 1] == '\r') {
        buffer[length - 1] = '\0';
    }

    return 1;
}


// ============================================================
// 5. ЧТЕНИЕ ЦЕЛЫХ ЧИСЕЛ
// ============================================================

// Преобразуем введённую строку в целое число.
//
// strtol позволяет обнаружить неправильный ввод,
// например буквы вместо чисел.

int read_integer(int *number)
{
    char input[MAX_INPUT];

    int status = read_line(input, MAX_INPUT);

    if (status != 1) {
        return status;
    }

    if (input[0] == '\0') {
        return -1;
    }

    char *end;

    errno = 0;

    long value = strtol(input, &end, 10);

    // Пропускаем пробелы в конце строки.
    while (*end == ' ' || *end == '\t') {
        end++;
    }

    // Проверяем правильность преобразования.
    if (errno != 0 || *end != '\0' ||
        value < INT_MIN || value > INT_MAX) {

        return -1;
    }

    *number = (int)value;

    return 1;
}


// ============================================================
// 6. УНИВЕРСАЛЬНЫЙ ВВОД ЦЕЛЫХ ЧИСЕЛ
// ============================================================

// Функция запрашивает число и проверяет,
// находится ли оно в заданном диапазоне.

int input_integer(
    const char *message,
    int min,
    int max,
    int *result)
{
    while (1) {

        printf("%s", message);

        int value;

        int status = read_integer(&value);

        if (status == 0) {
            return 0;
        }

        if (status == -1 || value < min || value > max) {

            printf("Error: enter an integer from %d to %d.\n",
                   min, max);

            continue;
        }

        *result = value;

        return 1;
    }
}


// ============================================================
// 7. ПОЛУЧЕНИЕ ПУТИ К ДИРЕКТОРИИ
// ============================================================

// Пользователь вводит путь в обычной UTF-8 строке.
//
// Windows API использует широкие строки wchar_t,
// поэтому преобразуем UTF-8 в UTF-16.
//
// Это важно для корректной работы с русскими
// названиями папок и файлов.

int input_directory_path(wchar_t *path)
{
    char input[MAX_INPUT];

    while (1) {

        printf("\nEnter directory path: ");

        int status = read_line(input, MAX_INPUT);

        if (status == 0) {
            return 0;
        }

        if (status == -1 || input[0] == '\0') {

            printf("Error: invalid or empty path.\n");

            continue;
        }
// Удаляем кавычки в начале и конце пути,
// если пользователь ввёл путь в кавычках.

size_t input_length = strlen(input);

    if (input_length >= 2 &&
        input[0] == '"' &&
        input[input_length - 1] == '"') {

        // Убираем первую кавычку.
        memmove(input, input + 1, input_length - 1);

        // Убираем последнюю кавычку.
        input[input_length - 2] = '\0';
    }
        // Преобразуем UTF-8 в широкую строку.
        int converted = MultiByteToWideChar(
            CP_UTF8,
            MB_ERR_INVALID_CHARS,
            input,
            -1,
            path,
            MAX_PATH_LENGTH
        );

        if (converted == 0) {

            printf("Error: invalid path encoding or path too long.\n");

            continue;
        }

        // Проверяем, существует ли указанная директория.
        DWORD attributes = GetFileAttributesW(path);

        if (attributes == INVALID_FILE_ATTRIBUTES) {

            printf("Error: directory does not exist or is inaccessible.\n");

            continue;
        }

        // Проверяем, что это действительно директория,
        // а не обычный файл.
        if (!(attributes & FILE_ATTRIBUTE_DIRECTORY)) {

            printf("Error: the specified path is not a directory.\n");

            continue;
        }

        return 1;
    }
}


// ============================================================
// 8. ИНИЦИАЛИЗАЦИЯ СПИСКА ФАЙЛОВ
// ============================================================

// Выделяем первоначальную память под массив файлов.

int initialize_file_list(FileList *list)
{
    list->files = malloc(
        INITIAL_CAPACITY * sizeof(FileInfo)
    );

    if (list->files == NULL) {

        printf("Memory allocation error.\n");

        return 0;
    }

    list->count = 0;

    list->capacity = INITIAL_CAPACITY;

    return 1;
}


// ============================================================
// 9. УВЕЛИЧЕНИЕ РАЗМЕРА МАССИВА
// ============================================================

// Если файлов становится больше, чем позволяет
// текущая вместимость массива, увеличиваем её.
//
// Используем realloc, чтобы не создавать новый
// массив вручную и по возможности сохранить данные.

int expand_file_list(FileList *list)
{
    if (list->capacity > ((size_t)-1) / 2 / sizeof(FileInfo)) {

        printf("Error: too many files.\n");

        return 0;
    }

    size_t new_capacity = list->capacity * 2;

    FileInfo *new_files = realloc(
        list->files,
        new_capacity * sizeof(FileInfo)
    );

    if (new_files == NULL) {

        printf("Memory reallocation error.\n");

        return 0;
    }

    list->files = new_files;

    list->capacity = new_capacity;

    return 1;
}


// ============================================================
// 10. ДОБАВЛЕНИЕ ФАЙЛА В СПИСОК
// ============================================================

// Сохраняем имя и размер найденного файла
// в массиве FileInfo.

int add_file(
    FileList *list,
    const wchar_t *filename,
    unsigned long long size)
{
    // Если свободного места нет, расширяем массив.
    if (list->count == list->capacity) {

        if (!expand_file_list(list)) {
            return 0;
        }
    }

    // Копируем имя файла.
    wcscpy(
        list->files[list->count].filename,
        filename
    );

    // Записываем размер файла.
    list->files[list->count].size = size;

    // Увеличиваем количество элементов.
    list->count++;

    return 1;
}


// ============================================================
// 11. ЧТЕНИЕ СОДЕРЖИМОГО ДИРЕКТОРИИ
// ============================================================

// Находим все файлы в указанной директории.
//
// FindFirstFileW и FindNextFileW позволяют
// последовательно получать содержимое папки.
//
// Вложенные директории не добавляем в список.

int load_directory(
    const wchar_t *path,
    FileList *list)
{
    wchar_t search_path[MAX_PATH_LENGTH + 4];

    size_t length = wcslen(path);

    if (length + 3 >= MAX_PATH_LENGTH + 4) {

        printf("Error: directory path is too long.\n");

        return 0;
    }

    // Формируем шаблон поиска.
    // Например: C:\Users\Ivan\Students\*

    wcscpy(search_path, path);

    // Добавляем разделитель, если его нет.
    if (length > 0 &&
        search_path[length - 1] != L'\\' &&
        search_path[length - 1] != L'/') {

        wcscat(search_path, L"\\");
    }

    wcscat(search_path, L"*");

    WIN32_FIND_DATAW find_data;

    // Начинаем поиск файлов.
    HANDLE handle = FindFirstFileW(
        search_path,
        &find_data
    );

    if (handle == INVALID_HANDLE_VALUE) {

        printf("Error: cannot read directory contents.\n");

        return 0;
    }

    int success = 1;

    // Последовательно обрабатываем найденные элементы.
    do {

        // Пропускаем специальные элементы "." и "..".
        if (wcscmp(find_data.cFileName, L".") == 0 ||
            wcscmp(find_data.cFileName, L"..") == 0) {

            continue;
        }

        // Пропускаем вложенные папки.
        if (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {

            continue;
        }

        // Получаем размер файла.
        //
        // Windows хранит размер в двух частях:
        // старшие 32 бита и младшие 32 бита.
        //
        // Объединяем их в одно 64-битное число.

        unsigned long long file_size =
            ((unsigned long long)find_data.nFileSizeHigh << 32)
            |
            (unsigned long long)find_data.nFileSizeLow;

        // Добавляем файл в наш массив.
        if (!add_file(
                list,
                find_data.cFileName,
                file_size)) {

            success = 0;

            break;
        }

    } while (FindNextFileW(handle, &find_data));

    // Закрываем дескриптор поиска.
    FindClose(handle);

    return success;
}


// ============================================================
// 12. СРАВНЕНИЕ ДВУХ ФАЙЛОВ
// ============================================================

// Возвращаем:
// -1, если первый файл должен идти раньше;
//  0, если размеры одинаковы;
//  1, если первый файл должен идти позже.
//
// Параметр ascending определяет направление сортировки.
//
// ascending = 1 — по возрастанию.
// ascending = 0 — по убыванию.

int compare_files(
    const FileInfo *a,
    const FileInfo *b,
    int ascending)
{
    if (a->size < b->size) {
        return ascending ? -1 : 1;
    }

    if (a->size > b->size) {
        return ascending ? 1 : -1;
    }

    // Если размеры одинаковы, сравниваем имена.
    // Это делает порядок одинаковым при повторных запусках.
    return _wcsicmp(a->filename, b->filename);
}


// ============================================================
// 13. MERGE SORT — СОРТИРОВКА СЛИЯНИЕМ
// ============================================================

// Merge Sort работает по принципу "разделяй и властвуй".
//
// Сначала делим массив на две части.
// Затем сортируем каждую часть отдельно.
// После этого объединяем две отсортированные части.
//
// Сложность: O(n log n).
//
// Это основной алгоритм нашей программы.

void merge(
    FileInfo *files,
    FileInfo *temp,
    size_t left,
    size_t middle,
    size_t right,
    int ascending)
{
    size_t i = left;

    size_t j = middle + 1;

    size_t k = left;

    // Сравниваем элементы двух половин
    // и помещаем меньший (или больший)
    // во временный массив.

    while (i <= middle && j <= right) {

        if (compare_files(
                &files[i],
                &files[j],
                ascending) <= 0) {

            temp[k++] = files[i++];

        }
        else {

            temp[k++] = files[j++];
        }
    }

    // Если в первой половине остались элементы,
    // переносим их в конец временного массива.
    while (i <= middle) {

        temp[k++] = files[i++];
    }

    // Аналогично переносим остаток второй половины.
    while (j <= right) {

        temp[k++] = files[j++];
    }

    // Копируем отсортированные элементы
    // обратно в исходный массив.
    for (size_t p = left; p <= right; p++) {

        files[p] = temp[p];
    }
}


// Рекурсивная часть Merge Sort.

void merge_sort_recursive(
    FileInfo *files,
    FileInfo *temp,
    size_t left,
    size_t right,
    int ascending)
{
    // Если участок состоит из одного элемента,
    // он уже отсортирован.
    if (left >= right) {
        return;
    }

    // Находим середину участка.
    size_t middle = left + (right - left) / 2;

    // Сортируем левую половину.
    merge_sort_recursive(
        files,
        temp,
        left,
        middle,
        ascending
    );

    // Сортируем правую половину.
    merge_sort_recursive(
        files,
        temp,
        middle + 1,
        right,
        ascending
    );

    // Объединяем две отсортированные половины.
    merge(
        files,
        temp,
        left,
        middle,
        right,
        ascending
    );
}


// Главная функция запуска Merge Sort.

int merge_sort(
    FileInfo *files,
    size_t count,
    int ascending)
{
    if (count < 2) {
        return 1;
    }

    // Для объединения частей нужен временный массив.
    FileInfo *temp = malloc(count * sizeof(FileInfo));

    if (temp == NULL) {

        printf("Memory allocation error in Merge Sort.\n");

        return 0;
    }

    merge_sort_recursive(
        files,
        temp,
        0,
        count - 1,
        ascending
    );

    free(temp);

    return 1;
}


// ============================================================
// 14. QUICK SORT — БЫСТРАЯ СОРТИРОВКА
// ============================================================

// Quick Sort выбирает опорный элемент,
// разделяет массив на две части:
//
// в одной находятся элементы, которые должны
// идти раньше опорного;
//
// в другой — элементы, которые должны идти позже.
//
// Затем повторяет операцию для каждой части.
//
// Средняя сложность: O(n log n).
// Худшая сложность: O(n^2).

void quick_sort_recursive(
    FileInfo *files,
    long long left,
    long long right,
    int ascending)
{
    long long i = left;

    long long j = right;

    // Берём средний элемент как опорный.
    FileInfo pivot = files[left + (right - left) / 2];

    while (i <= j) {

        // Ищем элемент, который должен оказаться правее.
        while (compare_files(
                   &files[i],
                   &pivot,
                   ascending) < 0) {

            i++;
        }

        // Ищем элемент, который должен оказаться левее.
        while (compare_files(
                   &files[j],
                   &pivot,
                   ascending) > 0) {

            j--;
        }

        // Если указатели ещё не пересеклись,
        // меняем элементы местами.
        if (i <= j) {

            FileInfo temporary = files[i];

            files[i] = files[j];

            files[j] = temporary;

            i++;

            j--;
        }
    }

    // Рекурсивно сортируем левую часть.
    if (left < j) {

        quick_sort_recursive(
            files,
            left,
            j,
            ascending
        );
    }

    // Рекурсивно сортируем правую часть.
    if (i < right) {

        quick_sort_recursive(
            files,
            i,
            right,
            ascending
        );
    }
}


// Главная функция запуска Quick Sort.

void quick_sort(
    FileInfo *files,
    size_t count,
    int ascending)
{
    if (count < 2) {
        return;
    }

    quick_sort_recursive(
        files,
        0,
        (long long)count - 1,
        ascending
    );
}


// ============================================================
// 15. INSERTION SORT — СОРТИРОВКА ВСТАВКАМИ
// ============================================================

// Сортировка вставками работает следующим образом:
//
// Считаем, что первый элемент уже отсортирован.
// Берём следующий элемент.
// Ищем для него подходящее место в отсортированной части.
// Сдвигаем остальные элементы и вставляем его.
//
// Сложность: O(n^2).
//
// Алгоритм простой и удобный для понимания.

void insertion_sort(
    FileInfo *files,
    size_t count,
    int ascending)
{
    // Начинаем со второго элемента.
    for (size_t i = 1; i < count; i++) {

        // Сохраняем текущий элемент.
        FileInfo current = files[i];

        // j показывает позицию предыдущего элемента.
        long long j = (long long)i - 1;

        // Пока предыдущие элементы должны идти позже,
        // сдвигаем их на одну позицию вправо.
        while (j >= 0 &&
               compare_files(
                   &files[j],
                   &current,
                   ascending) > 0) {

            files[j + 1] = files[j];

            j--;
        }

        // Вставляем сохранённый элемент
        // на освободившееся место.
        files[j + 1] = current;
    }
}


// ============================================================
// 16. ВЫБОР МЕТОДА СОРТИРОВКИ
// ============================================================

// Предоставляем пользователю возможность
// выбрать один из трёх алгоритмов.

int select_sorting_method(int *method)
{
    printf("\n====================================\n");

    printf("          SORTING METHODS\n");

    printf("====================================\n");

    printf("1. Merge Sort\n");

    printf("2. Quick Sort\n");

    printf("3. Insertion Sort\n");

    printf("====================================\n");

    return input_integer(
        "Choose sorting method: ",
        1,
        3,
        method
    );
}


// ============================================================
// 17. ВЫБОР НАПРАВЛЕНИЯ СОРТИРОВКИ
// ============================================================

int select_sorting_order(int *ascending)
{
    printf("\n====================================\n");

    printf("          SORTING ORDER\n");

    printf("====================================\n");

    printf("1. Ascending (smallest first)\n");

    printf("2. Descending (largest first)\n");

    printf("====================================\n");

    int choice;

    if (!input_integer(
            "Choose sorting order: ",
            1,
            2,
            &choice)) {

        return 0;
    }

    *ascending = (choice == 1);

    return 1;
}


// ============================================================
// 18. ПРЕОБРАЗОВАНИЕ ИМЕНИ ФАЙЛА В UTF-8
// ============================================================

// Имена файлов хранятся в формате wchar_t.
// Для вывода в терминал преобразуем их в UTF-8.

int print_filename(const wchar_t *filename)
{
    char output[MAX_PATH * 4];

    int converted = WideCharToMultiByte(
        CP_UTF8,
        0,
        filename,
        -1,
        output,
        sizeof(output),
        NULL,
        NULL
    );

    if (converted == 0) {
        return 0;
    }

    printf("%s", output);

    return 1;
}


// ============================================================
// 19. ВЫВОД СПИСКА ФАЙЛОВ
// ============================================================

// Выводим отсортированный массив в виде таблицы.
//
// Для каждого файла показываем имя и размер в байтах.

void display_files(const FileInfo *files, size_t count)
{
    printf("\n");

    printf("============================================================\n");

    printf("                     SORTED FILES\n");

    printf("============================================================\n");

    printf("%-42s %18s\n", "FILE NAME", "SIZE (bytes)");

    printf("------------------------------------------------------------\n");

    if (count == 0) {

        printf("The directory contains no files.\n");

    }

    for (size_t i = 0; i < count; i++) {

        // Выводим имя файла.
        print_filename(files[i].filename);

        // Дополняем строку пробелами для таблицы.
        // Размер имени здесь не используется для сортировки.
        printf("%*s", 42 - (int)wcslen(files[i].filename), "");

        // Выводим размер файла.
        printf("%18llu\n", files[i].size);
    }

    printf("------------------------------------------------------------\n");

    printf("Total files: %zu\n", count);

    printf("============================================================\n");
}


// ============================================================
// 20. ВЫПОЛНЕНИЕ СОРТИРОВКИ И ИЗМЕРЕНИЕ ВРЕМЕНИ
// ============================================================

// Сортируем копию исходного списка.
//
// Благодаря этому можно многократно запускать
// разные алгоритмы на одном и том же наборе файлов.
//
// Измеряем время только самой сортировки,
// не включая чтение каталога и вывод таблицы.

int perform_sorting(
    const FileList *original,
    FileInfo **sorted_files,
    int method,
    int ascending)
{
    // Создаём копию исходного массива.
    FileInfo *copy = NULL;

    if (original->count > 0) {

        if (original->count > ((size_t)-1) / sizeof(FileInfo)) {

            printf("Error: too many files.\n");

            return 0;
        }

        copy = malloc(
            original->count * sizeof(FileInfo)
        );

        if (copy == NULL) {

            printf("Memory allocation error.\n");

            return 0;
        }

        memcpy(
            copy,
            original->files,
            original->count * sizeof(FileInfo)
        );
    }

    // Получаем частоту системного таймера.
    LARGE_INTEGER frequency;

    LARGE_INTEGER start_time;

    LARGE_INTEGER end_time;

    if (!QueryPerformanceFrequency(&frequency)) {

        printf("Timer initialization error.\n");

        free(copy);

        return 0;
    }

    // Начинаем измерение.
    QueryPerformanceCounter(&start_time);

    // Запускаем выбранный алгоритм.
    int success = 1;

    if (method == 1) {

        success = merge_sort(
            copy,
            original->count,
            ascending
        );
    }

    else if (method == 2) {

        quick_sort(
            copy,
            original->count,
            ascending
        );
    }

    else if (method == 3) {

        insertion_sort(
            copy,
            original->count,
            ascending
        );
    }

    // Заканчиваем измерение.
    QueryPerformanceCounter(&end_time);

    if (!success) {

        free(copy);

        return 0;
    }

    // Переводим разницу показаний таймера в секунды.
    double elapsed_time =
        (double)(end_time.QuadPart - start_time.QuadPart)
        / (double)frequency.QuadPart;

    printf("\nSorting method: ");

    if (method == 1) {
        printf("Merge Sort\n");
    }
    else if (method == 2) {
        printf("Quick Sort\n");
    }
    else {
        printf("Insertion Sort\n");
    }

    printf("Sorting time: %.9f seconds\n", elapsed_time);

    *sorted_files = copy;

    return 1;
}


// ============================================================
// 21. ОСВОБОЖДЕНИЕ ПАМЯТИ
// ============================================================

// Освобождаем память, которую ранее выделяли
// для массива файлов.

void free_file_list(FileList *list)
{
    free(list->files);

    list->files = NULL;

    list->count = 0;

    list->capacity = 0;
}


// ============================================================
// 22. ГЛАВНОЕ МЕНЮ
// ============================================================

int main(void)
{
    // Настраиваем консоль Windows на UTF-8.
    //
    // Это позволяет корректно отображать
    // русские имена файлов и папок.

    SetConsoleCP(CP_UTF8);

    SetConsoleOutputCP(CP_UTF8);

    printf("============================================\n");

    printf("              FILE MANAGER\n");

    printf("============================================\n");

    wchar_t directory[MAX_PATH_LENGTH];

    FileList file_list;

    // Главный цикл программы.
    while (1) {

        // Если пользователь ещё не выбрал папку,
        // запрашиваем её путь.
        if (!input_directory_path(directory)) {

            printf("\nInput interrupted.\n");

            return 1;
        }

        // Создаём список файлов.
        if (!initialize_file_list(&file_list)) {

            return 1;
        }

        // Загружаем содержимое папки.
        printf("\nReading directory contents...\n");

        if (!load_directory(directory, &file_list)) {

            free_file_list(&file_list);

            printf("Could not load directory.\n");

            continue;
        }

        printf("Directory successfully loaded.\n");

        printf("Found files: %zu\n", file_list.count);

        // Внутренний цикл позволяет многократно
        // сортировать одну и ту же папку.
        while (1) {

            int choice;

            printf("\n====================================\n");

            printf("              MAIN MENU\n");

            printf("====================================\n");

            printf("1. Sort files\n");

            printf("2. Change directory\n");

            printf("0. Exit\n");

            printf("====================================\n");

            if (!input_integer(
                    "Choose operation: ",
                    0,
                    2,
                    &choice)) {

                free_file_list(&file_list);

                printf("\nInput interrupted.\n");

                return 0;
            }

            // Выход из программы.
            if (choice == 0) {

                free_file_list(&file_list);

                printf("\nProgram terminated.\n");

                return 0;
            }

            // Пользователь хочет сменить папку.
            if (choice == 2) {

                free_file_list(&file_list);

                break;
            }

            // Пользователь хочет выполнить сортировку.
            if (choice == 1) {

                int method;

                int ascending;

                // Выбираем алгоритм.
                if (!select_sorting_method(&method)) {

                    free_file_list(&file_list);

                    printf("\nInput interrupted.\n");

                    return 0;
                }

                // Выбираем направление сортировки.
                if (!select_sorting_order(&ascending)) {

                    free_file_list(&file_list);

                    printf("\nInput interrupted.\n");

                    return 0;
                }

                // Получаем отсортированную копию.
                FileInfo *sorted_files = NULL;

                if (!perform_sorting(
                        &file_list,
                        &sorted_files,
                        method,
                        ascending)) {

                    printf("Sorting failed.\n");

                    continue;
                }

                // Выводим результат.
                display_files(
                    sorted_files,
                    file_list.count
                );

                // Освобождаем временную копию.
                free(sorted_files);
            }
        }
    }

    return 0;
}
