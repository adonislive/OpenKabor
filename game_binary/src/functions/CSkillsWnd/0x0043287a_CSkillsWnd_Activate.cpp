#include "EQ_PC.h"
#include "CSkillsWnd.h"

// 0x0043287a CSkillsWnd_Activate
extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

#include "EQ_Character.h"

#include "CXWnd.h"

#pragma optimize("y", off)
void CSkillsWnd::Activate()   // 0x0043287a
{
    memset(SkillIds, 0xFF, 0x84 * 4);
    int count = 0;
    for (int i = 0; i < 100; i++) {
        if (g_pCharInfo->HasSkill(i)) {
            SkillIds[count] = i;
            count++;
        }
    }
    for (int j = 0; j < 32; j++) {
        if (g_pCharInfo->Languages[j] > 0) {
            SkillIds[count] = j + 100;
            count++;
        }
    }
    SkillCount = count;
    UpdateAll(); // 0x0043297e
    Show(1, 1); // 0x00572310
    Activated = 1;
}
#pragma optimize("y", on)
