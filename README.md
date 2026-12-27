# Формирование и анализ архива событий инфраструктуры

**Вариант 19 — SSD-хранилище**

**Уровень сложности — 1 (базовый)**

**Язык реализации — C**

**Автор — Сайкин Михаил Сергеевич, группа БТИИ-261**

## Описание проекта

SSD-накопители постоянно выполняют чтение и запись, и эти показатели полезно сохранять для анализа нагрузки. Программа принимает события из консоли, преобразует их в структуры `Event`, накапливает в буфере, пропускает дубликаты и сохраняет записи в `archive.csv`. В конце выводится число дубликатов и ошибочных строк.

## Материалы проекта

- [Исходный код](Kursovai_19Variant/main.c)
- [Пояснительная записка](kursovoi_Proect_Saikin_Mikhail_19_Variant.docx)
- [Блок-схемы алгоритмов](#блок-схемы-алгоритмов)

## Блок-схемы алгоритмов

### Рисунок 1. Общий алгоритм

![Общий алгоритм](images/Blokshema1.png)

### Рисунок 2. Проверка регламента

![Проверка регламента](images/Blokshema2.png)

### Рисунок 3. Запись в архив

![Запись в архив](images/Blokshema3.png)

## Индивидуальное задание

1. Принимать события в формате `час:минута disk reads writes`.
2. Хранить событие в структуре `Event` не более чем из пяти полей.
3. Архивировать буфер, когда выполнены хотя бы 2 из 3 условий: 60 минут, 100 записей, заполнение 96 %.
4. Удалять дубликаты.

## Входные данные

```text
10:00 ssd1 150 40
```

| Поле | Назначение | Пример |
|---|---|---:|
| `h` | Час, от 0 до 23 | 10 |
| `m` | Минута, от 0 до 59 | 00 |
| `disk` | Имя диска без пробелов, до 31 символа | ssd1 |
| `reads` | Число чтений | 150 |
| `writes` | Число записей | 40 |

События должны поступать в хронологическом порядке.

## Константы программы

| Константа | Значение | Назначение |
|---|---:|---|
| `CAPACITY` | 128 | Размер буфера |
| `TIME_LIMIT` | 60 | Интервал, минуты |
| `COUNT_LIMIT` | 100 | Порог по числу записей |
| `FILL_PERCENT` | 96 | Порог заполнения буфера, % |

## Алгоритм обработки

1. Строка читается функцией `fgets()` и разбирается в `Event`. Неверные строки считаются и пропускаются.
2. Дубликатом считается запись с тем же диском и временем, ещё не отправленная в архив.
3. Новая запись добавляется в буфер, после чего проверяется правило «2 из 3».
4. При выполнении правила буфер дописывается в `archive.csv` и очищается.
5. После окончания ввода сохраняется остаток.

## Основные функции

| Функция | Возвращает | Назначение |
|---|---|---|
| `parseEvent()` | 1 или 0 | Разбирает и проверяет строку |
| `isDuplicate()` | 1 или 0 | Ищет повтор в буфере |
| `needArchive()` | 1 или 0 | Проверяет регламент |
| `archive()` | 1 или 0 | Записывает буфер в файл |
| `main()` | 0 или 1 | Управляет вводом и обработкой |

## Сборка и запуск

### Visual Studio

1. Открыть проект и выполнить сборку.
2. Запустить сочетанием Ctrl + F5.
3. Ввести события, затем нажать Ctrl + Z и Enter.

### GCC

```bash
cd Kursovai_19Variant
gcc -std=c11 -Wall -Wextra main.c -o ssd.exe
./ssd.exe
```

## Демонстрация работы

Перед запуском удалите старый `archive.csv`.

### Ввод

```text
10:00 ssd1 150 40
10:00 ssd1 150 40
10:05 ssd2 90 10
25:00 ssd1 1 1
11:10 ssd1 200 55
```

### Вывод программы

```text
Архивировано записей: 3
Дубликатов: 1
Ошибочных строк: 1
```

### Содержимое archive.csv

```text
10:00;ssd1;150;40
10:05;ssd2;90;10
11:10;ssd1;200;55
```

## Исходный код программы

[Открыть main.c](Kursovai_19Variant/main.c)

<details>
<summary>Показать полный листинг на C</summary>

```c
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
}

// Дубликат: совпадают диск и время (линейный поиск)
int isDuplicate(const Event buf[], int n, const Event* e) {
    for (int i = 0; i < n; i++)
        if (strcmp(buf[i].disk, e->disk) == 0 && buf[i].h == e->h && buf[i].m == e->m)
            return 1;
    return 0;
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
```

</details>
