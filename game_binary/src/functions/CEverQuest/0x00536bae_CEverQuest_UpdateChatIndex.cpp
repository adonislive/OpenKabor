#include "EQ_TextIO.h"

// 0x00536bae CEverQuest::UpdateChatIndex
// Mac __ZN10CEverQuest15UpdateChatIndexEi, PPC UpdateChatIndex__10CEverQuestFi (in this function's slot). Ours was ui_something,
// Zeal's placeholder (game_functions.h:47).
#include <string.h>  // strlen (the real C runtime header)


#include "CEverQuest.h"
void CEverQuest::UpdateChatIndex(int cursorPos)   // 0x00536bae
{
    if (g_pTextIO != 0) {
        unsigned int chatLen = strlen(g_pEverQuest->InputBuffer);  // 0x005c69d0
        if (cursorPos <= 0) {
            g_pTextIO->CursorPos = 0;
        } else {
            g_pTextIO->CursorPos = cursorPos;
            int* pCursor = &g_pTextIO->CursorPos;
            if (*(unsigned int*)pCursor > chatLen)
                *(unsigned int*)pCursor = chatLen;
            EQ_TextIO* b = g_pTextIO;
            unsigned int* cursorMax = (unsigned int*)&b->CursorMax;
            unsigned int cv = b->CursorPos;
            if (cv > *cursorMax) *cursorMax = cv;
        }
        int* pScroll2 = &g_pTextIO->CursorMax;
        if (*(unsigned int*)pScroll2 > chatLen)
            *(unsigned int*)pScroll2 = chatLen;
    }
    g_pEverQuest->TextIORedrawPending = 1;
}
