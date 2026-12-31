#include "CPetitionQWnd.h"

// 0x0042df16 CPetitionQWnd_SetPriorityDisplay
// Pattern: SEH __EH_prolog + local CXStr w/ destructor + StringTable->getString +
//          CXStr::operator=(const char*) + CXStr by-value to virtual method
#include "Interlocked.h"

#include "CXStr.h"

#include "StringTable.h"


void CPetitionQWnd::SetPriorityDisplay()   // 0x0042df16
{
    CXStr str;

    // the flag, then the button, then the store, on purpose (measured): a direct Button->IsEnabled = ... swaps eax / ecx
    {
        char enable = Petition.urgency < 2;
        CXWnd* button = IncreasePriorityButton;
        button->IsEnabled = enable;
    }
    {
        char enable = Petition.urgency > 0;
        CXWnd* button = DecreasePriorityButton;
        button->IsEnabled = enable;
    }

    str =  // 0x00576190
        g_pStringTable->getString(STR_NORMAL_PRIORITY, 0); // 0x007f9490; 0x00550efe
    int color = 0xff00ff00;

    if (Petition.urgency == 1) {
        color = 0xffffff00;
        str =  // 0x00576190
            g_pStringTable->getString(STR_URGENT, 0); // 0x007f9490; 0x00550efe
    }
    if (Petition.urgency >= 2) {
        color = 0xffff0000;
        str =  // 0x00576190
            g_pStringTable->getString(STR_EMERGENCY, 0); // 0x007f9490; 0x00550efe
    }

    Priority->TextColor = color;
    Priority->SetWindowTextA(str);
}
