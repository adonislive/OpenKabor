extern "C" int g_0x007d0254; // best guess: g_actionInProgress; C, decided for this address

// 0x004e1778 msg_apply_poison
// PPC (msg_apply_poison__FP11applyPoison) names it as our code does: the handler of message 0x41BA (ApplyPoison). The file name
// and the label were CEverQuest packed_handler_4e1778, an address name.
// ============================================================================
#include "EQ_Main.h"
#include "Packets.h"   // ApplyPoison_Struct, message 0x41BA
extern "C" int g_0x007d0258;

#include "StringTable.h"
#include "CEverQuest.h"
#include "EQMisc.h"   // g_WaitingForServerAck

extern "C" void __cdecl msg_apply_poison(ApplyPoison_Struct* msg) {   // 0x004e1778; message 0x41BA
    if (g_pEQMain) {
        g_pEQMain->NeedsRedraw = 1;
    }
    g_WaitingForNPC = 0;
    g_WaitingForServerAck = 0;
    if (msg->success != 0) {
        g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
            (int)g_pStringTable->getString((unsigned long)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)((char*)(STR_YOU_SUCCESSFULLY_APPLIED_THE_POISON)))))))))))), 0)), 0x10e, 1);   // 0x007f9490; 0x00550efe
    } else {
        g_pEverQuest->dsp_chat( (char*)(// 0x00537f99
            (int)g_pStringTable->getString(STR_YOU_FAILED_TO_APPLY_THE_POISON, 0)), 0x10e, 1);   // 0x007f9490; 0x00550efe
    }
}
