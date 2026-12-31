#include "CBookWnd.h"
// 0x0040887f CBookWnd_ProcessText  __thiscall, SEH (__EH_prolog)
// Mac's, PPC's and MMOBUGS's list's name (EQClasses.h:886); ours: ParseAndFormatBookContent. It clears the pages through
// CleanPages 0x0040885a, then breaks BookContent into lines that fit Page0's client and clip rectangles
// (CTextureFont::DrawWrappedText 0x005a4a30) and appends them to the 100 PageStrings. Caller: SetBook 0x00408635.


extern "C" char g_0x0062ffe0[];
extern "C" char g_0x005fc0cc[];

extern "C" char* __cdecl strncpy(char*, const char*, unsigned int);   // real library name; 0x005c6f90
extern "C" int __cdecl UTF8_chrcmp(const char*, const char*);   // UTF8_chrcmp 0x00555b80: the definer's C name (also replaces an empty-parameter declaration of this name that stood above)
extern "C" int __cdecl UTF8_charCopy(char*, const char*);   // UTF8_charCopy 0x00555ad4: the definer's C name (also replaces an empty-parameter declaration of this name that stood above)

#include "CXWnd.h"

#include "CXStr.h"




#include "CTextureFont.h"
void CBookWnd::ProcessText()   // 0x0040887f
{
    CXStr lineStr;
    char lineBuf[0x800];
    char* scanPtr;
    char* bufPos;
    char* text;
    char* lineStart;
    CXStr* page;
    CTextureFont* font;
    int lineNum;

    CXRect rectClip = Page0->GetClientClipRect(); // 0x00574c10
    CXRect rectClient = Page0->GetClientRect();   // slot 54
    font = Page0->FontPointer;
    CleanPages(); // 0x0040885a
    text = ((CXStr*)(&BookContent))->operator char*(); // 0x00577e80

    CXStr* pages = PageStrings;
    CXStr* clr = pages;
    int n = 100;
    do {
        if (clr->rep) (clr)->FreeRep(clr->rep); // 0x00575dc0
        clr->rep = 0;
        clr++;
    } while (--n);

    if (*text == 0) goto cleanup;
    page = pages;

    do {                              // PAGE LOOP
        lineNum = 0;
        for (;;) {                    // LINE LOOP
            lineStr = g_0x0062ffe0; // 0x00576190
            scanPtr = text;
            lineStart = 0;
            lineBuf[0] = 0;
            bufPos = lineBuf;
            if (*scanPtr == 0)
                goto L_set;
            while (1) {
                if (UTF8_chrcmp(scanPtr, "`") == 0)   // 0x00555b80; 0x005fc0d0
                    goto L_after_loop;
                if (UTF8_chrcmp(scanPtr, " ") == 0)   // 0x00555b80; 0x005fbefc
                    lineStart = scanPtr;
                {
                    int len = UTF8_charCopy(bufPos, scanPtr);   // 0x00555ad4
                    scanPtr += len;
                    bufPos += len;
                    *bufPos = 0;
                    if (font->DrawWrappedText(CXStr(lineBuf), rectClient, rectClip, TextColor, 2, 0) > 1) {   // 0x005a4a30
                        goto L_after_loop;
                    }
                    if (*scanPtr == 0)
                        goto L_after_loop;
                }
            }
        L_after_loop:
            if (lineStart == 0 ||
                UTF8_chrcmp(scanPtr, "`") == 0 ||   // 0x00555b80; 0x005fc0d0
                *scanPtr == 0)
                goto L_set;
            goto L_after_set;
        L_set:
            lineStart = scanPtr;
        L_after_set:
            {
                int copyLen = (int)(lineStart - text);
                strncpy(lineBuf, text, copyLen); // _strncpy_pf
                lineBuf[copyLen] = 0;
            }
            page->operator+=(lineBuf); // 0x00577310
            page->operator+=(g_0x005fc0cc); // 0x00577310
            text = lineStart;
            if (*lineStart == 0) goto L_page_next;
            if (UTF8_chrcmp(scanPtr, "`") == 0 ||   // 0x00555b80; 0x005fc0d0
                UTF8_chrcmp(scanPtr, " ") == 0)   // 0x00555b80; 0x005fbefc
                text = lineStart + 1;
            lineNum++;
            if (lineNum >= 12) break;
        }
    L_page_next:
        page++;
    } while (*text != 0);

cleanup:
    ;
}
