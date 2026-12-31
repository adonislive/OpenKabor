#include "rdplib.h"

// 0x1003c580 uthread_wait_exit_code (the Mac client's name) -- waits until the thread has ended; exitCode gets its exit code, or -1 without a thread.
// Returns 0, or -1 when GetExitCodeThread fails or says that the thread still runs
unsigned int __cdecl uthread_wait_exit_code(uthread_t* thread, unsigned int* exitCode)
{
    HANDLE handle = thread->handle;
    int result;
    DWORD localExitCode;
    if (handle == 0) {
        *exitCode = 0xFFFFFFFF;
        result = 0;
    } else {
        WaitForSingleObject(handle, (DWORD)-1);
        BOOL success = GetExitCodeThread(thread->handle, &localExitCode);
        result = success;
        *exitCode = localExitCode;
        --result;
        if (result == 0) {
        } else {
            GetLastError();
            return result;
        }
    }
    if (*exitCode == STILL_ACTIVE) {
        return -1;
    }
    return result;
}
