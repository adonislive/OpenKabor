// CIMEStatusBar.h -- the IME status bar: MMOBUGS's CIMEStatusBar (EQClasses.h:2386-2398, its class list), the small window beside
// the composition that shows the IME's conversion mode. CIMEManager 0x005a8530 makes one (compWnd, +0x14); enableIme 0x005a8b80
// shows and hides it, handleImeStatusChanged 0x005a89f0 updates it. Its hide is the same code as CIMECandidateList's 0x005c3d80
// and folds on it.
#ifndef CIMESTATUSBAR_H
#define CIMESTATUSBAR_H

class CIMEManager;
class CLabel;
class CIMEComposition;
class CIMEStatusBar {
public:
    CIMEStatusBar(CIMEManager*);                                              // 0x005c3bc0 (MMOBUGS; folds on the candidate list's)
    int hide();                                                               // 0x005c3d80 (MMOBUGS; folds on the candidate list's)
    int show(const CIMEComposition*);                                         // 0x005c3760 (MMOBUGS; makes the status label once, shows it)
    int update();                                                             // 0x005c3880 (MMOBUGS; reads the conversion status, sets the text, places the window)
    int repositionStatusWindow();                                             // 0x005c3ac0 (MMOBUGS)
    void handleChineseSimplifiedStatusChange(unsigned long);                  // 0x005c3960 (MMOBUGS; input language 5)
    void handleChineseTraditionalStatusChange(unsigned long);                 // 0x005c39c0 (MMOBUGS; input language 4)
    void handleJapaneseStatusChange(unsigned long);                           // 0x005c39d0 (MMOBUGS; input language 6)
    void handleKoreanStatusChange(unsigned long);                             // 0x005c3a60 (MMOBUGS; input language 3)

    CIMEManager* Manager;      // +0x00  the manager (the constructor's argument); update 0x005c3880 and repositionStatusWindow 0x005c3ac0 ask it the input language
    void*        hwnd;         // +0x04  the manager's window; update 0x005c3880 and handleJapaneseStatusChange 0x005c39d0 ask its IME
    CLabel*      StatusLabel;  // +0x08  the label show 0x005c3760 makes; the four handlers set its text
    const CIMEComposition* Composition;  // +0x0C  the composition show 0x005c3760 is given; repositionStatusWindow 0x005c3ac0 places the label beside its rect (CIMEComposition::getCompositionArea 0x005c4480)
};                                                                // 0x10 bytes

// CIMEStatusBar data (defined once in CIMEStatusBar_data.cpp; data_names.txt points at the line below so the name map knows its address):
extern unsigned short str_fmt_lc[4];   // 0x0062c38c  ?str_fmt_lc@@3PAGA  L"%lc", the wsprintfW format handleChineseSimplifiedStatusChange / handleJapaneseStatusChange / handleKoreanStatusChange (0x005c3960 / 0x005c39d0 / 0x005c3a60) use

#endif // CIMESTATUSBAR_H
