#include "EQMisc.h"   // g_EverQuestinfo
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQ_PC.h"

// 0x0042ee3a CPlayerWnd_OnProcessFrame

#include "CXWnd.h"




#include "CPlayerWnd.h"
#include "EQPMInfo.h"

// 0x0042ee3a (was the stand-in CPlayerWnd_uws::g_0x0042ee3a -- the real virtual, so the vtable slot reaches it)
int CPlayerWnd::OnProcessFrame()
{
    int zero = 0;

    if (Activated != 0) {
        int curTime = g_pDisplay->GameTimeMs;
        if ((curTime - (int)LastUpdateTime) > 0x1f4) {
            char flag = 0;
            EQPlayer* item = g_pCharInfo->SpawnInfo;
            if (item != 0) {
                EQPMInfo* sub = item->ActorInfo;
                if (sub != 0) {
                    unsigned short id = sub->PetID;   // the pet's spawn id (-1 none)
                    if (id != 0xffff) {
                        EQPlayer* val;
                        if (id > 0 && id < 0x1388) {
                            val = g_EntityArray[id];
                        } else {
                            val = 0;
                        }
                        if (val != 0) {
                            flag = 1;
                        }
                    }
                }
            }

            CXWnd* child = PetHP;
            if (child != 0) {
                int showVal;
                if (flag != 0 && ShowPetHP != 0) {
                    showVal = 1;
                } else {
                    showVal = 0;
                }
                child->Show(showVal, 1); // 0x00572310
            }
            LastUpdateTime = curTime;
        }

        if (DrawLassoFlag != 0) {
            DrawLassoFlag = 0;
        } else if (g_EverQuestinfo.AutoAttack != 0) {   // 0x007f6ffe
            DrawLassoFlag = 1;
        }
    }

    return CXWnd::OnProcessFrame();   // 0x00573490
}
