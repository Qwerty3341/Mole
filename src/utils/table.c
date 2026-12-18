#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <table_info.h>

typedef struct {
    unsigned int number_of_rows;
    unsigned int number_of_cols;
    char* title;
    int* matrix;
} Table;

Table* create_table(unsigned int rows, unsigned int cols, char* title)
{
    Table* t = malloc(sizeof(Table));
    if (t == NULL)
        return NULL;

    t->number_of_rows = rows;
    t->number_of_cols = cols;
    t->title = title;

    t->matrix = calloc((size_t)rows * cols, sizeof(int));
    if (t->matrix == NULL) {
        free(t);
        return NULL;
    }
    return t;
}

int table_get_element(Table *t, unsigned int r, unsigned int c)
{
    return t->matrix[r * t->number_of_cols + c];
}

void table_set_value(Table *t, unsigned int r, unsigned int c, int value)
{
    t->matrix[r * t->number_of_cols + c] = value;
}

void table_destroy(Table *t) 
{
    if(t == NULL) return;

    free(t->matrix);
    free(t);
}

void make_line(char begin_char, unsigned int line_length)
{
    putchar(begin_char);
    for (unsigned int i = 0; i < line_length; i++)
        putchar('-');
    putchar(begin_char);
    putchar('\n');
}

const char* make_mole_header()
{
    return "| ██▄  ▄██  ▄▄▄  ▄▄    ▄▄▄▄▄ ▄▄▄▄▄ ▄▄▄▄▄ ▄▄▄▄▄▄ ▄▄▄▄ ▄▄ ▄▄ |\n"
           "| ██ ▀▀ ██ ██▀██ ██    ██▄▄  ██▄▄  ██▄▄    ██  ██▀▀▀ ██▄██ |\n"
           "| ██    ██ ▀███▀ ██▄▄▄ ██▄▄▄ ██    ██▄▄▄   ██  ▀████ ██ ██ |\n";
}
