#include "EQPlayer.h"

// 0x0050b783 EQPlayer_HandoverControlToZoneserver
// Mac's (unsigned char, unsigned long) (__ZN8EQPlayer27HandoverControlToZoneserverEhm). MMOBUGS's (void) (EQClasses.h:5690)
// read 0 of 4: the caller HitBySpell 0x004c8492 pushes both arguments (26 bytes shorter without).

#include "StringTable.h"

#include "CEverQuest.h"
void EQPlayer::HandoverControlToZoneserver(unsigned char entity, unsigned long unk)   // 0x0050b783
{
    if ((int)this != (int)g_pSelf) return;
    int str = (int)g_pStringTable->getString(STR_PLAYER_CHARMED, 0); // 0x007f9490; 0x00550efe
    g_pEverQuest->dsp_chat((char*)(str)); // 0x005380fd
}
