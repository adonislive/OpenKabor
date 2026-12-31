/* CXStrLock.h -- holds the string class's critical section while it lives. The class's name is from the PPC symbols; the
   file's name is the one our eqgame source uses for the same object (CXStrLock). */
#ifndef CXSTRLOCK_H
#define CXSTRLOCK_H
#include <windows.h>
#include "CXStr.h"

struct CMutexLockCounted {
    CMutexSyncCounted* section;

    CMutexLockCounted(CMutexSyncCounted* p) : section(p)
    {
        if (gCXStrAccess.active && CMutexSync_isValid) {   /* 0x10646560, 0x10646834 */
            EnterCriticalSection((CRITICAL_SECTION*)section);
            int* volatile vp = &section->holdCount;
            int zero;
            INTERLOCKED_INCREMENT(vp, zero);
        }
    }
    ~CMutexLockCounted()                /* the copy the compiler made of it: 0x10071080 */
    {
        if (gCXStrAccess.active) {   /* 0x10646560 */
            CMutexSyncCounted* held = section;
            if (CMutexSync_isValid) {   /* 0x10646834 */
                int* volatile vp = &held->holdCount;
                int zero;
                INTERLOCKED_DECREMENT(vp, zero);
                LeaveCriticalSection((CRITICAL_SECTION*)held);
            }
        }
    }
};
#endif
