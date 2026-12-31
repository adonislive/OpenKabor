#include "CComboWnd.h"
#include "CBugReportWnd.h"
#include "CEditWnd.h"
#include "CStmlWnd.h"
#include "CButtonWnd.h"
extern int g_0x005fc1a4; // bug type count (11)
extern "C" int g_0x00799770; // languageId; C, decided for this address
#include "CEditBaseWnd.h"
#include "StringTable.h"
// 0x004097ea CBugReportWnd_CBugReportWnd
// Twin: CFeedbackWnd_CFeedbackWnd (0x0041acaf) -- same SidlScreenWnd 4-arg ctor pattern

extern "C" void CSidlScreenWnd();  // 0x0056e1e0 CSidlScreenWnd::CSidlScreenWnd (4-arg)


struct BugTypeEntry { int sel; int comboStr; int promptStr; };
extern "C" BugTypeEntry g_0x005fc120[11];

#include "CXStr.h"



#include "CSidlScreenWnd.h"





#include "CControlTemplate.h"
#include "EQMisc.h"   // g_LocaleIndex
// 0x004097ea
CBugReportWnd::CBugReportWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("BugReportWindow"), 0xfffffeff, 0)   // 0x005fc238
{
    LocX = 0;
    LocY = 0;
    LocZ = 0;
    Edit = 0;
    Prompt = 0;
    DupButton = 0;
    CrashButton = 0;
    TargetButton = 0;
    FlagsButton = 0;
    CancelButton = 0;
    SendButton = 0;
    BugTypes = 0;
    TargetName = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        Edit = (CEditWnd*)GetChildItem(CXStr("Edit"));   // 0x005fc230
        Prompt = (CStmlWnd*)GetChildItem(CXStr((const char*)"Prompt"));   // 0x005fc228
        BugTypes = (CComboWnd*)GetChildItem(CXStr("BugTypes"));   // 0x005fc21c
        DupButton = (CButtonWnd*)GetChildItem(CXStr("DupButton"));   // 0x005fc210
        CrashButton = (CButtonWnd*)GetChildItem(CXStr("CrashButton"));   // 0x005fc204
        TargetButton = (CButtonWnd*)GetChildItem(CXStr("TargetButton"));   // 0x005fc1f4
        FlagsButton = (CButtonWnd*)GetChildItem(CXStr("FlagsButton"));   // 0x005fc1e8
        TargetName = (CXWnd*)GetChildItem(CXStr("TargetName"));   // 0x005fc1dc
        CancelButton = (CXWnd*)GetChildItem(CXStr("CancelButton"));   // 0x005fc1cc
        SendButton = (CXWnd*)GetChildItem(CXStr("SendButton"));   // 0x005fc1c0
        LocX = (CXWnd*)GetChildItem(CXStr("LocX"));   // 0x005fc1b8
        LocY = (CXWnd*)GetChildItem(CXStr("LocY"));   // 0x005fc1b0
        LocZ = (CXWnd*)GetChildItem(CXStr("LocZ"));   // 0x005fc1a8
        if (Edit) {
            Edit->WindowStyleFlags |= 0x40000;   // +0x5A
            if (g_LocaleIndex != 0)
                Edit->SetMaxChars(0x155); // 0x0040401c
            else
                Edit->SetMaxChars(0x3ff); // 0x0040401c
        }
        int choice = 0;
        if (BugTypes) {
            BugTypes->DeleteAll();
            for (int i = 0; i < g_0x005fc1a4; i++) {
                BugTypes->InsertChoice(CXStr(g_pStringTable->getString(g_0x005fc120[i].comboStr, 0))); // 0x007f9490; 0x00550efe
                if (g_0x005fc120[i].sel == 0)
                    choice = i;
            }
            BugTypes->SetChoice(choice);
        }
        if (Prompt) {
            Prompt->SetSTMLText(CXStr(g_pStringTable->getString(g_0x005fc120[choice].promptStr, 0)), 1, 0); // 0x007f9490; 0x00550efe
        }
    }
}
