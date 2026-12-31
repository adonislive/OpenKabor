// CIMEManager.h -- shared class header.
// No base (the constructor 0x005a8530 calls no base constructor); `new 0x20`.
// Members: Mac's (IMEManager.o) and MMOBUGS's names and types (EQClasses.h:2355-2384); handleSpecialKeyInput 0x005a8a10 is
// ours (neither has it). The data members are the constructor 0x005a8530's own layout; the methods read them by name
// (their views went).
#ifndef CIMEMANAGER_H
#define CIMEMANAGER_H

#include "CXStr.h"
#include "CXRect.h"

struct HWND__;
class CEditWnd;
class CIMEComposition;
class CIMECandidateList;
class CIMEStatusBar;
class CIMEManager {
public:
    CIMEManager(HWND__*);                                                     // 0x005a8530 (MMOBUGS, Mac)
    ~CIMEManager();                                                           // 0x005a8630 (MMOBUGS, Mac)
    int handleWndProc(unsigned int, unsigned int, long);                      // 0x005a8690 (MMOBUGS; dispatches the window's IME messages)
    int handleAddChar(unsigned short);                                        // 0x005a88f0 (MMOBUGS, Mac)
    int handleInputComposition(long);                                         // 0x005a8920 (MMOBUGS, Mac)
    int handleStartComposition();                                             // 0x005a8950 (MMOBUGS)
    int handleEndComposition();                                               // 0x005a8950 (MMOBUGS; the same code as handleStartComposition, folded at one address)
    int handleOpenCandidates();                                               // 0x005a8980 (MMOBUGS)
    int handleChangeCandidates();                                             // 0x005a89b0 (MMOBUGS)
    int handleCloseCandidates();                                              // 0x005a89d0 (MMOBUGS)
    int handleImeStatusChanged();                                             // 0x005a89f0 (MMOBUGS)
    int handleSpecialKeyInput(int);                                           // 0x005a8a10
    int setInputEditWnd(CEditWnd*);                                           // 0x005a8b00 (MMOBUGS, Mac; CEditWnd::OnSetFocus 0x005a3830 passes the edit window, the destructor 0x005a8630 0)
    void turnImeOn();                                                         // 0x005a8b20 (MMOBUGS, Mac)
    void turnImeOff();                                                        // 0x005a8b40 (MMOBUGS, Mac)
    bool imeIsOn() const;                                                     // 0x005a8b60 (MMOBUGS)
    bool imeIsOff() const;                                                    // 0x005a8b70 (MMOBUGS, Mac)
    void enableIme(bool);                                                     // 0x005a8b80 (MMOBUGS)
    int queryImeLanguage() const;                                             // 0x005a8c30 (MMOBUGS)
    int queryImeProperties() const;                                           // 0x005a8cf0 (MMOBUGS)
    void setInputState(int);                                                  // 0x005a8d10 (MMOBUGS, Mac)
    int getInputState() const;                                                // 0x005a8d20 (MMOBUGS, Mac)
    int getInputLanguage() const;                                             // 0x005a8d30 (MMOBUGS, Mac)
    int getImeProperties() const;                                             // 0x005a8d40 (MMOBUGS)
    HWND__* getWindowHandle() const;                                          // 0x005a8d50 (MMOBUGS, Mac)

    void*         hwnd;        // +0x00  the constructor's window (getWindowHandle 0x005a8d50 returns it); enableIme 0x005a8b80 passes it to ImmGetContext 0x005c5f48 / ImmAssociateContext 0x005c5f30 / ImmReleaseContext 0x005c5f36
    int           convMode;    // +0x04  queryImeProperties 0x005a8cf0's result (ImmGetProperty 0x005c5f4e(keyboard layout, 4)); handleStartComposition 0x005a8950 tests its 0x10000 bit; getImeProperties 0x005a8d40 returns it
    void*         imeCtx;      // +0x08  enableIme 0x005a8b80 keeps ImmGetContext 0x005c5f48's result here while the window is detached and gives it back; so does the destructor 0x005a8630
    CIMEComposition*   editCtx;     // +0x0C  the constructor's new CIMEComposition (0x005c4110); the key and character handlers call it, the destructor 0x005a8630 cleans it up
    CIMECandidateList* listCtx; // +0x10  the candidate list (new, constructed by 0x005c3bc0): handleOpenCandidates 0x005a8980 shows it (show 0x005c3bf0), handleChangeCandidates 0x005a89b0 updates it (UpdateListWindowSelection 0x005c3d30), handleCloseCandidates 0x005a89d0 hides it (hideIMECompositionWindow 0x005c3d80); the destructor 0x005a8630 frees it
    CIMEStatusBar* compWnd;    // +0x14  the status bar (new, constructed by 0x005c3bc0): enableIme 0x005a8b80 shows it (show 0x005c3760) and hides it (hide 0x005c3d80), handleImeStatusChanged 0x005a89f0 updates it (update 0x005c3880)
    int           imeState;    // +0x18  setInputState 0x005a8d10 sets it (2 from the constructor 0x005a8530 and turnImeOff 0x005a8b40); getInputState 0x005a8d20 returns it
    int           languageID;  // +0x1C  the constructor 0x005a8530 stores queryImeLanguage 0x005a8c30's result; getInputLanguage 0x005a8d30 returns it
};                                                                // 0x20 bytes

extern "C" CIMEManager* g_pImeManager;   // 0x00809dc0 (Mac's name; was g_0x00809dc0 under the define g_pIMEManager): CDisplay::InitNewUI 0x004a5866 makes it (new, CIMEManager::CIMEManager 0x005a8530) and deletes it; the edit windows and the window procedure call it

#endif // CIMEMANAGER_H
