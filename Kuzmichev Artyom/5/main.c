/* Разработать прототип файлового менеджера с функцией показа файлов в заданном
каталоге, упорядоченных по возрастанию/убыванию размера.

Входные данные:
- путь до директории, в которой необходимо отсортировать содержимое;
- метод сортировки.

Выходные данные:
- отсортированный список имен файлов с указанием размера;
- время сортировки.

Программа должна предоставлять пользователю возможность сменить метод сортировки
и повторно формировать выходные данные.

Программа должна реализовывать диалог с пользователем посредством интерфейса,
который включает:
- возможность ввода пути до заданного каталога;
- возможность выбора метода сортировки;
- возможность просмотра отсортированного списка файлов с указанием размера.

Полный список методов сортировки задается отдельно. Методы, которые должен будет
реализовать каждый студент, также определяются отдельно. */

#include <stdio.h>
#include <string.h>
#include <time.h>

// определяем ось
#ifdef _WIN32
    #include <windows.h>
#else
    #include <dirent.h>
    #include <sys/stat.h>
#endif

struct FileItem {
    char name[260];
    long long size;
    int is_dir; // 1 - папка, 0 - файл
};


int main() {
    #ifdef _WIN32
        SetConsoleCP(CP_UTF8);
        SetConsoleOutputCP(CP_UTF8);
    #endif

    struct FileItem list[1000];
    int count = 0;
    char path[260];
    int choice = 0;

    printf("Enter a path ('.' = current folder)\n>>> ");
    fgets(path, sizeof(path), stdin);
    path[strcspn(path, "\r\n")] = 0; // убрали enter в конце

    #ifdef _WIN32
        char search_path[265]; // длина path + '\*'
        sprintf(search_path, "%s\\*", path);

        wchar_t w_search_path[265];
        MultiByteToWideChar(CP_UTF8, 0, search_path, -1, w_search_path, 265);

        WIN32_FIND_DATAW find_data;
        HANDLE hFind = FindFirstFileW(w_search_path, &find_data);

        if (hFind == INVALID_HANDLE_VALUE) {
            printf("An error occured while opening the directory\n");
            return 1;
        }

        do {
            if (wcscmp(find_data.cFileName, L".") == 0 || wcscmp(find_data.cFileName, L"..") == 0) { // избавились от служебных . и ..
                continue;
            }

            if (count >= 1000)
                break;

            WideCharToMultiByte(CP_UTF8, 0, find_data.cFileName, -1, list[count].name, sizeof(list[count].name), NULL, NULL);
            list[count].is_dir = (find_data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? 1 : 0;
            list[count].size = list[count].is_dir ? 0 : (((long long)find_data.nFileSizeHigh << 32) | find_data.nFileSizeLow);
            count++;
        } while (FindNextFileW(hFind, &find_data) != 0);

        FindClose(hFind);
    #else
        char full_path[525]; // длина path + '/' и ещё 260 на имя файла
        DIR *dir = opendir(path);
        if (dir == NULL) {
            printf("An error occured while opening the directory\n");
            return 1;
        }

        struct dirent *entry;
        struct stat info;

        while ((entry = readdir(dir)) != NULL && count < 1000) {
            if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) { // избавились от служебных . и ..
                continue;
            }

            sprintf(full_path, "%s/%s", path, entry->d_name);

            if (stat(full_path, &info) == 0) {
                strcpy(list[count].name, entry->d_name);
                list[count].is_dir = S_ISDIR(info.st_mode);
                list[count].size = list[count].is_dir ? 0 : info.st_size;
                count++;
            }
        }
        closedir(dir);
    #endif

    while (1) {
        printf("\nChoose sorting method:\n");
        printf("1 - small to big\n");
        printf("2 - big to small\n");
        printf("0 - exit\n>>> ");
        scanf("%d", &choice);

        if (choice == 0) {
            break;
        }

        clock_t start = clock();

        // сортировка пузырьком
        for (int i = 0; i < count - 1; i++) {
            for (int j = 0; j < count - i - 1; j++) {
                int need_swap = 0;

                if (choice == 1 && list[j].size > list[j + 1].size) {
                    need_swap = 1;
                } 
                else if (choice == 2 && list[j].size < list[j + 1].size) {
                    need_swap = 1;
                } 

                if (need_swap) {
                    struct FileItem temp = list[j];
                    list[j] = list[j + 1];
                    list[j + 1] = temp;
                }
            }
        }

        clock_t end = clock();
        double time_spent = (double)(end - start) / CLOCKS_PER_SEC;

        printf("\n%-30s    %s\n", "File", "Bytes");
        for (int i = 0; i < count; i++) {
            if (list[i].is_dir) {
                printf("%-30s    - (folder)\n", list[i].name);
            } else {
                printf("%-30s    %lld\n", list[i].name, list[i].size);
            }
        }
        printf("\nSorting time: %.6f seconds.\n", time_spent);
    }

    return 0;
}
