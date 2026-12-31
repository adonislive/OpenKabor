#include "CEditWnd.h"
#include "CAlarmWnd.h"
#include "CEditBaseWnd.h"
// 0x00403bc2 CAlarmWnd_CAlarmWnd
// __thiscall, RET 4 (1 stack param = parent), returns this in EAX



#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"



// 0x00403bc2 CAlarmWnd::CAlarmWnd
CAlarmWnd::CAlarmWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("AlarmWnd"))   // 0x005fb6a8
{
    FadedAlpha |= (char)0xff;
    Unknown148 = 0;
    OkButton = 0;
    CancelButton = 0;
    NeverShowAgainCheckbox = 0;
    HoursEditbox = 0;
    MinutesEditbox = 0;
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style;
        CreateChildren();
        OkButton = (CButtonWnd*)GetChildItem(CXStr("ALRW_OkButton"));   // 0x005fb698
        CancelButton = (CButtonWnd*)GetChildItem(CXStr("ALRW_CancelButton"));   // 0x005fb684
        NeverShowAgainCheckbox = (CButtonWnd*)GetChildItem(CXStr("ALRW_NeverShowAgainCheckbox"));   // 0x005fb668
        HoursEditbox = (CEditWnd*)(CEditBaseWnd*)(CEditBaseWnd*)GetChildItem(CXStr("ALRW_HoursEditbox"));   // 0x005fb654
        if ((CEditBaseWnd*)HoursEditbox) {
            HoursEditbox->FilterMode = 3;
            ((CEditBaseWnd*)HoursEditbox)->SetMaxChars(2); // 0x0040401c
        }
        MinutesEditbox = (CEditWnd*)GetChildItem(CXStr("ALRW_MinutesEditbox"));   // 0x005fb640
        if ((int)MinutesEditbox) {
            MinutesEditbox->FilterMode = 3;
            ((CEditBaseWnd*)HoursEditbox)->SetMaxChars(2);  // Original calls SetMaxChars on m_hoursEdit (likely a bug in source) ; 0x0040401c
        }
    }
}
