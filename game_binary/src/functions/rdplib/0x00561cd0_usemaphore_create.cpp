#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) void* __stdcall CreateSemaphoreA(void* sec, int initial, int max, const char* name);

#pragma optimize("t", on)
// 0x00561cd0
unsigned int __cdecl usemaphore_create(usemaphore_t* sem)
{
    int result = 0;
    void* handle = CreateSemaphoreA((void*)result, result, 0x7fffffff, (const char*)result);
    sem->semid = handle;
    if (!handle) {
        result = 3;
    }
    return result;
}
#pragma optimize("", on)
