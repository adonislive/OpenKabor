// CIMEComposition.h -- shared class header: MMOBUGS's class CIMEComposition (EQClasses.h:2328-2353); Mac's CIMEOutput (IMEOutput.o).
// No base class (the constructor 0x005c4110 calls no class constructor). The members are MMOBUGS's (EQClasses.h:2331-2352; Mac has
// the constructor 0x005c4110, the destructor 0x005c4170, addInputChar 0x005c41a0, addStringFromIme 0x005c42a0 and directToEditWnd
// 0x005c4440); the nine key handlers are ours (no hint names
// them); MMOBUGS's repositionImeCompositionWindow(int, int) const has no function here. CIMEManager holds one (editCtx, +0x0C): its
// constructor 0x005a8530 makes it, its handlers call it, its destructor 0x005a8630 destroys it.
#ifndef CIMECOMPOSITION_H
#define CIMECOMPOSITION_H

#include "CXStr.h"
#include "CXRect.h"

class CIMEManager;
class CEditWnd;
struct CompAttr {   // allocateImeCompositionAttributes 0x005c4540's result (MMOBUGS's name; the fields are ours)
    void* text;   // the attribute bytes, a new buffer
    int   len;    // their count
    CompAttr() : text(0) {}
};
class CIMEComposition {
public:
    CIMEComposition(CIMEManager*);                        // 0x005c4110 (MMOBUGS, Mac)
    ~CIMEComposition();                                   // 0x005c4170 (MMOBUGS, Mac; our earlier name: IMECompositionCleanup)
    int addInputChar(unsigned short);                     // 0x005c41a0 (MMOBUGS, Mac; our earlier name: handleSingleCharacterInput)
    int addInputString(unsigned short*, int);             // 0x005c41e0 (MMOBUGS; our earlier name: ReplaceSelectionWithCharacter)
    int addInputString(const CXStr&, int);                // 0x005c4250 (MMOBUGS; our earlier stand-in: CEditWnd_rs::ReplaceSelection)
    int addStringFromIme(long);                           // 0x005c42a0 (MMOBUGS, Mac; our earlier name: handleIMEInput)
    int handleEnterKeyPress();                            // 0x005c4310 (ours: no hint names the key handlers)
    int handleBackspaceKeyPress();                        // 0x005c4340
    int handleDeleteKeyPress();                           // 0x005c4360
    int handleUpArrowKeyPress();                          // 0x005c4380
    int handleDownArrowKeyPress();                        // 0x005c43a0
    int handleLeftArrowKeyPress();                        // 0x005c43c0
    int handleRightArrowKeyPress();                       // 0x005c43e0
    int handleHomeKeyPress();                             // 0x005c4400
    int handleEndKeyPress();                              // 0x005c4420
    void directToEditWnd(CEditWnd*);                      // 0x005c4440 (MMOBUGS, Mac; our earlier stand-in: IMEContext_bns::setTargetWindow)
    CXPoint getCursorPoint() const;                       // 0x005c4450 (MMOBUGS; our earlier stand-in: IMEStub_gc::GetCaretCoordinates)
    CXRect getCompositionArea() const;                    // 0x005c4480 (MMOBUGS; our earlier stand-in: stub_gwsr::GetWindowScreenRect)
    unsigned short* allocateImeCompositionString(long) const;   // 0x005c44d0 (MMOBUGS; our earlier name: getIMECompositionString)
    CompAttr* allocateImeCompositionAttributes() const;   // 0x005c4540 (MMOBUGS; our earlier name: getImmCompositionString)
    int getCompositionInsertIndex() const;                // 0x005c45b0 (MMOBUGS; our earlier name: getImmCompositionStringLength)
    int handleImeComposing();                             // 0x005c45f0 (MMOBUGS; our earlier name: processIMEComposition)
    int applyJapaneseComposingRules(CXStr*);              // 0x005c4700 (MMOBUGS; our earlier name: processIMECompositionAttributes)
    int applyChineseComposingRules(CXStr*);               // 0x005c4830 (MMOBUGS; our earlier name: processIMECompositionSelection)
    int applyKoreanComposingRules(CXStr*);                // 0x005c4950 (MMOBUGS; our earlier stand-in: stub_0x005c4950::processIMECompositionEnd)
    int addCompositionHighlights();                       // 0x005c49a0 (MMOBUGS; our earlier name: updateSelectionFromIME)
    int handleImeResult();                                // 0x005c49d0 (MMOBUGS; our earlier name: commitIMEComposition)
    void backupCurrentText();                             // 0x005c4a60 (MMOBUGS; our earlier name: updateEditTextFromIME)
    void revertToBackupText();                            // 0x005c4ae0 (MMOBUGS; our earlier name: updateEditWindowSelection)

    // the layout its members use (0x20 bytes; CIMEManager's constructor 0x005a8530 news it)
    CIMEManager*  Owner;         // +0x00  the manager (the constructor 0x005c4110's argument); addStringFromIme 0x005c42a0, handleImeComposing 0x005c45f0 and applyKoreanComposingRules 0x005c4950 get and set its IME state
    void*         Hwnd;          // +0x04  the manager's window (the constructor 0x005c4110 stores CIMEManager::getWindowHandle 0x005a8d50's result); ImmGetContext 0x005c5f48 / ImmReleaseContext 0x005c5f36 take it
    CEditWnd*     EditWnd;       // +0x08  the window the IME text goes to (directToEditWnd 0x005c4440 sets it): the key handlers 0x005c4310-0x005c4420 forward their keys to it
    int           CursorPos;     // +0x0C  backupCurrentText 0x005c4a60 saves the window's Caret_Start; revertToBackupText 0x005c4ae0 passes it to CEditBaseWnd::SetSel 0x005a74f0; the composing rules (0x005c4700, 0x005c4830, 0x005c4950) start the composed range from it
    int           SelStart;      // +0x10  the composed range's start: the composing rules (0x005c4700, 0x005c4830, 0x005c4950) set it, handleImeComposing 0x005c45f0 clears it (-1); addCompositionHighlights 0x005c49a0 passes it to CEditBaseWnd::SetSel 0x005a74f0
    int           SelEnd;        // +0x14  as SelStart
    char          Composing;     // +0x18  addStringFromIme 0x005c42a0: 1 on a composition string (flag 8), 0 on the result string (0x800) and on reset; it saves the text first only while 0
    char          Unknown19[3];  // +0x19  no access found
    CXStr         Text;          // +0x1C  backupCurrentText 0x005c4a60 saves the window's text; revertToBackupText 0x005c4ae0 gives it back; the destructor 0x005c4170 frees it
};

#endif // CIMECOMPOSITION_H
