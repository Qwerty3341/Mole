/* Table struct:
 *     unsigned int number_of_rows
 *     unsigned int number_of_cols
 *     char* title
 *     int* matrix
 * */

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <table.h>

/* static void format_table(Table* t); */
/* static void format_spaces_of_table(Table* t); */
int table_get_element(Table* t, unsigned int r, unsigned int c);
void table_set_value(Table* t, unsigned int r, unsigned int c, int value);
void table_destroy(Table* t);
void make_line(char begin_char, unsigned int line_length);

Table* create_table(unsigned int rows, unsigned int cols, char* title)
{
    Table* t = malloc(sizeof(Table));
    if (t == NULL)
        return NULL;

    t->number_of_rows = rows;
    t->number_of_cols = cols;
    t->title = title;
    t->columns_names = NULL;
    t->rows_names = NULL;

    t->matrix = calloc((size_t)rows * cols, sizeof(int));
    if (t->matrix == NULL) {
        free(t);
        return NULL;
    }
    return t;
}

void fill_cols_format(Table* t, char** cols_arr)
{
    t->columns_names = cols_arr;
}

void fill_rows_format(Table* t, char** rows_arr)
{
    t->rows_names = rows_arr;
}

void format_table(Table* t)
{
    size_t label_w = strlen(t->title) + 4; /* "   " + title + " " */
    for (unsigned int r = 0; r < t->number_of_rows; r++) {
        size_t w = strlen(t->rows_names[r]) + 3; /* " " + name + "  " (before ':') */
        if (w > label_w)
            label_w = w;
    }

    size_t cols_w = 0;
    for (unsigned int c = 0; c < t->number_of_cols; c++) {
        cols_w += strlen(t->columns_names[c]) + 2; /* spaces around name */
        if (c + 1 < t->number_of_cols)
            cols_w += 1; /* '|' between columns */
    }

    size_t inner = label_w + 1 + cols_w; /* content between borders */

    make_line('|', (unsigned int)inner);

    /* header: title + columns */
    printf("|   %s", t->title);
    for (size_t i = 3 + strlen(t->title); i < label_w; i++)
        putchar(' ');
    putchar('|');
    for (unsigned int c = 0; c < t->number_of_cols; c++) {
        printf(" %s |", t->columns_names[c]);
    }
    putchar('\n');

    make_line('|', (unsigned int)inner);

    /* rows */
    for (unsigned int r = 0; r < t->number_of_rows; r++) {
        printf("| %s", t->rows_names[r]);
        for (size_t i = 1 + strlen(t->rows_names[r]); i < label_w; i++)
            putchar(' ');
        putchar(':');
        for (size_t i = 0; i < cols_w; i++)
            putchar(' ');
        printf("|\n");
    }

    make_line('|', (unsigned int)inner);
}

void fill_table_data(Table *t, , char* const) {
    
}

void format_spaces_of_table(Table* t)
{
    (void)t;
}

int table_get_element(Table* t, unsigned int r, unsigned int c)
{
    return t->matrix[r * t->number_of_cols + c];
}

void table_set_value(Table* t, unsigned int r, unsigned int c, int value)
{
    t->matrix[r * t->number_of_cols + c] = value;
}

void table_destroy(Table* t)
{
    if (t == NULL)
        return;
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

void table_print(Table* t)
{
    size_t total = t->number_of_cols * t->number_of_rows;
    for (size_t e = 0; e < total; e++) {
        printf("%d ", t->matrix[e]);
    }
}
