#include "CPlayerNotesWnd.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include <stdio.h>  // fclose, fread, fopen (the real C runtime header)
#include "CEditBaseWnd.h"
// 0x0042e779 CPlayerNotesWnd::CPlayerNotesWnd

#include "Interlocked.h"


typedef unsigned int (__cdecl *FrFn)(void*, int, int, void*);
typedef int (__cdecl *FcFn)(void*);


#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"



// 0x0042e779
CPlayerNotesWnd::CPlayerNotesWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("PlayerNotesWindow"))   // 0x005fdedc
{
    Activated = 0;
    // (the compiler's vptr store, ??_7CPlayerNotesWnd 0x005e6418; was the raw number *(int*)this = 0x5e6418)

    if (!SidlPiece) return;

    WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
    CreateChildren();
    PlayerNotesInput = (CEditWnd*)(CEditBaseWnd*)(CEditBaseWnd*)GetChildItem(CXStr("PlayerNotesInput"));   // 0x005fdec8
    int max_chars = 10000;
    if ((CEditBaseWnd*)PlayerNotesInput) ((CEditBaseWnd*)PlayerNotesInput)->SetMaxChars(max_chars); // 0x0040401c

    CXStr text;
    int remaining = max_chars;
    void* fp = fopen("notes.txt", "r");  // 0x005c7486; 0x005fdeb8; 0x005fdec4
    char c;
    if (fp && (CEditBaseWnd*)PlayerNotesInput) {
        while (((FrFn)fread)(&c, 1, 1, fp) && remaining > 0) {  // 0x005c733e; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
            text += c;
            remaining--;
        }
        ((FcFn)fclose)(fp);  // 0x005c72c1; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        ((CEditBaseWnd*)PlayerNotesInput)->SetWindowTextA(text);
    }
    ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   /* 0x0043777e */
}
