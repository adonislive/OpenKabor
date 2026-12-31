#include "EQPlayer.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"
#include <string.h>  // strcpy (the real C runtime header)
// 0x004f9518 /lfg
// if/else for the second stricmp, so that LAB_004f964e is the else branch.

extern "C" char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h, char[64])
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)


#include "StringTable.h"
#include "CDisplay.h"


#include "CEverQuest.h"
#include "EQPMInfo.h"


#include "Packets.h"   // nameInt
#include "EQMisc.h"   // g_GroupLeader

extern "C" int UTF8_stricmp(char* a, char* b);   // 0x00555d15
extern "C" void send_message(void* world, int opcode, void* buf, int size, int flag);   // 0x0054e51a

#pragma optimize("y", off)
extern "C" void __cdecl do_lfg(EQPlayer* self, char* commandString)   // 0x004f9518
{
    int zero = 0;
    nameInt frame;
    char* msg;
    char* str;

    str = g_pStringTable->getString(STR_ON, (bool*)(zero)); // 0x007f9490; 0x00550efe
    if (UTF8_stricmp(commandString, str) == zero) {   // 0x00555d15
        if (g_GroupLeader[0] != (char)zero) {
            msg = g_pStringTable->getString(STR_YOU_ARE_ALREADY_IN_A_GROUP, (bool*)(zero)); // 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat(msg); // 0x005380fd
            return;
        }
        if (g_IsTrader != zero) {
            msg = g_pStringTable->getString(STR_YOU_CANT_GO_LFG_WHILE_A, (bool*)(zero)); // 0x007f9490; 0x00550efe
            g_pEverQuest->dsp_chat(msg); // 0x005380fd
            return;
        }
        frame.value = 1;
        if ((int)self == zero) goto LAB_004f95d5;
        if (g_LFG == 1) goto LAB_004f95e0;
        msg = g_pStringTable->getString(STR_YOU_ARE_NOW_LOOKING_FOR_A, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
        goto LAB_004f95d5;
    }

    str = g_pStringTable->getString(STR_OFF, (bool*)(zero)); // 0x007f9490; 0x00550efe
    if (UTF8_stricmp(commandString, str) == zero) {   // 0x00555d15
        frame.value = zero;
        if ((int)self == zero) goto LAB_004f95d5;
        if (g_LFG == zero) goto LAB_004f95e0;
        msg = g_pStringTable->getString(STR_YOU_ARE_NO_LONGER_LOOKING_FOR, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
        goto LAB_004f95d5;
    }
    // unknown command path
    if ((int)self == zero) return;
    msg = g_pStringTable->getString(STR_FORMAT_LFG_ON_OFF, (bool*)(zero)); // 0x007f9490; 0x00550efe
    g_pEverQuest->dsp_chat(msg); // 0x005380fd
    return;

LAB_004f95d5:
    if (g_LFG != frame.value) goto LAB_004f95e9;

LAB_004f95e0:
    if ((int)self != zero) return;

LAB_004f95e9:
    if (g_pCharInfo == (EQ_PC*)zero) return;
    strcpy(frame.name, g_pCharInfo->Name);  // 0x005c63c0
    send_message((void*)&g_world, OP_LFGCommand, frame.name, 0x44, 1);   // 0x0054e51a
    g_LFG = frame.value;
    if (g_pSelf == (EQPlayer*)zero) return;
    if ((int)g_pSelf->ActorInfo == zero) return;
    g_pSelf->ActorInfo->IsLookingForGroup = frame.value;
    g_pDisplay->UpdateNameSprite(g_pSelf); // 0x004b0b8c
}
#pragma optimize("", on)
