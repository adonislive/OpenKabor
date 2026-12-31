/* 0x1001ff10 s3dDisableActorDupRemoval: ends what s3dEnableActorDupRemoval 0x1001fe30 began, and tells the debugger how many actors were
   left out. Gives 0. The number of those left out is never set back to 0, so when it is all done a second time, those of the first time are counted
   again: the DLL's own mistake. */
// COMPILE_FLAGS: /O2
#include <stdio.h>
#include <windows.h>
#include "S3ddups.h"

static ActorDupSet* pDupSet;            /* 0x102089ac: the locations so far; 0: duplicates stay */
static int DupCount;                    /* 0x102089b0: how many were left out */

extern "C" int s3dDisableActorDupRemoval(void)   /* 0x1001ff10 */
{
    char text[80];

    if (pDupSet) {   /* 0x102089ac */
        sprintf(text, "%d Removed\n", DupCount);   /* 0x102089b0 */
        OutputDebugStringA(text);
        delete pDupSet;   /* 0x102089ac */
        pDupSet = 0;   /* 0x102089ac */
    }
    return 0;
}
