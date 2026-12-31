#include "EQ_PC.h"
#include "EQPlayer.h"

// 0x0052d594 CEverQuest::Consider
class EQ_PC;
struct msgNpcReaction;   // message 0x4137 (Packets.h)
int PrintConsiderAssessment(EQ_PC* charInfo, EQPlayer* target, msgNpcReaction* considerData);   // 0x0052d0e6

#include "StringTable.h"

#include "CEverQuest.h"

// reactionMsg is message 0x4137 (Packets.h's msgNpcReaction; HandleWorldMessage passes it), handed on as that record. The
// parameter stays int: a typed one needs a forward declaration in CEverQuest.h, which renumbers MainThread's and EventThread's
// $T labels that link_facts/scope_tables.txt pins (a reviewed edit, as ReportDeath's was).
void CEverQuest::Consider(EQPlayer* target, void* reactionMsg)   // 0x0052d594
{
    if (!target) {
        dsp_chat((char*)((int)g_pStringTable->getString(STR_CONSIDER_WHO, (bool*)target)), 0x111, 1);   // 0x007f9490; 0x00550efe
    } else if (target->Type >= 2) {
        dsp_chat((char*)((int)g_pStringTable->getString(STR_IT_IS_FUTILE_TO_CONSIDER_THE, 0)), 0x111, 1);   // 0x007f9490; 0x00550efe
    } else {
        PrintConsiderAssessment(g_pCharInfo, target, (msgNpcReaction*)(reactionMsg));
    }
}
