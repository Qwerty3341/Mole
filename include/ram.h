#ifndef RAM
#define RAM value
typedef struct {
    unsigned long ram_total;
    unsigned long ram_free;
    unsigned long ram_available;
    unsigned long swap_total;
    unsigned long swap_free;
} RamInfo;

RamInfo get_ram_info();

#endif /* ifndef RAM */
