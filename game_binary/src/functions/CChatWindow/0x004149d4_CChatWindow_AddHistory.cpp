#include "CChatWindow.h"

// Test 0x004149d4 CChatWindow_AddHistory (213 bytes)
// SEH __EH_prolog frame, CXStr passed by value, CompareN check, circular history buffer

#include "Interlocked.h"

struct CXStrData_t {
    int field_0;
    int field_4;
    int length;
};

#include "CXStr.h"


#include "StringTable.h"



void CChatWindow::AddHistory(CXStr p1)   // 0x004149d4
{
    int len = p1.rep ? ((CXStrData_t*)p1.rep)->length : 0;
    if (len > 0) {
        bool isDifferent;
        {
            CXStr scratch(g_pStringTable->getString(STR_SAFELOCK, 0)); // 0x007f9490; 0x00550efe
            isDifferent = (p1.CompareN(scratch, 4, 0) != 0);
        }
        if (isDifferent) {
            History[CurrentIdx++] = p1;
            if (CurrentIdx >= 40) CurrentIdx = 0;
            ScrollIdx = CurrentIdx;
        }
    }
}
