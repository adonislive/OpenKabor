/* 0x1001fe30 s3dEnableActorDupRemoval: from now on an actor in a world file is left out when one read before stands in the same place,
   turned the same way. Gives 0, -1 without memory. When it is called twice without s3dDisableActorDupRemoval 0x1001ff10 in between, the
   places kept so far are forgotten and their memory is never freed: the DLL's own mistake. */
// COMPILE_FLAGS: /O2
#include "S3ddups.h"

static ActorDupSet* pDupSet;            /* 0x102089ac: the locations so far; 0: duplicates stay */

extern "C" int s3dEnableActorDupRemoval(void)   /* 0x1001fe30 */
{
    pDupSet = new ActorDupSet;   /* 0x102089ac */
    return pDupSet ? 0 : -1;   /* 0x102089ac */
}
