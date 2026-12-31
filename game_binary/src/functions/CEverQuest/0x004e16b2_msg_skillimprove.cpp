#include "EQ_PC.h"
#include "Packets.h"   // skillUpdate, message 0x4189
#include <stdlib.h>  // _itoa (the real C runtime header)
#include "CSkillsWnd.h"
extern "C" unsigned char g_0x008092d8;
#include "SkillManager.h"
extern "C" char g_0x00806154[];

#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

// 0x004e16b2 msg_skillimprove
extern "C" void __cdecl msg_skillimprove(skillUpdate* msg)   // 0x004e16b2; message 0x4189
{
    char buf[256];
    if (g_pCharInfo == 0)
        return;
    int skillIndex = msg->skill;
    if (skillIndex < 0 || skillIndex >= 100)
        return;
    g_pCharInfo->Skills[skillIndex] = (short)msg->value;
    build_token_string_PARAM((char*)(buf), (int)(STR_YOU_HAVE_BECOME_BETTER_AT), (char*)(g_pStringTable->getString(SkillDict[msg->skill]->nName, 0)), (char*)(_itoa((int)g_pCharInfo->Skills[msg->skill], g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0) /* 0x00550efe */ /* 0x005d65ab */;   // 0x007f9490
    g_pEverQuest->dsp_chat(buf, 0x10e, 1); // 0x00537f99
    if (g_bNewUI != 0) {
        if (g_pSkillsWnd != 0) {   // 0x0063d5f8
            g_pSkillsWnd->SkillImproveOccurred(msg->skill); // 0x00432909
        }
    }
}
