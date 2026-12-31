
// 0x004fba78 /movelog
// cdecl, plain RET, 2 params: (EQPlayer* unused, char* user_input)
// MOV ECX,[0x007f9490] then CALL StringTable_getString - thiscall RET 8
// UTF8_stricmp - cdecl (plain RET)
// send_message 0x0054e51a - cdecl (ADD ESP,0x14 after 5 pushes)
// CEverQuest::dsp_chat 0x005380fd (the one-argument overload) - a member call on [0x00809478], RET 4

#include "StringTable.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)

#include "CEverQuest.h"

extern "C" char g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" int __cdecl UTF8_stricmp(char* a, char* b);   // 0x00555d15
extern "C" void __cdecl send_message(char* conn, int opCode, char* data, int size, int reliable);   // 0x0054e51a

class EQPlayer;   // Mac / PPC parameter type of do_movelog
// 0x004fba78
void do_movelog(EQPlayer* unused, char* user_input)
{
    char* confirmation = g_pStringTable->getString(STR_YES, 0); // 0x007f9490; 0x00550efe
    int result = UTF8_stricmp(user_input, confirmation);   // 0x00555d15
    if (result == 0) {
        send_message(&g_world, OP_MoveLog, 0, 0, 1);   // 0x0054e51a
        return;
    }
    char* helpMsg = g_pStringTable->getString(STR_IF_YOU_WISH_HAVE_ALL_OF, 0); // 0x007f9490; 0x00550efe
    g_pEverQuest->dsp_chat(helpMsg); // 0x005380fd
}
