#include "CSkillsSelectWnd.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void*, int, int); // 0x005e31e4 ReleaseSemaphore

// 0x00561d30 usemaphore_increment
#pragma optimize("t", on)
// 0x00561d30
void __cdecl usemaphore_increment(usemaphore_t* sem) {
    ReleaseSemaphore(sem->semid, 1, 0); // 0x005e31e4
}
#pragma optimize("", on)
