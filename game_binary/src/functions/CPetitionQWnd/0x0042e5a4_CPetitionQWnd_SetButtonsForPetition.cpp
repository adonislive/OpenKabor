
// 0x0042e5a4 CPetitionQWnd_SetButtonsForPetition

#include "CXWnd.h"


#include "CPetitionQWnd.h"
#include "CButtonWnd.h"
void CPetitionQWnd::SetButtonsForPetition(bool enableCheckOut, bool enableEdit)   // 0x0042e5a4
{
    CheckOutButton->IsEnabled = enableCheckOut;
    UndoCheckButton->IsEnabled = enableEdit;
    DeleteButton->IsEnabled = enableEdit;
    CheckInButton->IsEnabled = enableEdit;
    LogBugButton->IsEnabled = enableEdit;
    LogFeedbackButton->IsEnabled = enableEdit;
    LogGuideButton->IsEnabled = enableEdit;
    AddGMTextButton->IsEnabled = enableEdit;
    DecreasePriorityButton->IsEnabled = enableEdit;
    IncreasePriorityButton->IsEnabled = enableEdit;
    InquireButton->IsEnabled = enableEdit;
    AvailableButton->Show(0, 1);
    UnavailableButton->Show(1, 1);
    UnavailableButton->IsEnabled = enableEdit;
}
