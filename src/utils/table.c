/******************************************************************************
 * File:             table.c
 *
 * Author:           Qwerty
 * Created:          12/20/26
 * Description:      Core of the molefetch functions, here will generate the
 *                   design of the ../../docs/design3.txt
 *****************************************************************************/

/*ALGORITHM:
 * 1. Write the molefetch header
 * 2. Write SubHeader
 * 3. Write rows
 * */

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <table.h>

const char* MOLE_HEADER = "| ██▄  ▄██  ▄▄▄  ▄▄    ▄▄▄▄▄ ▄▄▄▄▄ ▄▄▄▄▄ ▄▄▄▄▄▄ ▄▄▄▄ ▄▄ ▄▄ |\n"
                          "| ██ ▀▀ ██ ██▀██ ██    ██▄▄  ██▄▄  ██▄▄    ██  ██▀▀▀ ██▄██ |\n"
                          "| ██    ██ ▀███▀ ██▄▄▄ ██▄▄▄ ██    ██▄▄▄   ██  ▀████ ██ ██ |\n";

void make_line(char begin_char, unsigned int line_length)
{
    putchar(begin_char);
    for (unsigned int i = 0; i < line_length; i++)
        putchar('-');
    putchar(begin_char);
    putchar('\n');
}

void make_mole_header()
{
    make_line('#', 58);
    printf("%s", MOLE_HEADER);
}

void write_subheader_with_columns(SubHeader* s)
{
    printf("|%s", s->name);
    for (size_t e = 0; e < s->ncols; e++) {
        printf("|%s|", s->columns[e]);
    }
    printf("\n");
}

void write_subheader_without_columns(char* subheader_name)
{
    printf("|%s|", subheader_name);
    printf("\n");
}

void write_row(const char* name, const char* const* data_arr, size_t arr_size)
{
    printf("|%s:", name);
    for (size_t i = 0; i < arr_size; i++) {
        printf("%s|", data_arr[i]);
    }
    printf("\n");
}
