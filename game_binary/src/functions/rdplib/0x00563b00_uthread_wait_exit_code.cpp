// 0x00563b00 uthread_wait_exit_code

#include "rdplib.h"   // rdplib declarations (real names, one header)
typedef void* HANDLE;
typedef unsigned long DWORD;
typedef int BOOL;

extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE hHandle, DWORD dwMilliseconds);
extern "C" __declspec(dllimport) BOOL __stdcall GetExitCodeThread(HANDLE hThread, DWORD* lpExitCode);
extern "C" __declspec(dllimport) DWORD __stdcall GetLastError();

#pragma optimize("t", on)
// 0x00563b00
unsigned int __cdecl uthread_wait_exit_code(uthread_t* threadHandle, unsigned int* exitCodePtr)
{
    uthread_t* t = threadHandle;
    HANDLE h = t->handle;
    int ret;
    DWORD localExitCode;

    if (h == 0) {
        *exitCodePtr = 0xFFFFFFFF;
        ret = 0;
    } else {
        WaitForSingleObject(h, (DWORD)-1);
        BOOL success = GetExitCodeThread(t->handle, &localExitCode);
        ret = success;
        *exitCodePtr = localExitCode;
        --ret;
        if (ret == 0) {
        } else {
            GetLastError();
            return ret;
        }
    }

    if (*exitCodePtr == 0x103) {
        return -1;
    }
    return ret;
}
#pragma optimize("", on)
