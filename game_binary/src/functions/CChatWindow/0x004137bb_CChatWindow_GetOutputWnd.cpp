
// 0x004137bb CChatWindow_GetOutputWnd
// MMOBUGS's list's name only (EQClasses.h:1149, CStmlWnd* GetOutputWnd(void)), the twin of GetInputWnd 0x00414ce4;
// ours: getUIElementInterface. It returns the output window, CWChatOutput. Caller: CChatManager::GetAllVisibleText
// 0x00413598. Its code sits right after CChatManager's static-init chain (0x0041377b-0x004137b1).
#include "CChatWindow.h"
CStmlWnd* CChatWindow::GetOutputWnd() { return CWChatOutput; }   // 0x004137bb
