#include <stddef.h>

#ifndef TABLE
#define TABLE value

const char* make_mole_header();
void make_line(char begin_char, unsigned int line_length);
void make_sub_header(const char* sub_header_title, const char* const columns[], size_t column_count);
void make_rows(const char* const rows[], size_t row_count);


#endif /* ifndef TABLE */
