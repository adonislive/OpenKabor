#include "CBookWnd.h"

// 0x00408635 CBookWnd_SetBook
#include "CXStr.h"
#define VF virtual void
#undef VF
void CBookWnd::SetBook(const char* text)   // 0x00408635
{
    BookContent = text; // 0x00576190
    SetWindowTextA(BookTitle);
    ProcessText(); // 0x0040887f
    if (Activated)
        Activate(); // 0x0040860b
}
