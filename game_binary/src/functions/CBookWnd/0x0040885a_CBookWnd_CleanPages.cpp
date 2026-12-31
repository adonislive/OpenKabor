#include "CBookWnd.h"

// 0x0040885a CBookWnd_CleanPages
// MMOBUGS's list's name (EQClasses.h:884, void CleanPages(void)); ours: ClearBookStrings. It frees the 100 PageStrings.
// Callers: the destructor 0x00408596 and ProcessText 0x0040887f.
#include "CXStr.h"
void CBookWnd::CleanPages()   // 0x0040885a
{
    for (int i = 100; i > 0; i--)
    {
        CXStr* p = &PageStrings[100 - i];
        if (p->rep)
            (p)->FreeRep(p->rep); // 0x00575dc0
        p->rep = 0;
    }
}
