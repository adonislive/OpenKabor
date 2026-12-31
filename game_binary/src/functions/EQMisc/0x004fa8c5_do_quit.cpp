#include "EQPlayer.h"
extern "C" unsigned char g_0x00799774[];   // container of the data around 0x00799774

// 0x004fa8c5 /quit_or_/exit
// __cdecl, 2 stack params (EQPlayer* unused_self, char* args)

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
// connection_close 0x0055eac0 (rdplib.h)


#include "StringTable.h"

#include "CEverQuest.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
#include "EQMisc.h"   // g_GameLoopExit
extern "C" char strings_DISCONNECTINGQuitCommandReceived[];   // 0x0060caec

extern "C" void __cdecl do_quit(EQPlayer* unused, char* args)   // 0x004fa8c5
{
    int zero = 0;
    if (args != 0 && *args != (char)zero) return;

    if (g_SafelockPassword[0] != (char)zero) {
        char* msg = g_pStringTable->getString(STR_INTERFACE_LOCKED_PLEASE_USE_SAFELOCK_TO, (bool*)(zero)); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
        return;
    }

    if ((char)g_pSelf->StandingState == 0x66) return;

    fdebug(strings_DISCONNECTINGQuitCommandReceived);   // 0x00564b10; 0x0060caec
    int one = 1;
    g_LeaveWorld = (char)one;   // 0x00799777
    g_pEverQuest->Unknown38E48 = one;
    g_pEverQuest->GameState = 0xff;
    g_GameLoopExit = 0xca;
    g_pEverQuest->AbortRequested = one;
    if (g_world != zero) {
        connection_close((connection_t*)g_world, 0x3e8, (unsigned int*)(zero), (uevent_t*)(zero));   // 0x0055eac0
        g_world = zero;
    }
    g_LeaveWorld = 2;   // 0x00799777
}
