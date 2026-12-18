#include "table.h"
#include <os_info.h>
#include <ram.h>
#include <stdio.h>

static void make_ram_table();
static void make_mole_fetch();
/* static void make_os_info_table(); */
/* static void make_cpu_gpu_table(); */
/* static void make_resources_table(); */
/* static void make_net_table(); */
/* static void make_ip_table(); */

void mole()
{
    make_mole_fetch();
}

static void make_mole_fetch()
{
    printf("%s \n", make_mole_header());
    make_ram_table();
}

static void make_ram_table()
{
    /* struct RamInfo ram_data = get_ram_info(); */
}

/* static void make_os_info_table() { } */
/* static void make_cpu_gpu_table() { } */
/* static void make_resources_table() { } */
/* static void make_net_table() { } */
/* static void make_ip_table() { } */
