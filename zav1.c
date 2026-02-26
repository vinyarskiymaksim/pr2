#include <stdio.h>
#include <time.h>
#include <limits.h>

// Глобальні змінні для дослідження сегментів
int global_initialized = 42; // Потрапить у Data segment
int global_uninitialized;    // Потрапить у BSS segment

int main()
{
    time_t max_time;

    max_time = (time_t)INT_MAX; // 32-бітна межа
    printf("Архітектура: 32-bit\n");
    printf("Дата завершення: %s\n", ctime(&max_time));

    max_time = (time_t)LLONG_MAX; // 64-бітна межа
    printf("Архітектура: 64-bit\n");
    printf("Дата завершення: %s\n", ctime(&max_time));

    return 0;
}