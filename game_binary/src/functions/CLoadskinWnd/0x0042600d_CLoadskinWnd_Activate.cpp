#include "CLoadskinWnd.h"

// 0x0042600d CLoadskinWnd_Activate
#include "CXWnd.h"
void CLoadskinWnd::Activate()   // 0x0042600d
{
    if ((int)SidlPiece) {
        UpdateSkinList(); // 0x00425f6a
        Show(1, 1); // 0x00572310
        Activated = 1;
    }
}
