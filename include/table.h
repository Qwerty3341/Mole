#ifndef TABLE
#define TABLE value

#include <stddef.h>

typedef struct {
    const char* name;
    const char* const* columns;
    size_t ncols;
} SubHeader;

void make_mole_header();
void write_subheader_with_columns(SubHeader* s);
void write_subheader_without_columns();
void write_rows(const char* name, const char* const* data_arr, size_t arr_size);
void write_ip_table();
void write_row(const char* name, const char* const* data_arr, size_t arr_size);

#endif /* ifndef TABLE */
