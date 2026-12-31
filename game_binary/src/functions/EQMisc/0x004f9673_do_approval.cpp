#include "EQ_PC.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <string.h>  // strcpy (the real C runtime header)
// 0x004f9673 /approval

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)


#include "StringTable.h"

#include "CEverQuest.h"
#include "Packets.h"   // nameInt
#include "EQMisc.h"   // g_Approval

extern "C" int __cdecl UTF8_stricmp(char*, char*);  // 0x00555d15; UTF8_stricmp
extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a

#pragma optimize("y", off)

extern "C" void __cdecl do_approval(EQPlayer* showOutput, char* commandArg)   // 0x004f9673
{
    int zero = 0;
    nameInt msg;   // the 0x41EF message

    if (UTF8_stricmp(commandArg, g_pStringTable->getString(STR_ON, (bool*)(zero))) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
        msg.value = 0;
        if (showOutput == 0) goto check_state;
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_APPROVAL_ON, (bool*)(zero))); // 0x007f9490; 0x00550efe ; 0x005380fd
    }
    else if (UTF8_stricmp(commandArg, g_pStringTable->getString(STR_OFF, (bool*)(zero))) == 0) { // 0x00555d15; 0x007f9490; 0x00550efe
        msg.value = 1;
        if (showOutput == 0) goto check_state;
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_APPROVAL_OFF, (bool*)(zero))); // 0x007f9490; 0x00550efe ; 0x005380fd
    }
    else {
        if (showOutput == 0) return;
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FORMAT_APPROVAL_ON_OFF, (bool*)(zero))); // 0x007f9490; 0x00550efe ; 0x005380fd
        return;
    }
check_state:
    if ((g_Approval != msg.value || showOutput == 0) && g_pCharInfo != 0) {
        strcpy(msg.name, g_pCharInfo->Name);  // 0x005c63c0
        send_message((int)&g_world, OP_ApprovalCommand, (char*)&msg, sizeof(msg), 1);   // 0x0054e51a
        g_Approval = msg.value;
    }
}
