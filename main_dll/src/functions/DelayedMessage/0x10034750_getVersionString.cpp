#include <stdio.h>
#include "DelayedMessage.h"

// 0x10034750 -- the DLL's version, "v1.8.8 Sep 19 2002"
char *__cdecl getVersionString()
{
    sprintf(versionText, "v%d.%d.%d %s", 1, 8, 8, "Sep 19 2002");   // 0x102a5bdc
    return versionText;   // 0x102a5bdc
}
