#include "CSocialEditWnd.h"


// 0x00432e0a CSocialEditWnd_Init
// MMOBUGS's list's name only (EQClasses.h:4108, void Init(void), private; EQClasses.cpp:2603, between the constructor
// 0x00432c80 and Activate 0x00432e1f, as this address sits in ours); Mac and PPC have no such name. Ours: Activate2.
// It zeroes SocialLine, SocialPage and SelectedIndex. Callers: the constructor 0x00432c80 and Activate 0x00432e1f, the
// way other windows call their Init.
void CSocialEditWnd::Init()   // 0x00432e0a
{
    SocialLine = 0;
    SocialPage = 0;
    SelectedIndex = 0;
}
