/* 0x10070f70 CMutexSyncCounted::~CMutexSyncCounted (named as in the PPC client, destroyCriticalSection here before): takes a critical
   section down and counts one less in CMutexSync_isValid. */
// COMPILE_FLAGS: /O2
#include <windows.h>
#include "CXStr.h"

CMutexSyncCounted::~CMutexSyncCounted()
{
    int zero;

    active = false;
    DeleteCriticalSection((CRITICAL_SECTION*)criticalSection);
    INTERLOCKED_DECREMENT_DIRECT(CMutexSync_isValid, zero);   /* 0x10646834 */
}
