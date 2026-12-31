#include "EQMisc.h"   // g_FontArial12
extern int g_0x0063d3ac; // font handle

// 0x0043f654 EQ_Book_drawBookText
// Mac (__ZN7EQ_Book12drawBookTextEv) and PPC (drawBookText__7EQ_BookFv) name it, in that spelling; ours: DrawBookText.
// It prints the two page numbers and the page's lines. Caller: EQ_Book::draw 0x0043f48a.

extern "C" int sprintf(char*, const char*, ...);

#include "EQ_TextO.h"


#include "EQ_Book.h"
void EQ_Book::drawBookText()   // 0x0043f654
{
    char buf[0x80];

    sprintf(buf, (const char*)"%d", CurrentPage + 1);   // 0x005fb348
    g_pTextO->WriteTextHD(buf, 0xe1, 0xf0, 0, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c

    sprintf(buf, (const char*)"%d", CurrentPage + 2);   // 0x005fb348
    g_pTextO->WriteTextHD(buf, 0x190, 0xf0, 0, g_FontArial12, 1); // 0x0063d3ac; 0x0049bf8c

    // Left page rows: pages [page, page+1)
    {
        short page = CurrentPage;
        short total = LineCount;
        short firstLine = page * 12;
        short endLine = firstLine + 12;
        if (endLine > total) endLine = total;
        for (short i = firstLine; i < endLine; i++) {
            g_pTextO->WriteTextHD( // 0x0049bf8c
                Lines[i], 0xa0,
                (i - firstLine) * 15 + 0x28,
                0, g_FontArial12, 1);   // 0x0063d3ac
        }
    }

    // Right page rows: pages [page+1, page+2)
    {
        short page = CurrentPage;
        short total = LineCount;
        short firstLine = (page + 1) * 12;
        if (firstLine > total) return;
        short endLine = firstLine + 12;
        if (endLine > total) endLine = total;
        for (short i = firstLine; i < endLine; i++) {
            g_pTextO->WriteTextHD( // 0x0049bf8c
                Lines[i], 0x154,
                (i - firstLine) * 15 + 0x28,
                0, g_FontArial12, 1);   // 0x0063d3ac
        }
    }
}
