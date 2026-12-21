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
 * 2. Write a row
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

void write_subheader_with_columns(SubHeader *s)
{
    printf("|%s", s->name);
    for (size_t e = 0; e < s->ncols; e++) {
        printf("|%s|", s->columns[e]);
    }
    printf("\n");
    printf("\n");
}

void write_subheader_without_columns()
{ }


