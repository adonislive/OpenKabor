
// 0x00547286 CEverQuest::FreeSwitches (deletes every switch)

#include "CEverQuest.h"
#include "EQSwitch.h"
void CEverQuest::FreeSwitches()   // 0x00547286
{
    while (g_pSwitchList) {
        EQSwitch* node = g_pSwitchList;
        node->~EQSwitch();   // 0x00521434 (unlinks it)
        ::operator delete(node);  // 0x005c63b3
    }
}
