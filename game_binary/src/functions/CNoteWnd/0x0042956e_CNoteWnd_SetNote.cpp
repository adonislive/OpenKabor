#include "CNoteWnd.h"

// 0x0042956e CNoteWnd_SetNote
#include "Interlocked.h"

#include "CXStr.h"

CXStr operator+(const char* lhs, const CXStr& rhs);
CXStr operator+(const CXStr& lhs, const char* rhs);
#include "CStmlWnd.h"   // CStmlWnd::MakeStmlColorTag 0x00581440

#define VF virtual void
#undef VF


void CNoteWnd::SetNote(const char* text)   // 0x0042956e
{
    *(CXStr*)&NoteStr = ("<c " + CStmlWnd::MakeStmlColorTag(0xff000000)) + ">";  // 0x00581440; P2.4c-2: original strings (were X1/X2/X3)
    *(CXStr*)&NoteStr += text;
    *(CXStr*)&NoteStr += "</c>";
    SetWindowTextA(NoteBuffer);
    if (Activated) Activate(); // 0x004294f4
}
