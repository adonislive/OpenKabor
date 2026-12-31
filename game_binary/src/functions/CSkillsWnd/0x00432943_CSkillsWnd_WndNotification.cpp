#include "CSkillsWnd.h"

// 0x00432943 CSkillsWnd::WndNotification
// thiscall, ECX=this, 3 stack args, RET 0xC
// After Deactivate: tail-merges into return 1 path



int CSkillsWnd::WndNotification(CXWnd* source, unsigned int notif, void* data)   // 0x00432943
{
    if (notif == 1) {
        if (((void*)source) == (void*)DoneButton) {
            Deactivate();   // vtable slot 34 (+0x88)
            return 1;
        }
        if (((void*)source) == (void*)SkillList) {
            return 1;
        }
    }
    return CSidlScreenWnd::WndNotification(source, notif, data);   // 0x0056e920 (the base-class member, called directly)
}
