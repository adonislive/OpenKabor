#include "EQPlayer.h"
#include "EQMisc.h"   // g_SkillInUse
#include "EQ_PC.h"
extern "C" unsigned char g_0x007989e0[];   // container of the data around 0x007989e0
// 0x00537dc9 CEverQuest::CancelSneakHide
extern "C" char g_0x00798780;


#include "StringTable.h"

#include "CEverQuest.h"

#include "EQ_Character.h"
void CEverQuest::CancelSneakHide()   // 0x00537dc9
{
    short trackVal = g_SkillInUse;   // 0x007989e2
    if (*(char*)&g_0x00798780 != 0 || trackVal == 0x1d) {
        if (trackVal == 0x1d) {
            g_SkillInUse = -1;   // 0x007989e2
        }
        *(char*)&g_0x00798780 = 0;
        g_pCharInfo->UpdateMyVisibleStatus(); // 0x004c0b2b
        int msg = (int)g_pStringTable->getString(STR_YOU_ARE_NO_LONGER_HIDDEN, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat((char*)(msg)); // 0x005380fd
    }
    EQPlayer* self = g_pSelf;
    unsigned char* sneak = &self->IsSneaking;
    if (*sneak != 0) {
        *sneak = 0;
        int msg2 = (int)g_pStringTable->getString(STR_YOU_STOP_SNEAKING, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat((char*)(msg2)); // 0x005380fd
    }
}
