#include "EQ_Columns.h"
#include "CGemsGameWnd.h"
#include "EQMisc.h"   // g_bNewUI

// 0x004fa556 do_gems
// Our name, in this run's do_ form; ours was _gems (C name __gems), for the /gems command. Mac and
// PPC call it do_columns(EQPlayer*, char*) (PPC's beside do_toggletell 0x004fa597, as ours is); kept as a note, since it
// misleads here: our eqgame's only command for it is /gems, and it has no /columns.
// __cdecl, plain RET; both arguments unused

extern "C" unsigned char g_0x008092d8;     // isGemsAvailable flag



class EQPlayer;   // Mac / PPC parameter type of do_columns
extern "C" void __cdecl do_gems(EQPlayer* unused, char* unusedText)   // 0x004fa556
{
    if (g_bNewUI) {
        CGemsGameWnd* wnd = g_pGemsGameWnd;
        if (wnd) {
            if (wnd->GameActive)
                wnd->Deactivate();
            else
                wnd->Activate();   // 0x0041d272 (a member call on the window pointer already in ECX)
            return;
        }
    } else {
        EQ_Columns* columns = g_pColumns;
        if (columns) {
            if (columns->Active)
                columns->Deactivate();
            else
                columns->Activate();
            return;
        }
    }
}
