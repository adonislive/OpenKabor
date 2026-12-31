
// 0x0041110c CChatManager_FreeChatWindow
// thiscall: ECX = this, 1 stack param (RET 4)
// Original: EDX=count, EAX=i, ESI=ptr, EDI=temp for compare
// PUSH 1; POP EAX -> i=1
// CMP EDX,EAX; JLE -> if count <= 1 skip
// LEA ESI,[ECX+4] -> pointer to array[1]
// Loop body: MOV EDI,[ESI]; CMP EDI,[ESP+0xc] -> compare *ptr with param


#include "CChatManager.h"
void CChatManager::FreeChatWindow(int window)   // 0x0041110c
{
    int numChannels = ChatWindowCount;
    for (int i = 1; i < numChannels; i++) {
        if ((int)ChatWindows[i] == window) {
            if (AlwaysChatHereIndex == i) {
                AlwaysChatHereIndex = -1;
            }
            ChatWindows[i] = 0;
            return;
        }
    }
}
