#ifndef NET
#define NET value

struct NetInfo {
	unsigned int upload_data;
	unsigned int download_data;
};

struct NetInfo get_net_info();

#endif /* ifndef NET */
