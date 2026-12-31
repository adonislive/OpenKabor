#include <string.h>
#include "HostList.h"

// 0x100305e0 -- the constructor: reads eqhost.txt
HostList::HostList()
{
    loginIndex = 0;
    registrationIndex = 0;
    loginStart = 0;
    registrationStart = 0;
    loginCount = 0;
    registrationCount = 0;
    memset(loginAddresses, 0, sizeof(loginAddresses));
    memset(registrationAddresses, 0, sizeof(registrationAddresses));
    memset(loginPorts, 0, sizeof(loginPorts));
    memset(registrationPorts, 0, sizeof(registrationPorts));
    ReadConfigFile();
}
