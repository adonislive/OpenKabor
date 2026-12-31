#include "CSkillsSelectWnd.h"   // the real class (includes CSidlScreenWnd.h)

// 0x00432444 CSkillsSelectWnd_WndNotification
int CSkillsSelectWnd::WndNotification(CXWnd* wndId, unsigned int notifType, void* notifData) {   // 0x00432444
    if (notifType == 1 && (int)wndId == (int)SkillSelectorList) {
        CXWnd* parent = OwnerWnd;
        if (parent) { return parent->WndNotification(wndId, 1, notifData); }
    }
    return CSidlScreenWnd::WndNotification(wndId, notifType, notifData); // 0x0056e920
}
