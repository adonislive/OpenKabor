/* 0x10070f20 CMutexSyncCounted::CMutexSyncCounted: sets up a critical section and counts it in CMutexSync_isValid. The PPC client has the
   class and its destructor; this is the constructor that goes with it, initializeAndTrackCriticalSection here before. */
// COMPILE_FLAGS: /O2
#include <windows.h>
#include "CXStr.h"

CMutexSyncCounted::CMutexSyncCounted()
{
    int zero;

    InitializeCriticalSection((CRITICAL_SECTION*)criticalSection);
    INTERLOCKED_INCREMENT_DIRECT(CMutexSync_isValid, zero);   /* 0x10646834 */
    holdCount = 0;
    active = true;
}
