// Курсовой проект, вариант 19: SSD-хранилище
// Сайкин Михаил Сергеевич, группа БТИИ-261
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define CAPACITY 128      // размер буфера
#define TIME_LIMIT 60     // минут
#define COUNT_LIMIT 100   // записей
#define FILL_PERCENT 96   // заполнение буфера

typedef struct {
    int h, m;
    char disk[32];
    long long reads, writes;
} Event;

// Разбор строки формата "час:минута disk reads writes"
int parseEvent(const char* line, Event* e) {
    char extra;
    int count = sscanf(line, "%d:%d %31s %lld %lld %c",
        &e->h, &e->m, e->disk, &e->reads, &e->writes, &extra);

    return count == 5 && e->h >= 0 && e->h < 24 && e->m >= 0 && e->m < 60
        && e->reads >= 0 && e->writes >= 0;

    // Дубликат: совпадают диск и время (линейный поиск)
    int isDuplicate(const Event buf[], int n, const Event * e) {
        for (int i = 0; i < n; i++)
            if (strcmp(buf[i].disk, e->disk) == 0 && buf[i].h == e->h && buf[i].m == e->m)
                return 1;
        return 0;
    }
}

// Регламент: выполнены хотя бы 2 условия из 3
int needArchive(const Event buf[], int n) {
    if (n == 0) return 0;
    int first = buf[0].h * 60 + buf[0].m;
    int last = buf[n - 1].h * 60 + buf[n - 1].m;
    int span = (last - first + 1440) % 1440;   // переход через полночь

    int met = (span >= TIME_LIMIT)
        + (n >= COUNT_LIMIT)
        + (n * 100 >= CAPACITY * FILL_PERCENT);
    return met >= 2;
}

// Дописывает буфер в архив и очищает его
int archive(const Event buf[], int* n) {
    FILE* out = fopen("archive.csv", "a");
    if (out == NULL) return 0;
    for (int i = 0; i < *n; i++)
        fprintf(out, "%d:%02d;%s;%lld;%lld\n",
            buf[i].h, buf[i].m, buf[i].disk, buf[i].reads, buf[i].writes);

    if (fclose(out) != 0) return 0;
    printf("Архивировано записей: %d\n", *n);
    *n = 0;
    return 1;
}

int main(void) {
    Event buf[CAPACITY];
    int n = 0, duplicates = 0, errors = 0;
    char line[256];
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);   // русский текст в консоли
#endif

    while (fgets(line, sizeof(line), stdin)) {
        if (line[0] == '\n') continue;
        Event e;
        if (!parseEvent(line, &e)) { errors++; continue; }
        if (isDuplicate(buf, n, &e)) { duplicates++; continue; }
        if (n == CAPACITY) { printf("Буфер переполнен\n"); return 1; }
        buf[n++] = e;
        if (needArchive(buf, n) && !archive(buf, &n)) {
            printf("Ошибка записи архива\n");
            return 1;
        }
    }

    // Остаток сохраняем при завершении
    if (n > 0 && !archive(buf, &n)) {
        printf("Ошибка записи архива\n");
        return 1;
    }
    printf("Дубликатов: %d\nОшибочных строк: %d\n", duplicates, errors);
    return 0;
}