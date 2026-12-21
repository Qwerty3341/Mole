#ifndef TABLE
#define TABLE value

typedef struct {
    unsigned int number_of_rows;
    unsigned int number_of_cols;
    char** columns_names;
    char** rows_names;
    char* title;
    int* matrix;
} Table;

Table* create_table(unsigned int rows, unsigned int cols, char* title);
void table_print(Table* t);
void fill_cols_format(Table* t, char** cols_arr);
void fill_rows_format(Table* t, char** rows_arr);
void format_table(Table* t);
void table_destroy(Table* t);

#endif /* ifndef TABLE */
