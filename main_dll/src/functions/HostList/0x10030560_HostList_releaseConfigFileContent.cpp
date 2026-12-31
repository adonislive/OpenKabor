#include <stdlib.h>
#include "HostList.h"

// 0x10030560 -- frees the text of eqhost.txt
void HostList::releaseConfigFileContent()
{
    if (config_mem != 0) {   // 0x1028cdd0
        free(config_mem);   // 0x1028cdd0
        config_mem = 0;   // 0x1028cdd0
    }
}
