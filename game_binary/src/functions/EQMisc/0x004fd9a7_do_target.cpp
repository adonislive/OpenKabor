// 0x004fd9a7 /target
// JBE via unsigned strlen, struct to force target_id to [EBP-2]

#include <string.h>  // strlen (the real C runtime header)
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" EQPlayer* GetPlayerFromPartialName(char*);     // 0x0050820e
extern "C" void send_message(int, int, void*, int, int);  // 0x0054e51a; send_message/OpCode
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)


#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // allowslashcommand 0x004f3cbb
#include "EQPlayer.h"

// Left on purpose (measured): the 0x41FE message (2 bytes: the target's spawn id) kept at +2 of a 4-byte local, as the
// binary's frame has it; as a plain short local the object's first code section is 121 bytes, not 123. The message is Packets.h's ClientTarget_Struct, held after the pad.
struct TargetMsg_t {
    short pad;
    ClientTarget_Struct target;   // message 0x41FE; pad is a short the frame has before it
};

void __cdecl do_target(EQPlayer* unused_param, char* target_name)   // 0x004fd9a7
{
    TargetMsg_t msg;
    if (allowslashcommand()) {
        if (strlen(target_name) > 0) {  // 0x005c69d0
            EQPlayer* player = GetPlayerFromPartialName(target_name);   // 0x0050820e
            if (player == 0) {
                msg.target.new_target = 0;
            } else {
                msg.target.new_target = (short)(player)->SpawnId;
            }
            send_message((int)&g_world, OP_TargetCommand, &msg.target, sizeof(msg.target), 1);   // 0x0054e51a
        } else {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FORMAT_TARGET_NAME, 0), 0x111, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        }
    }
}
