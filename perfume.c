#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "perfume.h"

void load_PL(perfume_list *list, const char *filename)
{
    FILE *file = fopen(filename, "r");
    if (file == NULL) return;

    int id, volume, quant;
    float price;
    char name[100], brand[100];

    while (fscanf(file, "%d %99s %99s %d %f %d",
                  &id, name, brand, &volume, &price, &quant) == 6) {
        perfume *item = malloc(sizeof(perfume));
        if (item == NULL) break;

        item->id = id;
        strcpy(item->name, name);
        strcpy(item->brand, brand);
        item->volume = volume;
        item->price = price;
        item->quant = quant;
        item->next = NULL;
        item->prev = list->lt;

        if (list->lt != NULL)
            list->lt->next = item;
        else
            list->fr = item;

        list->lt = item;
        list->n++;
    }

    fclose(file);
}

void save_PL(perfume_list *list, const char *filename)
{
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Не удалось сохранить файл.\\n");
        return;
    }

    perfume *current = list->fr;
    while (current != NULL) {
        fprintf(file, "%d %s %s %d %.2f %d\\n",
                current->id, current->name, current->brand,
                current->volume, current->price, current->quant);
        current = current->next;
    }

    fclose(file);
    printf("Данные сохранены.\\n");
}

void free_PL(perfume_list *list)
{
    perfume *current = list->fr;
    while (current != NULL) {
        perfume *next = current->next;
        free(current);
        current = next;
    }
    list->fr = NULL;
    list->lt = NULL;
    list->n = 0;
}

void add_PL(perfume_list *list)
{
    perfume *item = malloc(sizeof(perfume));
    if (item == NULL) {
        printf("Не удалось выделить память.\\n");
        return;
    }

    item->id = list->n == 0 ? 1 : list->lt->id + 1;
    printf("Название (одно слово): ");
    scanf("%99s", item->name);
    printf("Бренд (одно слово): ");
    scanf("%99s", item->brand);
    printf("Объём (мл): ");
    if (scanf("%d", &item->volume) != 1) {
        printf("Некорректный объём.\\n");
        free(item);
        while (getchar() != '\\n');
        return;
    }
    printf("Цена: ");
    if (scanf("%f", &item->price) != 1) {
        printf("Некорректная цена.\\n");
        free(item);
        while (getchar() != '\\n');
        return;
    }
    printf("Количество: ");
    if (scanf("%d", &item->quant) != 1) {
        printf("Некорректное количество.\\n");
        free(item);
        while (getchar() != '\\n');
        return;
    }

    item->next = NULL;
    item->prev = list->lt;
    if (list->lt != NULL)
        list->lt->next = item;
    else
        list->fr = item;
    list->lt = item;
    list->n++;
    printf("Парфюм добавлен.\\n");
}

void print_PL(perfume_list *list)
{
    if (list->fr == NULL) {
        printf("Список пуст.\\n");
        return;
    }

    perfume *current = list->fr;
    printf("\\nID  Название  Бренд  Объём(мл)  Цена  Количество\\n");
    while (current != NULL) {
        printf("%d  %s  %s  %d  %.2f  %d\\n",
               current->id, current->name, current->brand,
               current->volume, current->price, current->quant);
        current = current->next;
    }
}

void del_PL(perfume_list *list)
{
    int id;
    printf("Введите ID парфюма для удаления: ");
    if (scanf("%d", &id) != 1) {
        printf("Некорректный ID.\\n");
        while (getchar() != '\\n');
        return;
    }

    perfume *current = list->fr;
    while (current != NULL && current->id != id)
        current = current->next;

    if (current == NULL) {
        printf("Парфюм не найден.\\n");
        return;
    }

    if (current->prev != NULL)
        current->prev->next = current->next;
    else
        list->fr = current->next;

    if (current->next != NULL)
        current->next->prev = current->prev;
    else
        list->lt = current->prev;

    free(current);
    list->n--;
    printf("Парфюм удалён.\\n");
}

void edit_PL(perfume_list *list)
{
    int id;
    printf("Введите ID парфюма для изменения: ");
    if (scanf("%d", &id) != 1) {
        printf("Некорректный ID.\\n");
        while (getchar() != '\\n');
        return;
    }

    perfume *current = list->fr;
    while (current != NULL && current->id != id)
        current = current->next;

    if (current == NULL) {
        printf("Парфюм не найден.\\n");
        return;
    }

    printf("Новое название (одно слово): ");
    scanf("%99s", current->name);
    printf("Новый бренд (одно слово): ");
    scanf("%99s", current->brand);
    printf("Новый объём (мл): ");
    scanf("%d", &current->volume);
    printf("Новая цена: ");
    scanf("%f", &current->price);
    printf("Новое количество: ");
    scanf("%d", &current->quant);
    printf("Данные изменены.\\n");
}

void search_PL(perfume_list *list)
{
    char brand[100];
    printf("Введите бренд для поиска: ");
    scanf("%99s", brand);

    perfume *current = list->fr;
    int found = 0;
    while (current != NULL) {
        if (strcmp(current->brand, brand) == 0) {
            printf("%d  %s  %s  %d мл  %.2f  %d шт.\\n",
                   current->id, current->name, current->brand,
                   current->volume, current->price, current->quant);
            found = 1;
        }
        current = current->next;
    }

    if (!found)
        printf("Парфюм этого бренда не найден.\\n");
}
