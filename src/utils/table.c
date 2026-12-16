#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <table_info.h>

static const char* make_mole_header();
static void make_line(char begin_char, unsigned int line_length);
static void make_sub_header(const char* sub_header_title, const char* const columns[], size_t column_count);
static void make_rows(const char* const rows[], size_t row_count);

void make_table(void)
{
    /* Molefetch header */
    make_line('#', 60);
    printf("%s\n", make_mole_header());
    make_line('#', 60);

    /* Headers for info */
    // RAM
    make_sub_header(ram_header, ram_columns, ram_columns_count);
    make_rows(ram_info_rows, ram_info_rows_count);
    // Os Info
    make_sub_header(os_header, NULL, os_info_rows_count);
    make_rows(os_info_rows, os_info_rows_count);

}

static void make_line(char begin_char, unsigned int line_length)
{
    putchar(begin_char);
    for (unsigned int i = 0; i < line_length; i++)
        putchar('-');
    putchar(begin_char);
    putchar('\n');
}

static void make_sub_header(const char* sub_header_title, const char* const columns[], size_t column_count)
{
    /*NOTE
     * This function can recive the columns arg like NULL
     * if thats the case don't will print the columns for the table
     * */

    /* Header content */
    printf("| %s", sub_header_title);

    if (columns == NULL) {
        putchar('|');
        /* Final line */
        putchar('\n');
        make_line('|', 60);
    } else {
        for (size_t c = 0; c < column_count; c++) {
            printf("| %s ", columns[c]);
        }
        putchar('|');
        /* Final line */
        putchar('\n');
        make_line('|', 60);
    }
}

static const char* make_mole_header()
{
    return "| ██▄  ▄██  ▄▄▄  ▄▄    ▄▄▄▄▄ ▄▄▄▄▄ ▄▄▄▄▄ ▄▄▄▄▄▄ ▄▄▄▄ ▄▄ ▄▄ |\n"
           "| ██ ▀▀ ██ ██▀██ ██    ██▄▄  ██▄▄  ██▄▄    ██  ██▀▀▀ ██▄██ |\n"
           "| ██    ██ ▀███▀ ██▄▄▄ ██▄▄▄ ██    ██▄▄▄   ██  ▀████ ██ ██ |\n";
}

static void make_rows(const char* const rows[], size_t row_count)
{
    // The line for the header was done in the make_sub_header function
    for (size_t r = 0; r < row_count; r++) {
        printf("| %s :", rows[r]);
        putchar('\n');
    }

    // Final line
    make_line('|', 60);
}
