#include "EQMisc.h"   // g_FontArial12
extern int g_0x0063d3ac; // best guess: EQ_POINTER_FONT_ARIAL12
// 0x0043f607 EQ_Book_DrawBookPages
#include "EQ_TextO.h"
#include "EQ_Book.h"
void EQ_Book::DrawBookPages()   // 0x0043f607
{
    short n = LineCount;
    if(n > 14) n = 14;
    if(n <= 0) return;
    int y = 0x46;
    char* text = Lines[0];
    int count = (int)n;
    do {
        g_pTextO->WriteTextHD(text, 0xC8, y, 0, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c
        y += 15;
        text += 0x3C;
        count--;
    } while(count);
}
