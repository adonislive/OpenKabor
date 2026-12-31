#include "CPetitionQWnd.h"
#include "CListWnd.h"
// 0x0042d1ca CPetitionQWnd::CPetitionQWnd
// Twin: CSoulmarkWnd (0x00433258) 0x0056e1e0 CSidlScreenWnd::CSidlScreenWnd (4-arg) ctor pattern



#include "CXStr.h"

#include "CSidlScreenWnd.h"



// 0x0042d1ca CPetitionQWnd::CPetitionQWnd
CPetitionQWnd::CPetitionQWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("PetitionQWindow"), -1, 0)   // 0x005fdea4
{
    if (SidlPiece) {
        CreateChildren();
        Activated = 0;
        PetitionTotal = (CXWnd*)GetChildItem(CXStr("PetitionTotal"));   // 0x005fde94
        CheckOutButton = (CXWnd*)GetChildItem(CXStr("CheckOutButton"));   // 0x005fde84
        UserText = (CStmlWnd*)GetChildItem(CXStr("UserText"));   // 0x005fde78
        GMText = (CStmlWnd*)GetChildItem(CXStr("GMText"));   // 0x005fde70
        GMInput = (CEditWnd*)GetChildItem(CXStr("GMInput"));   // 0x005fde68
        AddGMTextButton = (CXWnd*)GetChildItem(CXStr("AddGMTextButton"));   // 0x005fde58
        InquireButton = (CXWnd*)GetChildItem(CXStr("InquireButton"));   // 0x005fde48
        LogBugButton = (CButtonWnd*)GetChildItem(CXStr("LogBugButton"));   // 0x005fde38
        LogFeedbackButton = (CButtonWnd*)GetChildItem(CXStr("LogFeedbackButton"));   // 0x005fde24
        LogGuideButton = (CButtonWnd*)GetChildItem(CXStr("LogGuideButton"));   // 0x005fde14
        DecreasePriorityButton = (CXWnd*)GetChildItem(CXStr("DecreasePriorityButton"));   // 0x005fddfc
        IncreasePriorityButton = (CXWnd*)GetChildItem(CXStr("IncreasePriorityButton"));   // 0x005fdde4
        Priority = (CXWnd*)GetChildItem(CXStr("Priority"));   // 0x005fddd8
        UserHandle = (CXWnd*)GetChildItem(CXStr("UserHandle"));   // 0x005fddcc
        LastGuide = (CXWnd*)GetChildItem(CXStr("LastGuide"));   // 0x005fddc0
        CheckOuts = (CXWnd*)GetChildItem(CXStr("CheckOuts"));   // 0x005fddb4
        Zone = (CXWnd*)GetChildItem(CXStr("Zone"));   // 0x005fddac
        Character = (CXWnd*)GetChildItem(CXStr("Character"));   // 0x005fdda0
        Level = (CXWnd*)GetChildItem(CXStr("Level"));   // 0x005fdd98
        Class = (CXWnd*)GetChildItem(CXStr((const char*)"Class"));  // 0x005fdd90
        Race = (CXWnd*)GetChildItem(CXStr("Race"));   // 0x005fdd88
        CheckInButton = (CXWnd*)GetChildItem(CXStr("CheckInButton"));   // 0x005fdd78
        UndoCheckButton = (CXWnd*)GetChildItem(CXStr("UndoCheckButton"));   // 0x005fdd68
        DeleteButton = (CXWnd*)GetChildItem(CXStr("DeleteButton"));   // 0x005fcfa8
        UnavailableButton = (CXWnd*)GetChildItem(CXStr("UnavailableButton"));   // 0x005fdd54
        AvailableButton = (CXWnd*)GetChildItem(CXStr("AvailableButton"));   // 0x005fdd44
        Time = (CXWnd*)GetChildItem(CXStr("Time"));   // 0x005fdd3c
        UnavailableCount = (CXWnd*)GetChildItem(CXStr("UnavailableCount"));   // 0x005fdd28
        PetitionList = (CListWnd*)GetChildItem(CXStr("PetitionList"));   // 0x005fdd18
        if (PetitionList) {
            PetitionList->SetColors(-1, 0xffffff00, 0xff808080); // 0x0057c7b0
            PetitionList->SetColumnJustification(0, 0); // 0x005792d0
            PetitionList->WindowStyleFlags &= ~0x200000;
        }
        Petition.id_num = -1;
    }
}
