#include "EQ_Guide.h"
#include "EQPlayer.h"
#include "EQMisc.h"   // g_bNewUI

// 0x004fa6fc do_edit
// Mac __Z7do_editP8EQPlayerPc, PPC do_edit__FP8EQPlayerPc (in this function's slot, between do_warn 0x004fa6c1 and
// do_goto 0x004fa723; PPC's calls EQ_Guide::Edit, as ours does); ours was cmd_edit, for the /edit command.
extern "C" unsigned char g_0x008092d8;
// 0x004fa6fc
void __cdecl do_edit(EQPlayer* unused, char* data) {
    if ((char)g_pSelf->IsGameMaster && !g_bNewUI) {
        g_pGuide->Edit(data); // 0x0044fb96
    }
}
