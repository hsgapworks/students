#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <windows.h>

struct fitem {
    char name[MAX_PATH];
    unsigned long long sz;
};

static int cmp_up(const void* a, const void* b) {
    const struct fitem* x = (const struct fitem*)a;
    const struct fitem* y = (const struct fitem*)b;
    if (x->sz < y->sz) return -1;
    if (x->sz > y->sz) return 1;
    return strcmp(x->name, y->name);
}

static int cmp_down(const void* a, const void* b) {
    return -cmp_up(a, b);
}

static struct fitem* read_dir(const char* path, int* cnt) {
    char mask[MAX_PATH];
    snprintf(mask, sizeof(mask), "%s\\*", path);

    WIN32_FIND_DATAA fd;
    HANDLE h = FindFirstFileA(mask, &fd);
    *cnt = 0;
    if (h == INVALID_HANDLE_VALUE) {
        return NULL;
    }

    int cap = 16;
    struct fitem* arr = (struct fitem*)malloc((size_t)cap * sizeof(struct fitem));
    if (!arr) {
        FindClose(h);
        return NULL;
    }

    do {
        if ((fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == 0) {
            if (*cnt == cap) {
                cap *= 2;
                struct fitem* tmp = (struct fitem*)realloc(arr, (size_t)cap * sizeof(struct fitem));
                if (!tmp) break;
                arr = tmp;
            }
            strncpy(arr[*cnt].name, fd.cFileName, MAX_PATH - 1);
            arr[*cnt].name[MAX_PATH - 1] = '\0';
            ULARGE_INTEGER u;
            u.LowPart = fd.nFileSizeLow;
            u.HighPart = fd.nFileSizeHigh;
            arr[*cnt].sz = u.QuadPart;
            (*cnt)++;
        }
    } while (FindNextFileA(h, &fd));

    FindClose(h);
    return arr;
}

static void show_list(const struct fitem* arr, int cnt, double sec) {
    for (int i = 0; i < cnt; i++) {
        printf("%s Ч %llu\n", arr[i].name, arr[i].sz);
    }
    printf("¬рем€: %.6f с\n", sec);
}

int main(void) {
    setlocale(LC_ALL, "Russian");
    char path[MAX_PATH];
    int cnt = 0;

    printf("ѕуть к каталогу: ");
    if (scanf("%259s", path) != 1) {
        return 1;
    }

    struct fitem* arr = read_dir(path, &cnt);
    if (!arr) {
        printf("ќшибка открыти€ каталога\n");
        return 1;
    }

    int mode = 0;
    while (1) {
        printf("\n1-возрастание, 2-убывание, 0-выход: ");
        if (scanf("%d", &mode) != 1 || mode == 0) {
            break;
        }

        clock_t t0 = clock();
        if (mode == 2) {
            qsort(arr, (size_t)cnt, sizeof(struct fitem), cmp_down);
        }
        else {
            qsort(arr, (size_t)cnt, sizeof(struct fitem), cmp_up);
        }
        clock_t t1 = clock();

        show_list(arr, cnt, (double)(t1 - t0) / CLOCKS_PER_SEC);
    }

    free(arr);
    return 0;
}