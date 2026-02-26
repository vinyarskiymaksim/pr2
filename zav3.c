#include <stdio.h>
#include <stdlib.h>

int global_data = 10;

int global_bss;

void check_stack(int level)
{
    double large_array[1000];
    printf("Масив %d, адреса:       %p\n", level, (void *)&large_array);
    if (level < 3)
    {
        check_stack(level + 1);
    }
}

int main()
{
    void *heap_ptr = malloc(16);
    int i;

    printf("--- Адреси сегментів у пам'яті ---\n");
    printf("Код (Text segment):    %p\n", (void *)check_stack);
    printf("Дані (Data segment):   %p\n", (void *)&global_data);
    printf("BSS (BSS segment):     %p\n", (void *)&global_bss);
    printf("Купа (Heap):           %p\n", heap_ptr);
    printf("Стек (Stack):          %p\n", (void *)&i);

    check_stack(1);

    free(heap_ptr);
    return 0;
}