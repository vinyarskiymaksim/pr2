#include <stddef.h>
#include <stdio.h>

#define MEMORY_SIZE 1024
static char memory_pool[MEMORY_SIZE];

// Заголовок
typedef struct Block
{
    size_t size;
    int free;
    struct Block *next;
} Block;

// Початок списку блоків
Block *freeList = (void *)memory_pool;

// Ініціалізація пулу пам'яті
void init_memory()
{
    freeList->size = MEMORY_SIZE - sizeof(Block);
    freeList->free = 1;
    freeList->next = NULL;
}

void *my_malloc(size_t size)
{
    Block *curr = freeList;

    // Шукаємо вільний блок
    while (curr)
    {
        if (curr->free && curr->size >= size)
        {
            // Чи можна розділити блок?
            if (curr->size > size + sizeof(Block))
            {
                Block *newBlock = (void *)((char *)curr + sizeof(Block) + size);
                newBlock->size = curr->size - size - sizeof(Block);
                newBlock->free = 1;
                newBlock->next = curr->next;

                curr->size = size;
                curr->next = newBlock;
            }
            curr->free = 0;
            // Повертаємо вказівник на пам'ять ПІСЛЯ заголовка
            return (void *)(curr + 1);
        }
        curr = curr->next;
    }
    return NULL; // Немає вільної пам'яті
}

void my_free(void *ptr)
{
    if (!ptr)
        return;

    // Отримуємо вказівник на заголовок
    Block *block = (Block *)ptr - 1;
    block->free = 1;

    // Простий механізм склеювання
    Block *curr = freeList;
    while (curr && curr->next)
    {
        if (curr->free && curr->next->free)
        {
            curr->size += curr->next->size + sizeof(Block);
            curr->next = curr->next->next;
        }
        curr = curr->next;
    }
}