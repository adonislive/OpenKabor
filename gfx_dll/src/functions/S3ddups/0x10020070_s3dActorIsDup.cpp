/* 0x10020070 s3dActorIsDup (named as in the Mac and PPC clients, isActorDuplicate here before): 1 when an actor read before stands in
   the same place, turned the same way; else 0, and the place is kept. Always 0 while s3dEnableActorDupRemoval 0x1001fe30 has not been
   called. Place and angles are compared, the definition is not: another object in the same place, turned the same way, is left out too.
   Some duplicates are missed, because of the way two places are compared (S3ddups.h); and for an actor without a location the
   loader gives 0 as `from`, which crashes: both are the DLL's own mistakes. */
// COMPILE_FLAGS: /O2
#include "S3ddups.h"

static ActorDupSet* pDupSet;            /* 0x102089ac: the locations so far; 0: duplicates stay */
static int DupCount;                    /* 0x102089b0: how many were left out */

extern "C" int s3dActorIsDup(const S3D_ACTOR_DUP* from)   /* 0x10020070 */
{
    if (!pDupSet)   /* 0x102089ac */
        return 0;

    S3D_ACTOR_DUP location = *from;
    ActorDupSet::iterator found = pDupSet->find(location);   /* 0x102089ac */

    if (found == pDupSet->end()) {   /* 0x102089ac */
        pDupSet->insert(location);   /* 0x102089ac */
        return 0;
    }
    DupCount++;   /* 0x102089b0 */
    return 1;
}
