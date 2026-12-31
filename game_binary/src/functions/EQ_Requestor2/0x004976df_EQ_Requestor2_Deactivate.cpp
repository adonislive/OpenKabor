
// 0x004976df EQ_Requestor2::Deactivate
// thiscall, RET 0
// Zeros 5 fields, empties Text
// ============================================================
extern "C" char* __cdecl strcpy(char*, const char*);
extern "C" char g_0x0062ffe0;


#include "EQ_Requestor2.h"
void EQ_Requestor2::Deactivate()   // 0x004976df
{
    Active = 0;
    Unknown0A6 = 0;
    Unknown0A8 = 0;
    Unknown0B0 = 0;
    ExpireTime = 0;
    strcpy(Text, &g_0x0062ffe0);
}
