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
#include <ip.h>
#include <os_info.h>
#include <stddef.h>
#include <stdio.h>

#include <ram.h>
#include <resources.h>

typedef struct {
    char bytes[32];
    char gb[32];
    char tb[32];
    char percent[32];
} RowValues;

static void make_ram_table(void);
static void make_resources_table(void);
static void make_os_info_table(void);
static void make_ip_table(void);
static RowValues pass_data_to_units(unsigned long kb, unsigned long total_kb);
static RowValues pass_bytes_to_units(unsigned long long bytes, unsigned long long total_bytes);

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

void mole(void)
{
    make_mole_header();
    make_ram_table();
    make_resources_table();
    make_os_info_table();
    /* make_net_table(); */
    make_ip_table();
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

    /*---------------*
     * Writing Rows
     *--------------*/

    RamInfo ram = get_ram_info();

    // ram_total;
    RowValues ram_total_info = pass_data_to_units(ram.ram_total, ram.ram_total);
    const char* ram_total_values[] = { ram_total_info.bytes, ram_total_info.gb, ram_total_info.tb, ram_total_info.percent };
    write_row("RAM Total", ram_total_values, ARRAY_SIZE(ram_total_values));

    // ram_free;
    RowValues ram_free_info = pass_data_to_units(ram.ram_free, ram.ram_total);
    const char* ram_free_values[] = { ram_free_info.bytes, ram_free_info.gb, ram_free_info.tb, ram_free_info.percent };
    write_row("RAM Free", ram_free_values, ARRAY_SIZE(ram_free_values));

    // ram_available;
    RowValues ram_available_info = pass_data_to_units(ram.ram_available, ram.ram_total);
    const char* ram_available_values[] = { ram_available_info.bytes, ram_available_info.gb, ram_available_info.tb, ram_available_info.percent };
    write_row("RAM Available", ram_available_values, ARRAY_SIZE(ram_available_values));

    // swap_total;
    RowValues swap_total_info = pass_data_to_units(ram.swap_total, ram.swap_total);
    const char* swap_total_values[] = { swap_total_info.bytes, swap_total_info.gb, swap_total_info.tb, swap_total_info.percent };
    write_row("Swap Total", swap_total_values, ARRAY_SIZE(swap_total_values));

    // swap_free;
    RowValues swap_free_info = pass_data_to_units(ram.swap_free, ram.swap_total);
    const char* swap_free_values[] = { swap_free_info.bytes, swap_free_info.gb, swap_free_info.tb, swap_free_info.percent };
    write_row("Swap Free", swap_free_values, ARRAY_SIZE(swap_free_values));
}

static void make_resources_table(void)
{
    // SubHeader
    const char* resources_columns[] = { "Bytes", "GigaBytes", "TeraBytes", "Percent" };
    SubHeader resources_header = {
        "RESOURSES",
        resources_columns,
        ARRAY_SIZE(resources_columns),
    };
    write_subheader_with_columns(&resources_header);

    /*---------------*
     * Writing Rows
     *--------------*/
    Resources resources_info = get_resources_info();

    // disk_total
    RowValues disk_total_info = pass_bytes_to_units(resources_info.disk_total, resources_info.disk_total);
    const char* disk_total_values[] = { disk_total_info.bytes, disk_total_info.gb, disk_total_info.tb, disk_total_info.percent };
    write_row("Disk Total", disk_total_values, ARRAY_SIZE(disk_total_values));

    // disk_used
    RowValues disk_used_info = pass_bytes_to_units(resources_info.disk_used, resources_info.disk_total);
    const char* disk_used_values[] = { disk_used_info.bytes, disk_used_info.gb, disk_used_info.tb, disk_used_info.percent };
    write_row("Disk Used", disk_used_values, ARRAY_SIZE(disk_used_values));

    // disk_free
    RowValues disk_free_info = pass_bytes_to_units(resources_info.disk_free, resources_info.disk_total);
    const char* disk_free_values[] = { disk_free_info.bytes, disk_free_info.gb, disk_free_info.tb, disk_free_info.percent };
    write_row("Disk Free", disk_free_values, ARRAY_SIZE(disk_free_values));
}

/* static void make_cpu_gpu_table() { } */

static void make_os_info_table(void)
{
    // Subheader
    write_subheader_without_columns("OS INFO");

    // Rows
    OsInfo os_data = get_os_info();

    const char* os_values[] = { os_data.os_name };
    write_row("OS", os_values, ARRAY_SIZE(os_values));

    const char* distro_values[] = { os_data.distro };
    write_row("Distro", distro_values, ARRAY_SIZE(distro_values));

    const char* hostname_values[] = { os_data.hostname };
    write_row("Hostname", hostname_values, ARRAY_SIZE(hostname_values));

    const char* kernel_version_values[] = { os_data.kernel_version };
    write_row("Kernel Version", kernel_version_values, ARRAY_SIZE(kernel_version_values));

    const char* kernel_compilation_values[] = { os_data.kernel_compilation };
    write_row("Kernel Compilation", kernel_compilation_values, ARRAY_SIZE(kernel_compilation_values));

    const char* architecture_values[] = { os_data.architecture };
    write_row("Architecture", architecture_values, ARRAY_SIZE(architecture_values));

    char packages[32];
    snprintf(packages, sizeof(packages), "%lu", os_data.packages);
    const char* packages_values[] = { packages };
    write_row("Packages", packages_values, ARRAY_SIZE(packages_values));
}

/* static void make_net_table() { } */

static void make_ip_table(void)
{
    IpInfo ip_data = get_ip_info();

    const char* ip_values[] = { ip_data.ip };
    write_row("IP", ip_values, ARRAY_SIZE(ip_values));
}

static RowValues pass_data_to_units(unsigned long kb, unsigned long total_kb)
{
    RowValues values;

    snprintf(values.bytes, sizeof(values.bytes), "%lu", kb * 1024UL);
    snprintf(values.gb, sizeof(values.gb), "%.2f", kb_to_gb(kb));
    snprintf(values.tb, sizeof(values.tb), "%.4f", kb_to_tb(kb));
    snprintf(values.percent, sizeof(values.percent), "%.2f%%", bytes_to_percent(kb, total_kb));

    return values;
}

static RowValues pass_bytes_to_units(unsigned long long bytes, unsigned long long total_bytes)
{
    RowValues values;

    snprintf(values.bytes, sizeof(values.bytes), "%llu", bytes);
    snprintf(values.gb, sizeof(values.gb), "%.2f", bytes_to_gb(bytes));
    snprintf(values.tb, sizeof(values.tb), "%.4f", bytes_to_tb(bytes));
    snprintf(values.percent, sizeof(values.percent), "%.2f%%", bytes_to_percent(bytes, total_bytes));

    return values;
}
