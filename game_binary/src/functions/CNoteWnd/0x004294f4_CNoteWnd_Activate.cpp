#include "CNoteWnd.h"

// 0x004294f4 CNoteWnd_Activate
void __cdecl EmptyFunction(void);   // definer's C++ declaration; 0x0043777e

#include "CXStr.h"

#include "CXWnd.h"
#include "CStmlWnd.h"


void CNoteWnd::Activate()   // 0x004294f4
{
    EmptyFunction();   // 0x0043777e
    if ((CStmlWnd*)Note) {
        ((CStmlWnd*)Note)->SetSTMLText(*(CXStr*)&NoteStr, 1, 0); // 0x00588e50
    }
    Show(1, 1); // 0x00572310
    Activated = 1;
}
