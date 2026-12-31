#include "COptionsWnd.h"
// 0x0042b3e3 COptionsWnd_RedirectOnProcessFrameTo
// Our descriptive name: ProcessTabPageSelection. It calls the given page's per-frame function
// (GeneralPageOnProcessFrame 0x0042b52a, DisplayPageOnProcessFrame 0x0042babf, MousePageOnProcessFrame 0x0042c2ce,
// KeyboardPageOnProcessFrame 0x00413b14, ChatPageOnProcessFrame 0x0042c737 or ColorPageOnProcessFrame 0x0042c73f). RedirectOnProcessFrameTo(CPageWnd*) is the name in Mac, PPC and MMOBUGS's list
// (EQClasses.cpp).
int COptionsWnd::RedirectOnProcessFrameTo(CPageWnd* page)   // 0x0042b3e3
{
    if (page == OptionsGeneralPage) { GeneralPageOnProcessFrame(); return 0; }   // 0x0042b52a
    if (page == OptionsDisplayPage) { DisplayPageOnProcessFrame(); return 0; } // 0x0042babf
    if (page == OptionsMousePage) { MousePageOnProcessFrame(); return 0; }   // 0x0042c2ce
    if (page == OptionsKeyboardPage) { KeyboardPageOnProcessFrame(); return 0; }   // 0x00413b14 (MMOBUGS's name; no body: dedefine.txt's rename line points this reference at _ReturnZero, the binary's shared return-0 body)
    if (page == OptionsChatPage) { ChatPageOnProcessFrame(); return 0; }   // 0x0042c737
    if (page == OptionsColorPage) { ColorPageOnProcessFrame(); return 0; }   // 0x0042c73f
    return -1;
}
