#include "COptionsWnd.h"
// 0x0042c737 COptionsWnd_ChatPageOnProcessFrame
// Our descriptive name: ProcessChatOptionsTab. On the chat page, OnProcessFrame 0x0042b2a2 (through 0x0042b3e3) calls it; it calls
// SyncChatPage 0x0042a897. ChatPageOnProcessFrame is MMOBUGS's name (EQClasses.cpp); the Mac and PPC builds have no such function.
int COptionsWnd::ChatPageOnProcessFrame()   // 0x0042c737
{
    SyncChatPage();   // 0x0042a897
    return 0;
}
