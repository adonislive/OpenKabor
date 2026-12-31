#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)

// 0x0056efb0 CSidlScreenWnd_GetSidlPiece
// SEH frame, CXStr by-value param, inlined ArrayClass2 GetValueByIndex search loop,
// sprintf+LogUIError error path.  The same shape as GetChildItem 0x00570320 and Init1 0x0056e510.
#include "Interlocked.h"

#pragma optimize("ty", on)

extern "C" int __cdecl sprintf(char*, const char*, ...);
extern "C" void __cdecl LogUIError(const char*);   // 0x00435eae; LogUIError


#include "CSidlScreenWnd.h"
#include "CScreenTemplate.h"   // the screen's (or page's) template: its pieces at +0x6C (were the views sidl_template / sidl_array)

CScreenPieceTemplate* CSidlScreenWnd::GetSidlPiece(CXStr name) const   // 0x0056efb0
{
    if (SidlPiece) {
        int count = ((CScreenTemplate*)SidlPiece)->Pieces.count;   // a CScreenTemplate or a CPageTemplate (Pieces at +0x6C in both)
        for (int i = 0; i < count; i++) {
            CScreenPieceTemplate** slot = &((CScreenTemplate*)SidlPiece)->Pieces[i];
            // The piece's ScreenID (+0x28), reached by adding 0x28 to the loaded pointer as an int (measured):
            // eqgame loads the pointer into ecx and adds 0x28 (mov ecx,[eax]; add ecx,28h); piece->ScreenID, or a piece
            // local, gives mov eax,[eax]; lea ecx,[eax+28h] instead (0 of 4).
            if (((CXStr*)((int)*slot + 0x28))->operator==(name)) {
                return ((CScreenTemplate*)SidlPiece)->Pieces[i];
            }
        }
    }
    char buffer[512];
    sprintf(buffer, "Error: Could not find child %s in window %s\n",name.operator char*(), ((CXStr*)&SidlScreen)->operator char*());   // 0x0062a7cc
    LogUIError(buffer);   // 0x00435eae
    return 0;
}
