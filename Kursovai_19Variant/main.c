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