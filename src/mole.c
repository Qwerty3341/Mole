/******************************************************************************
 * File:             mole.c
 *
 * Author:           LAGT
 * Created:          12/18/26
 * Description:      Core of the system make mole fetch and fills them with the
 * necesary information
 *****************************************************************************/

#include "table.h"
#include <os_info.h>
#include <ram.h>
#include <stdio.h>

/* Section titles */
static char* const ram_header = "RAM INFO";
/* static char* const resources_header = "RESOURCES"; */
/* static char* const cpu_gpu_header = "CPU / GPU"; */
/* static char* const os_header = "OS INFO"; */
/* static char* const net_header = "NET INFO"; */

/* Columns */
static char* ram_columns[] = { "Bytes", "GigaBytes", "TeraBytes", "Percent" };
/* static size_t ram_columns_count = sizeof(ram_columns) / sizeof(ram_columns[0]); */
/* static char* const resources_columns[] = { "Bytes", "GigaBytes", "TeraBytes", "Percent" }; */
/* static size_t resources_columns_count = sizeof(resources_columns) / sizeof(resources_columns[0]); */
/* static char* const cpu_gpu_columns[] = { "Percent", "Frequency", "Cores" }; */
/* static size_t cpu_gpu_columns_count = sizeof(cpu_gpu_columns) / sizeof(cpu_gpu_columns[0]); */
/* static char* const net_columns[] = { "B/s", "KB/s", "MB/s", "Total" }; */
/* static size_t net_columns_count = sizeof(net_columns) / sizeof(net_columns[0]); */

/* Rows */
static char* ram_rows[] = { "RAM Total", "RAM Free", "RAM Available", "Swap Total", "Swap Free" };
/* static const size_t ram_info_rows_count = sizeof(ram_info_rows) / sizeof(ram_info_rows[0]); */
/* static const char* const resources_rows[] = { "Disk Usage", "Disk Free", "VRAM Total", "VRAM Used" }; */
/* static const size_t resources_rows_count = sizeof(resources_rows) / sizeof(resources_rows[0]); */
/* static const char* const cpu_gpu_rows[] = { "CPU Usage", "CPU Free", "GPU Usage" }; */
/* static const size_t cpu_gpu_rows_count = sizeof(cpu_gpu_rows) / sizeof(cpu_gpu_rows[0]); */
/* static const char* const os_info_rows[] = { "OS", "Distro", "Hostname", "Kernel", "Compilation", "Architecture", "Packages" }; */
/* static const size_t os_info_rows_count = sizeof(os_info_rows) / sizeof(os_info_rows[0]); */
/* static const char* const net_rows[] = { "Upload", "Download" }; */
/* static const size_t net_rows_count = sizeof(net_rows) / sizeof(net_rows[0]); */
/* static const char* const net_extra_rows[] = { "IP" }; */
/* static const size_t net_extra_rows_count = sizeof(net_extra_rows) / sizeof(net_extra_rows[0]); */

static void make_ram_table();
static const char* make_mole_header();
static void make_mole_fetch();
/* static void make_os_info_table(); */
/* static void make_cpu_gpu_table(); */
/* static void make_resources_table(); */
/* static void make_net_table(); */
/* static void make_ip_table(); */

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

void mole()
{
    make_mole_fetch();
}

static void make_mole_fetch()
{
    make_mole_header();
    make_ram_table();
}

static void make_ram_table()
{
    /* RamInfo ram_info = { 0 }; */
    Table* ram_table = create_table(ARRAY_SIZE(ram_rows), ARRAY_SIZE(ram_columns), ram_header);
    if (ram_table == NULL)
        return;
    fill_rows_format(ram_table, ram_rows);
    fill_cols_format(ram_table, ram_columns);
    format_table(ram_table);
    table_destroy(ram_table);
}

/* static void make_os_info_table() { } */
/* static void make_cpu_gpu_table() { } */
/* static void make_resources_table() { } */
/* static void make_net_table() { } */
/* static void make_ip_table() { } */

static const char* make_mole_header()
{
    return "| ██▄  ▄██  ▄▄▄  ▄▄    ▄▄▄▄▄ ▄▄▄▄▄ ▄▄▄▄▄ ▄▄▄▄▄▄ ▄▄▄▄ ▄▄ ▄▄ |\n"
           "| ██ ▀▀ ██ ██▀██ ██    ██▄▄  ██▄▄  ██▄▄    ██  ██▀▀▀ ██▄██ |\n"
           "| ██    ██ ▀███▀ ██▄▄▄ ██▄▄▄ ██    ██▄▄▄   ██  ▀████ ██ ██ |\n";
}
