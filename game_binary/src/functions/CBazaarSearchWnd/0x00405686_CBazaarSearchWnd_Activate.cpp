#include "CBazaarSearchWnd.h"
#include "EQMisc.h"   // StartWorldDisplayZoneIndex
extern int g_0x007b9648; // serverBuildVersion
#include "CSidlScreenWnd.h"

// 0x00405686 CBazaarSearchWnd_Activate
// Mac's, PPC's and MMOBUGS's list's name (no other function in the class's code is its Activate); ours: InitializeBazaarSearchWindow.
// In the bazaar zone (0x97) it runs Init 0x004054e9, shows the window (CXWnd::Show 0x00572310), sets Activated, resets the sort
// and loads the list's ini settings (CSidlScreenWnd::LoadIniListWnd 0x00570440); then UpdateComboButtons 0x00405e27.
// Called by the /bazaar command (do_bazaar 0x004ff4b0) and ExecuteCmd 0x0054050c.
// thiscall, no stack params, plain RET


#include "CXWnd.h"


void CBazaarSearchWnd::Activate()   // 0x00405686
{
    if (StartWorldDisplayZoneIndex == 0x97) {   // 0x007b9648
        Init(); // 0x004054e9
        Show(1, 1); // 0x00572310
        Activated = 1;
        SortAscending[2] = 0;
        SortAscending[0] = 0;
        SortAscending[1] = 0;
        SortAscending[3] = 0;
        SortColumn = 0;
        ((CSidlScreenWnd*)(this))->LoadIniListWnd((CListWnd*)((int)ItemList), "ItemList"); // 0x00570440; 0x005fba2c
    }
    UpdateComboButtons(); // 0x00405e27
}
