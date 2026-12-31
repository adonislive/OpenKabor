#include <string.h>
#include "HostList.h"

// 0x10030740 HostList::SetRegistrationHost (the Mac client's name) -- makes the next registration server the one to connect to (sisa_address,
// sisa_port) and returns 0. With restart 1 it begins again with the first; with restart 0 it returns 1 and changes nothing when all have had their
// turn. Mistakes of the DLL: without an address, as when eqhost.txt is missing, it copies from a null pointer; and an address of 0x50 characters or more
// in that file runs over sisa_address
int HostList::SetRegistrationHost(int restart)
{
    if (restart)
        registrationIndex = registrationStart;
    else if (registrationIndex == registrationStart)
        return 1;
    wcscpy(sisa_address, registrationAddresses[registrationIndex]);   // 0x1028ccc4
    sisa_port = registrationPorts[registrationIndex];   // 0x1028cd64
    registrationIndex++;
    if (registrationIndex >= registrationCount)
        registrationIndex = 0;
    return 0;
}
