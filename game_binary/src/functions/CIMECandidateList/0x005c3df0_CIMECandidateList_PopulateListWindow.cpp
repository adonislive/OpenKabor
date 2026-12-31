#include "CIMECandidateList.h"
// 0x005c3df0 CIMECandidateList::PopulateListWindow (our name): empties the list window (CListWnd::DeleteAll 0x00579530) and fills it
// with the candidates from the start of the selection's page, each as "n) candidate" (n its place, 1 to 9 then 0; CXStr::PrintString
// 0x00578110, operator+ 0x004136f2, CListWnd::AddString 0x005797a0, CListWnd::SetItemText 0x00579dc0); returns 1 without a list or a
// window, else 0
#include "Interlocked.h"

extern "C" int g_0x0062ffe0;

#include "CXStr.h"
CXStr operator+(const CXStr& source, const CXStr& rhs);   // 0x004136f2 (PPC operator+(const CXStr &, const CXStr &); declared here, not in CXStr.h: one more line there changes ArrayClass<CListboxColumnTemplate>::Assure 0x00580c00)


#include "CListWnd.h"
#include <windows.h>
#include <imm.h>   // CANDIDATELIST, the list ImmGetCandidateListW fills


#pragma optimize("t", on)
int CIMECandidateList::PopulateListWindow(void* imeData)   // 0x005c3df0
{
    if (!((CANDIDATELIST*)imeData) || !ListWnd)
        return 1;

    int itemCount = ((CANDIDATELIST*)imeData)->dwCount;
    unsigned int pageSize = (unsigned int)((CANDIDATELIST*)imeData)->dwPageSize;
    unsigned int quo = (unsigned int)((CANDIDATELIST*)imeData)->dwSelection / pageSize;
    unsigned int startIndex = quo * pageSize;

    CXStr displayText;

    CXStr numberText;
    CXStr candidateText;

    ListWnd->DeleteAll();   // CListWnd::DeleteAll 0x00579530 (slot 69)

    int currentIndex = 0;
    if (0 < itemCount) {
        DWORD* offsetPtr = &((CANDIDATELIST*)imeData)->dwOffset[startIndex];
        while (currentIndex < itemCount) {
            unsigned int probe = startIndex + (currentIndex + 1) - 1;
            if (probe >= (unsigned int)((CANDIDATELIST*)imeData)->dwCount)
                break;

            {
                CXStr itemString((const unsigned short*)((char*)((CANDIDATELIST*)imeData) + *offsetPtr));   // 0x00576030
                candidateText = itemString;
            }

            numberText.PrintString("%d) ",(currentIndex + 1) % 10); // 0x00578110; 0x0062c394

            displayText = operator+(numberText, candidateText);   // 0x004136f2

            ListWnd->AddString(CXStr((const char*)&g_0x0062ffe0), -1, 0, 0); // 0x005797a0
            ListWnd->SetItemText(currentIndex, 0, displayText); // 0x00579dc0

            currentIndex++;
            offsetPtr++;
        }
    }
    return 0;
}
#pragma optimize("", on)
