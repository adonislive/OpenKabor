// 0x004ff181 /targetgroupbuff


#include "StringTable.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" char string_TargetGroupBuff[];   // 0x0060dab0
extern "C" char g_0x005fba28[];   // 0x005fba28
extern "C" char g_0x005fb6b4[];   // 0x005fb6b4


extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);  // 0x005e3224 WritePrivateProfileStringA
extern "C" int __cdecl UTF8_strnicmp(char* str, char* prefix, int n);  // 0x00555db4; UTF8_strnicmp
extern "C" void __cdecl send_message(int world, int opcode, int* data, int size, int flag);  // 0x0054e51a

#pragma optimize("y", off)
class EQPlayer;   // Mac / PPC parameter type of do_targetgroupbuff
// 0x004ff181
void do_targetgroupbuff(EQPlayer* buffEnabled, char* commandArgs)
{
    if (((int)buffEnabled) == 0)
        return;
    if (UTF8_strnicmp(commandArgs, g_pStringTable->getString(STR_OFF, 0), 3) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        WritePrivateProfileStringA(g_0x005fb6b4, string_TargetGroupBuff, g_0x005fba28, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6b4; 0x0060dab0; 0x005fba28; 0x005fb6d8
        *(int*)&buffEnabled = 0;
        send_message((int)&g_world, OP_TGB, (int*)&buffEnabled, 4, 1);   // 0x0054e51a
    }
    else if (UTF8_strnicmp(commandArgs, g_pStringTable->getString(STR_ON, 0), 2) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        WritePrivateProfileStringA(g_0x005fb6b4, string_TargetGroupBuff, "1", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6b4; 0x0060dab0; 0x005fd284; 0x005fb6d8
        *(int*)&buffEnabled = 1;
        send_message((int)&g_world, OP_TGB, (int*)&buffEnabled, 4, 1);   // 0x0054e51a
    }
    *(int*)&buffEnabled = 2;
    send_message((int)&g_world, OP_TGB, (int*)&buffEnabled, 4, 1);   // 0x0054e51a
}
