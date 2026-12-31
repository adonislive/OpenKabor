#include <stdlib.h>
#include "HostList.h"

// 0x10030660 -- the destructor: frees the text and the addresses
// 0x10030640, the deleting destructor, is made by the compiler in this file
HostList::~HostList()
{
    releaseConfigFileContent();
    int i;
    for (i = 0; i < loginCount; i++) {
        if (loginAddresses[i] != 0)
            free(loginAddresses[i]);
    }
    for (i = 0; i < registrationCount; i++) {
        if (registrationAddresses[i] != 0)
            free(registrationAddresses[i]);
    }
}
