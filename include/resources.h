#ifndef RESOURCES
#define RESOURCES value

typedef struct {
    unsigned long long disk_total;
    unsigned long long disk_used;
    unsigned long long disk_free;
} Resources;

Resources get_resources_info();

#endif /* ifndef RESOURCES */
