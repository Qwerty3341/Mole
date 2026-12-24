#ifndef IP
#define IP value

#include <netinet/in.h>

typedef struct {
    char ip[INET_ADDRSTRLEN];
} IpInfo;

IpInfo get_ip_info(void);

#endif /* ifndef IP */
