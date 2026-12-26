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