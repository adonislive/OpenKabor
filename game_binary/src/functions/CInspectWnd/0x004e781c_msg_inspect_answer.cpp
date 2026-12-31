#include "EQ_Main.h"
#include "StringTable.h"   // the constants this file now names
#include "Packets.h"   // inspect, message 0x40B6
#include "EQ_Book.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "EQPlayer.h"
#include <string.h>  // memcpy (the real C runtime header)
extern int g_0x0063beb0; // best guess: oldScreenMode_ptr
#include "CInspectWnd.h"
// 0x004e781c msg_inspect_answer
// Mac and PPC call it msg_inspect; ours names its message (0x40B6, InspectAnswer) and stays. A test note here named CInspectWnd::Activate, the member 0x00420efe it calls (38).

extern "C" {
    // each "extern" line below is defined in the named data file
    extern unsigned char g_0x008092d8;   // CEverQuest_data.cpp
#pragma bss_seg(".datz$0063d680")
extern "C" { CInspectWnd* g_0x0063d680; }   // 0x0063d680 zero-fill: placed by its section name
#pragma bss_seg()
    extern int g_0x0079856c;   // CEverQuest_data.cpp

}

#include "CDisplay.h"
typedef void (__cdecl *MemcpyFn)(int, int, int);

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

extern "C" void __cdecl msg_inspect_answer(inspect* msg)   // 0x004e781c; message 0x40B6
{
    int zero = 0;
    char buf[0x200];
    int target;
    int one;

    if (g_bNewUI != zero) {
        g_pInspectWnd->Activate(msg); // 0x00420efe; g_pInspectWnd 0x0063d680
        goto _done;
    }

    if (g_pEQMain == (EQ_Main*)zero) goto _done;

    {
        EQ_HSlider2* hsl2 = g_pHSlider2;
        if (hsl2 != (EQ_HSlider2*)zero && hsl2->Active != zero) {
            hsl2->Deactivate();
        }
    }

    {
        EQ_HSlider* hsl = g_pHSlider;
        if (hsl != (EQ_HSlider*)zero && hsl->Active != zero) {
            one = 1;
            hsl->Cancelled = one;
            g_pHSlider->Deactivate();
        } else {
            one = 1;
        }
    }

    ((MemcpyFn)memcpy)((int)&g_pEQMain->Unknown0EB0, (int)msg, 0x6d0);   // the 0x6D0-byte inspect block from +0xEB0  // 0x005c6c50; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)

    {
        unsigned short sid = (unsigned short)g_pEQMain->InspectSpawnId;
        if (sid > 0 && sid < 0x1388) {
            target = (int)g_EntityArray[sid];
        } else {
            target = 0;
        }
    }

    if (target == zero) goto _done;

    {
        float dist = g_pDisplay->PlayerDistance((EQPlayer*)target, g_pControlledPlayer, 1.0f); // 0x004b1f80
        if (dist < 20.0f) {   // 0x005e3840
            // inRange
            if (g_ScreenMode == 2 && g_mouse_screen_res_x == 0x280) {
                g_0x0063beb0 = 2;
                g_ScreenMode = one;
                g_pEQMain->NeedsRedraw = one;
                g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
            }

            g_pEQMain->Deactivate();   // vtable slot 2

            g_pEQMain->PreviousScreen = g_pEQMain->CurrentScreen;
            g_pEQMain->CurrentScreen = 4;
            g_pEQMain->InspectActive = 1;
            g_pEQMain->InspectTarget = (EQPlayer*)target;
            if (g_pBook->Active == zero) {
                g_pEQMain->DetailedInventoryOpen = one;
            }

            g_pEQMain->Activate();   // vtable slot 1

            if (target != (int)g_pSelf) {
                build_token_string_PARAM((char*)(buf), (int)(STR_YOU_ARE_INSPECTING), ((EQPlayer*)target)->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
                g_pEverQuest->dsp_chat(buf, 0xa, one); // 0x00537f99
                goto _done;
            }

            // self target
            *(unsigned char*)&g_0x0079856c = 0;
            g_pEverQuest->UpdateChatIndex(0); // 0x00536bae
            g_pEverQuest->InputBuffer[0] = 0;
            goto _done;
        }
    }

    // tooFar (fall-through)
    build_token_string_PARAM((char*)(buf), (int)(STR_IS_TOO_FAR_AWAY_TO_INSPECT_INSPECTWND), ((EQPlayer*)target)->Name, (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    g_pEverQuest->dsp_chat(buf, 0x111, one); // 0x00537f99

_done:
    ;
}
