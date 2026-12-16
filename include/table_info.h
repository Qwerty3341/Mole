#ifndef TABLE_INFO_H
#define TABLE_INFO_H

#include <stddef.h>

#if defined(__GNUC__) || defined(__clang__)
#define TABLE_INFO_UNUSED __attribute__((unused))
#else
#define TABLE_INFO_UNUSED
#endif

/* Section titles */
static const char *const ram_header TABLE_INFO_UNUSED = "RAM INFO";
static const char *const resources_header TABLE_INFO_UNUSED = "RESOURCES";
static const char *const cpu_gpu_header TABLE_INFO_UNUSED = "CPU / GPU";
static const char *const os_header TABLE_INFO_UNUSED = "OS INFO";
static const char *const net_header TABLE_INFO_UNUSED = "NET INFO";

/* Columns */
static const char *const ram_columns[] TABLE_INFO_UNUSED = { "Bytes", "GigaBytes", "TeraBytes", "Percent" };
static const size_t ram_columns_count TABLE_INFO_UNUSED = sizeof(ram_columns) / sizeof(ram_columns[0]);

static const char *const resources_columns[] TABLE_INFO_UNUSED = { "Bytes", "GigaBytes", "TeraBytes", "Percent" };
static const size_t resources_columns_count TABLE_INFO_UNUSED = sizeof(resources_columns) / sizeof(resources_columns[0]);

static const char *const cpu_gpu_columns[] TABLE_INFO_UNUSED = { "Percent", "Frequency", "Cores" };
static const size_t cpu_gpu_columns_count TABLE_INFO_UNUSED = sizeof(cpu_gpu_columns) / sizeof(cpu_gpu_columns[0]);

static const char *const net_columns[] TABLE_INFO_UNUSED = { "B/s", "KB/s", "MB/s", "Total" };
static const size_t net_columns_count TABLE_INFO_UNUSED = sizeof(net_columns) / sizeof(net_columns[0]);

/* Rows */
static const char *const ram_info_rows[] TABLE_INFO_UNUSED = { "RAM Total", "RAM Free", "RAM Available", "Swap Total", "Swap Free" };
static const size_t ram_info_rows_count TABLE_INFO_UNUSED = sizeof(ram_info_rows) / sizeof(ram_info_rows[0]);

static const char *const resources_rows[] TABLE_INFO_UNUSED = { "Disk Usage", "Disk Free", "VRAM Total", "VRAM Used" };
static const size_t resources_rows_count TABLE_INFO_UNUSED = sizeof(resources_rows) / sizeof(resources_rows[0]);

static const char *const cpu_gpu_rows[] TABLE_INFO_UNUSED = { "CPU Usage", "CPU Free", "GPU Usage" };
static const size_t cpu_gpu_rows_count TABLE_INFO_UNUSED = sizeof(cpu_gpu_rows) / sizeof(cpu_gpu_rows[0]);

static const char *const os_info_rows[] TABLE_INFO_UNUSED = { "OS", "Distro", "Hostname", "Kernel", "Compilation", "Architecture", "Packages" };
static const size_t os_info_rows_count TABLE_INFO_UNUSED = sizeof(os_info_rows) / sizeof(os_info_rows[0]);

static const char *const net_rows[] TABLE_INFO_UNUSED = { "Upload", "Download" };
static const size_t net_rows_count TABLE_INFO_UNUSED = sizeof(net_rows) / sizeof(net_rows[0]);

static const char *const net_extra_rows[] TABLE_INFO_UNUSED = { "IP" };
static const size_t net_extra_rows_count TABLE_INFO_UNUSED = sizeof(net_extra_rows) / sizeof(net_extra_rows[0]);

#endif /* TABLE_INFO_H */
