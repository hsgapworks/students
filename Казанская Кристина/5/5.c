#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>
#include <stdbool.h>

#define MAX_PATH_LEN 260
#define MAX_FILES 10000
#define NAME_LEN 260

typedef struct {
    char name[NAME_LEN];
    long long size;
} FileInfo;

FileInfo files[MAX_FILES];
int filesCount = 0;

char currentPath[MAX_PATH_LEN] = "";

void clearLine(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

bool loadDirectory(const char* path) {
    WIN32_FIND_DATAA findData;
    char searchPath[MAX_PATH_LEN];
    
    snprintf(searchPath, sizeof(searchPath), "%s\\*", path);
    
    HANDLE hFind = FindFirstFileA(searchPath, &findData);
    if (hFind == INVALID_HANDLE_VALUE) {
        printf("Ошибка: не удалось открыть директорию \"%s\"\n", path);
        return false;
    }
    
    filesCount = 0;
    
    do {
        if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            if (filesCount < MAX_FILES) {
                strncpy(files[filesCount].name, findData.cFileName, NAME_LEN - 1);
                files[filesCount].name[NAME_LEN - 1] = '\0';
                files[filesCount].size = ((long long)findData.nFileSizeHigh << 32) | findData.nFileSizeLow;
                filesCount++;
            }
        }
    } while (FindNextFileA(hFind, &findData) && filesCount < MAX_FILES);
    
    FindClose(hFind);
    return true;
}

void swapFiles(int i, int j) {
    FileInfo temp = files[i];
    files[i] = files[j];
    files[j] = temp;
}

void bubbleSortAsc(void) {
    for (int i = 0; i < filesCount - 1; i++) {
        for (int j = 0; j < filesCount - i - 1; j++) {
            if (files[j].size > files[j + 1].size) {
                swapFiles(j, j + 1);
            }
        }
    }
}

void bubbleSortDesc(void) {
    for (int i = 0; i < filesCount - 1; i++) {
        for (int j = 0; j < filesCount - i - 1; j++) {
            if (files[j].size < files[j + 1].size) {
                swapFiles(j, j + 1);
            }
        }
    }
}

void insertionSortAsc(void) {
    for (int i = 1; i < filesCount; i++) {
        FileInfo key = files[i];
        int j = i - 1;
        while (j >= 0 && files[j].size > key.size) {
            files[j + 1] = files[j];
            j--;
        }
        files[j + 1] = key;
    }
}

void insertionSortDesc(void) {
    for (int i = 1; i < filesCount; i++) {
        FileInfo key = files[i];
        int j = i - 1;
        while (j >= 0 && files[j].size < key.size) {
            files[j + 1] = files[j];
            j--;
        }
        files[j + 1] = key;
    }
}

void selectionSortAsc(void) {
    for (int i = 0; i < filesCount - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < filesCount; j++) {
            if (files[j].size < files[minIdx].size) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swapFiles(i, minIdx);
        }
    }
}

void selectionSortDesc(void) {
    for (int i = 0; i < filesCount - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < filesCount; j++) {
            if (files[j].size > files[maxIdx].size) {
                maxIdx = j;
            }
        }
        if (maxIdx != i) {
            swapFiles(i, maxIdx);
        }
    }
}

int partitionAsc(int low, int high) {
    long long pivot = files[high].size;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (files[j].size <= pivot) {
            i++;
            swapFiles(i, j);
        }
    }
    swapFiles(i + 1, high);
    return i + 1;
}

int partitionDesc(int low, int high) {
    long long pivot = files[high].size;
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (files[j].size >= pivot) {
            i++;
            swapFiles(i, j);
        }
    }
    swapFiles(i + 1, high);
    return i + 1;
}

void quickSortAscRecursive(int low, int high) {
    if (low < high) {
        int pi = partitionAsc(low, high);
        quickSortAscRecursive(low, pi - 1);
        quickSortAscRecursive(pi + 1, high);
    }
}

void quickSortDescRecursive(int low, int high) {
    if (low < high) {
        int pi = partitionDesc(low, high);
        quickSortDescRecursive(low, pi - 1);
        quickSortDescRecursive(pi + 1, high);
    }
}

void quickSortAsc(void) {
    if (filesCount > 0) {
        quickSortAscRecursive(0, filesCount - 1);
    }
}

void quickSortDesc(void) {
    if (filesCount > 0) {
        quickSortDescRecursive(0, filesCount - 1);
    }
}

void printFiles(void) {
    if (filesCount == 0) {
        printf("Директория пуста или не загружена.\n");
        return;
    }
    
    printf("\n%-50s %15s\n", "Имя файла", "Размер (байт)");
    printf("--------------------------------------------------------------\n");
    
    for (int i = 0; i < filesCount; i++) {
        printf("%-50s %15lld\n", files[i].name, files[i].size);
    }
    
    printf("--------------------------------------------------------------\n");
    printf("Всего файлов: %d\n\n", filesCount);
}

int main(void) {
    setlocale(LC_ALL, "");
    
    int choice;
    bool pathLoaded = false;
    
    while (1) {
        printf("=== Файловый менеджер ===\n");
        printf("1 - Ввести путь к директории\n");
        printf("2 - Показать файлы (без сортировки)\n");
        printf("3 - Сортировка пузырьком (по возрастанию)\n");
        printf("4 - Сортировка пузырьком (по убыванию)\n");
        printf("5 - Сортировка вставками (по возрастанию)\n");
        printf("6 - Сортировка вставками (по убыванию)\n");
        printf("7 - Сортировка выбором (по возрастанию)\n");
        printf("8 - Сортировка выбором (по убыванию)\n");
        printf("9 - Быстрая сортировка (по возрастанию)\n");
        printf("10 - Быстрая сортировка (по убыванию)\n");
        printf("0 - Выход\n");
        printf("Выбор: ");
        
        if (scanf("%d", &choice) != 1) {
            clearLine();
            printf("Ошибка ввода.\n");
            continue;
        }
        clearLine();
        
        if (choice == 0) {
            break;
        }
        
        if (choice == 1) {
            printf("Введите путь к директории: ");
            if (fgets(currentPath, sizeof(currentPath), stdin) != NULL) {
                size_t len = strlen(currentPath);
                if (len > 0 && currentPath[len - 1] == '\n') {
                    currentPath[len - 1] = '\0';
                }
                
                if (loadDirectory(currentPath)) {
                    pathLoaded = true;
                    printf("Загружено файлов: %d\n", filesCount);
                } else {
                    pathLoaded = false;
                }
            }
            printf("\n");
            continue;
        }
        
        if (!pathLoaded) {
            printf("Сначала введите путь к директории (пункт 1).\n\n");
            continue;
        }
        
        if (choice >= 2 && choice <= 10) {
            loadDirectory(currentPath);
            
            clock_t start = clock();
            
            switch (choice) {
                case 2:
                    break;
                case 3:
                    bubbleSortAsc();
                    break;
                case 4:
                    bubbleSortDesc();
                    break;
                case 5:
                    insertionSortAsc();
                    break;
                case 6:
                    insertionSortDesc();
                    break;
                case 7:
                    selectionSortAsc();
                    break;
                case 8:
                    selectionSortDesc();
                    break;
                case 9:
                    quickSortAsc();
                    break;
                case 10:
                    quickSortDesc();
                    break;
            }
            
            clock_t end = clock();
            double timeSpent = (double)(end - start) / CLOCKS_PER_SEC;
            
            printf("Директория: %s\n", currentPath);
            printFiles();
            printf("Время сортировки: %.6f сек.\n\n", timeSpent);
        } else {
            printf("Неверный выбор.\n\n");
        }
    }
    
    return 0;
}