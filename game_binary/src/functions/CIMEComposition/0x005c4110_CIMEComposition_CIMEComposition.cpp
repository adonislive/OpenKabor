#include "CXStr.h"   // first, before any optimize pragma (CXStr checklist item 15)
#include "CIMEManager.h"
#include "CIMEComposition.h"
// 0x005c4110 CIMEComposition::CIMEComposition(CIMEManager*) (MMOBUGS EQClasses.h:2332, Mac; our earlier stand-in:
// IMEComponent::IMEComponent(Owner_ime*)): keeps its manager (Owner) and the manager's window (Hwnd, CIMEManager::getWindowHandle
// 0x005a8d50); no edit window, caret 0, not composing, an empty Text

#pragma optimize("t", on)




// 0x005c4110
CIMEComposition::CIMEComposition(CIMEManager* owner)
    : Owner(owner), EditWnd(0), CursorPos(0), Composing(0), Text()
{
    Hwnd = Owner->getWindowHandle();   // 0x005a8d50
}

#pragma optimize("", on)
