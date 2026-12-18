#include <stdio.h>
#include "perfume.h"

int main(void)
{
    perfume_list list;
    list.fr = NULL;
    list.lt = NULL;
    list.n = 0;

    load_PL(&list, "perfumes.txt");

    int choice;
    do {
        printf("\\n===== МАГАЗИН ПАРФЮМЕРИИ =====\\n");
        printf("1. Показать все парфюмы\\n");
        printf("2. Добавить парфюм\\n");
        printf("3. Удалить парфюм\\n");
        printf("4. Изменить парфюм\\n");
        printf("5. Найти по бренду\\n");
        printf("6. Сохранить\\n");
        printf("0. Выход\\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &choice) != 1) {
            printf("Введите число.\\n");
            while (getchar() != '\\n');
            continue;
        }

        switch (choice) {
            case 1: print_PL(&list); break;
            case 2: add_PL(&list); break;
            case 3: del_PL(&list); break;
            case 4: edit_PL(&list); break;
            case 5: search_PL(&list); break;
            case 6: save_PL(&list, "perfumes.txt"); break;
            case 0: save_PL(&list, "perfumes.txt"); break;
            default: printf("Нет такого пункта меню.\\n");
        }
    } while (choice != 0);

    free_PL(&list);
    return 0;
}
