#include "CChatWindow.h"

// 0x00414ce4 CChatWindow_GetInputWnd
// PPC's and MMOBUGS's list's name (GetInputWnd__11CChatWindowFv; EQClasses.h:1148, CEditWnd* GetInputWnd(void));
// ours: GetChatInputBox. It returns the input box, CWChatInput. Callers: WndNotification 0x00413be9, ExecuteCmd
// 0x0054050c and CFriendsWnd::WndNotification 0x0041c8c2.
CEditWnd* CChatWindow::GetInputWnd()   // 0x00414ce4
{ return CWChatInput; }
