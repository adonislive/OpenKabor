#include "EQPlayer.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern int g_0x0063beb0; // best guess: oldScreenMode_ptr
// 0x00494e20 EQ_Main_ClearHouseBank
extern "C" int g_0x007f950c;

extern "C" void __cdecl send_message(int*, int, void*, int, int);  // 0x0054e51a; send_message

extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

#include "EQ_Main.h"

#include "CDisplay.h"
#include "EQMisc.h"   // g_ScreenMode
void EQ_Main::ClearHouseBank()   // 0x00494e20
{
    memset(HouseBankMoney, 0, 16);

    EQ_Item** slot = HouseBankItems;
    int n = 8;
    do {
        if (*slot) {
            ::operator delete(*slot);  // 0x005c63b3
            *slot = 0;
        }
        slot++;
    } while (--n);

    send_message((int*)&g_world, OP_ClearHouseBank, (void*)(g_0x007f950c + 0xc), 1, 1);   // 0x0054e51a
    g_pBanker = 0;
    g_0x007f950c = 0;
    Deactivate();

    CurrentScreen = PreviousScreen;
    BankOpen = 0;
    HouseBankOpen = 0;
    Activate();

    if (g_0x0063beb0 == 2) {
        g_ScreenMode = 2;
        EQ_Main* m = g_pEQMain;
        if (m) m->NeedsRedraw = 1;
        g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
    }
}
