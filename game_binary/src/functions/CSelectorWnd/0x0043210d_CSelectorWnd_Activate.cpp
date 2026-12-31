#include "CSelectorWnd.h"

// 0x0043210d CSelectorWnd_Activate

#include "CXWnd.h"

void CSelectorWnd::Activate()   // 0x0043210d
{
    Activated = 1;
    KeyMapUpdated(); // 0x004322a2
    Show(1, 1); // 0x00572310
}
