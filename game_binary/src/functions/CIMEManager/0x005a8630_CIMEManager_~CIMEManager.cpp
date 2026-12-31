// COMPILE_FLAGS: /Og /Oy
// 0x005a8630 CIMEManager::~CIMEManager (MMOBUGS, Mac; our earlier form: the member CIMEManager_)
extern "C" int __stdcall ImmAssociateContext(int, int);

#include "CIMEManager.h"
#include "CIMEComposition.h"
#include "CIMECandidateList.h"
CIMEManager::~CIMEManager()   // 0x005a8630
{
    setInputEditWnd(0);   // 0x005a8b00 (the class's own member)
    turnImeOff(); // 0x005a8b40
    CIMEComposition* e = editCtx;
    if (e) {
        e->CIMEComposition::~CIMEComposition(); // 0x005c4170 (qualified: a plain e->~CIMEComposition() goes through a scalar deleting destructor, ??_GCIMEComposition, and so does delete e: measured)
        ::operator delete(e);  // 0x005c63b3
    }
    CIMECandidateList* l = listCtx;
    if (l) {
        l->CIMECandidateList::~CIMECandidateList(); // 0x005c3be0 (qualified: a plain l->~CIMECandidateList() or delete goes through a scalar deleting destructor)
        ::operator delete(l);  // 0x005c63b3
    }
    if (imeCtx) {
        ImmAssociateContext((int)hwnd, (int)imeCtx);   // 0x005c5f30
    }
}
