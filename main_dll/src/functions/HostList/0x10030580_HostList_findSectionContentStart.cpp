#include <string.h>
#include "HostList.h"

// 0x10030580 -- the place after the "{" of a section such as "[Login Servers]", 0 when there is none
const char *HostList::findSectionContentStart(const char *section)
{
    if (config_fp == 0)   // 0x1028cdcc
        return 0;
    const char *at = strstr(config_mem, section);   // 0x1028cdd0
    if (at == 0)
        return 0;
    at = strchr(at, '{');
    if (at == 0)
        return 0;
    do {
        at++;
    } while (*at == '\n' || *at == '\r' || *at == ' ');
    return at;
}
