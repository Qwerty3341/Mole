/******************************************************************************
 * File:             mole.c
 *
 * Author:           LAGT
 * Created:          12/18/26
 * Description:      Core of the system make mole fetch and fills them with the
 * necesary information
 *****************************************************************************/

#include "table.h"
#include <data_calculator.h>
#include <os_info.h>
#include <ram.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

static void make_ram_table(void);
static unsigned int* process_data(unsigned long initial_data, unsigned long division_persent);

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

void mole(void)
{
    make_mole_header();
    make_ram_table();
}

static void make_ram_table(void)
{
    // Subheader
    const char* ram_columns[] = { "Bytes", "GigaBytes", "TeraBytes", "Percent" };
    SubHeader ram_header = {
        "RAM INFO",
        ram_columns,
        ARRAY_SIZE(ram_columns)
    };
    write_subheader_with_columns(&ram_header);

    // Rows
    RamInfo ram = get_ram_info();
    unsigned int data_for_ram_total = process_data(ram.ram_available, ram.ram_available);
    write_row("RAM Total", data_for_ram_total, ARRAY_SIZE(data_for_ram_total));
}

/* static void make_os_info_table() { } */
/* static void make_cpu_gpu_table() { } */
/* static void make_resources_table() { } */
/* static void make_net_table() { } */
/* static void make_ip_table() { } */

static unsigned int* process_data(unsigned long initial_data,
    unsigned long division_persent)
{
    // Pass from Bytes -> GB -> TB -> %
    unsigned int* data = malloc(3 * sizeof *data);
    if (!data)
        return NULL;

    data[0] = (unsigned int)kb_to_gb(initial_data);
    data[1] = (unsigned int)kb_to_tb(initial_data);
    data[2] = (unsigned int)bytes_to_percent(initial_data, division_persent);
    return data;
}
