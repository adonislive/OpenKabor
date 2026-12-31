// CIMECandidateList.h -- the IME candidate list: MMOBUGS's CIMECandidateList (EQClasses.h:2318-2325, its class list), the list
// window of the conversion candidates the IME offers. CIMEManager 0x005a8530 makes one (listCtx, +0x10); handleOpenCandidates
// 0x005a8980 shows it, handleChangeCandidates 0x005a89b0 updates it, handleCloseCandidates 0x005a89d0 hides it, the destructor
// 0x005a8630 frees it.
#ifndef CIMECANDIDATELIST_H
#define CIMECANDIDATELIST_H

class CIMEManager;
class CListWnd;
class CIMEComposition;
class CIMECandidateList {
public:
    CIMECandidateList(CIMEManager*);                                          // 0x005c3bc0 (MMOBUGS; keeps the manager and its window handle)
    ~CIMECandidateList();                                                     // 0x005c3be0 (MMOBUGS; deletes the list window)
    int show(const CIMEComposition*);                                         // 0x005c3bf0 (MMOBUGS)
    int UpdateListWindowSelection();                                          // 0x005c3d30
    int hideIMECompositionWindow();                                           // 0x005c3d80 (hides the list window)
    void* GetIMECandidateList();                                              // 0x005c3da0
    int PopulateListWindow(void*);                                            // 0x005c3df0
    int repositionImeCandidateList(int) const;                                // 0x005c4000 (MMOBUGS; one argument in our binary)

    CIMEManager* Manager;      // +0x00  the manager that made it (the constructor's argument)
    void*        hwnd;         // +0x04  the manager's window (CIMEManager::getWindowHandle 0x005a8d50); GetIMECandidateList 0x005c3da0 asks its IME
    CListWnd*    ListWnd;      // +0x08  the list window show 0x005c3bf0 makes; the destructor 0x005c3be0 deletes it
    const CIMEComposition* Composition;  // +0x0C  the composition show 0x005c3bf0 is given (CIMEManager's editCtx); repositionImeCandidateList 0x005c4000 places the list at its caret (CIMEComposition::getCursorPoint 0x005c4450)
};                                                                // 0x10 bytes

#endif // CIMECANDIDATELIST_H
