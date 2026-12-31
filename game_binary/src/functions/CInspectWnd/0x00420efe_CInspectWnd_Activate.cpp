#include "CEditWnd.h"
#include "StringTable.h"   // the constants this file now names
#include "Packets.h"   // inspect, message 0x40B6
#include "EQ_Item.h"
#include "EQ_Equipment.h"
#include "EQPlayer.h"
#include <string.h>  // strcpy (the real C runtime header)
#include "CInspectWnd.h"
// 0x00420efe CInspectWnd_Activate
// Mac (__ZN11CInspectWnd8ActivateEP8_inspect), PPC (Activate__11CInspectWndFP8_inspect) and MMOBUGS's list (EQClasses.h:2405);
// ours: msg_inspect. It fills the window from an inspect message (the target, its text, its 22 items) and shows it, or
// reports that the target is too far away. Caller: msg_inspect_answer 0x004e781c.
// thiscall ESI=this, arg msg=[EBP+8], SEH __EH_prolog, /O1 (=/Os -> this=ESI)
#include "Interlocked.h"

#include "CEverQuest.h"

extern "C" {
}

#include "CXStr.h"

#include "CDisplay.h"
#include "CXWnd.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8






void CInspectWnd::Activate(inspect* msg)   // 0x00420efe
{
    char buf[512];
    Init(); // 0x00420ee0
    if (msg != 0) {
        unsigned short id = msg->source;
        EQPlayer* target;
        if (id > 0 && id < 5000)
            target = g_EntityArray[id];
        else
            target = 0;
        TargetEntity = target;
        if (target == 0) return;

        if (g_pDisplay->PlayerDistance(target, g_pControlledPlayer, 1.0f) > 20.0f) { // 0x004b1f80; 0x005e3840
            build_token_string_PARAM((char*)(buf), (int)(STR_IS_TOO_FAR_AWAY_TO_INSPECT_INSPECTWND), TargetEntity->Name, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(buf, 0x111, 1); // 0x00537f99
            return;
        }
        build_token_string_PARAM((char*)(buf), (int)(STR_YOU_ARE_INSPECTING), TargetEntity->Name, 0, 0, 0, 0, 0, 0, 0, 0);
        SetWindowTextA(buf);
        if (Edit != 0) {
            if (TargetEntity != g_pSelf) {
                g_pEverQuest->dsp_chat(buf, 0xa, 1); // 0x00537f99
                Edit->IsEnabled = 0;
            } else
                Edit->IsEnabled = 1;
            Edit->SetWindowTextA(msg->text);
        }
        short* image = msg->image;   // label: image and name walk the record's image and name arrays, as the original steps them
        EQ_Item** slotp = Slots;   // left on purpose (measured): a walker beside the packet walkers image / name; written Slots[k] the code changes (469 -> 470 B)
        char* name = msg->name[0];
        int count = 0x16;
        do {
            if (*name != 0) {
                EQ_Equipment* p = new EQ_Equipment();
                *slotp = p;
                strcpy(p->Name, name);  // 0x005c63c0
                (*slotp)->IconID = *image;
            }
            image++;
            slotp++;
            name += 0x40;
            count--;
        } while (count != 0);
    }
    Show(1, 1); // 0x00572310
    Activated = 1;
}
