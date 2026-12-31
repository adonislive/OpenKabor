// 0x00588410 CStmlWnd::ActivateLink (Mac, MMOBUGS ActivateLink(SLinkInfo); was ours, HandleStmlAction): by the link's type, 0
// ActivateLinkFile 0x005885b0, 3 ActivateLinkMessageId 0x00588620, 5 ActivateLinkReport 0x00588640, 6 ActivateLinkWndNotify 0x005887f0
// Source shape: ActionArgs_588410's copy constructor is throw(), so its argument copies are not tracked for unwinding
// COMPILE_FLAGS: /O1 /Gy /GX

#include "Interlocked.h"

#pragma optimize("t", on)

#include "CXStr.h"

struct ActionArgs_588410 {
    int type;
    int param;
    CXStr str;
    int userData;
    ActionArgs_588410(int t, const ActionArgs_588410* src) throw()
        : type(t), param(src->param), str(src->str), userData(src->userData) {}
};

struct PageData_588410 {
    int f0; int f4; CXStr text; int fC;
    PageData_588410(const PageData_588410& src) throw();
};


#include "CStmlWnd.h"
void CStmlWnd::ActivateLink(ActionArgs_588410 args)   // 0x00588410
{
    switch (args.type) {   // left on purpose: each target is called with this file's ActionArgs_588410 / PageData_588410 (the targets' own 0x10 B types)
        case 0:
            (this->*(void (CStmlWnd::*)(ActionArgs_588410))&CStmlWnd::ActivateLinkFile)(ActionArgs_588410(0, &args));   // 0x005885b0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
            break;
        case 3:
            (this->*(void (CStmlWnd::*)(ActionArgs_588410))&CStmlWnd::ActivateLinkMessageId)(ActionArgs_588410(3, &args));   // 0x00588620; cast kept on purpose (measured): without it there are fewer arguments than the declaration takes (C2198)
            break;
        case 5:
            (this->*(void (CStmlWnd::*)(PageData_588410, int))&CStmlWnd::ActivateLinkReport)(*(PageData_588410*)&args, 0);   // 0x00588640; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
            break;
        case 6:
            (this->*(void (CStmlWnd::*)(ActionArgs_588410))&CStmlWnd::ActivateLinkWndNotify)(ActionArgs_588410(6, &args));   // 0x005887f0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
            break;
    }
}

#pragma optimize("", on)
