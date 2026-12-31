/* 0x10071470 CXStr::FreeRep: FreeRepNoLock 0x10071520, with the lock held meanwhile. */
// COMPILE_FLAGS: /O2
#include "CXStrLock.h"

void CXStr::FreeRep(CStrRep* old)
{
    CMutexLockCounted lock(&gCXStrAccess);   /* 0x10646560 */

    FreeRepNoLock(old);
}
