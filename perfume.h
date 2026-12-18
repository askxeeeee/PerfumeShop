#ifndef PERFUME_H
#define PERFUME_H

typedef struct Perfume {
    int id;
    char name[100];
    char brand[100];
    int volume;
    float price;
    int quant;
    struct Perfume *next;
    struct Perfume *prev;
} perfume;

typedef struct {
    perfume *fr;
    perfume *lt;
    int n;
} perfume_list;

void load_PL(perfume_list *list, const char *filename);
void save_PL(perfume_list *list, const char *filename);
void free_PL(perfume_list *list);
void add_PL(perfume_list *list);
void print_PL(perfume_list *list);
void del_PL(perfume_list *list);
void edit_PL(perfume_list *list);
void search_PL(perfume_list *list);

#endif
