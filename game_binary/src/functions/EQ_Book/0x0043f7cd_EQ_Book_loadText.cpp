#include "EQ_Note.h"   // the book's note (+0x571c)
#include "EQ_PC.h"
// 0x0043f7cd EQ_Book_loadText
// Mac (__ZN7EQ_Book8loadTextEv) and PPC (loadText__7EQ_BookFv) name it; ours: FormatBookText. It splits BookText into
// Lines and counts them in LineCount. Caller: EQ_Book::Activate 0x0043f1ed.
// thiscall, this=ESI (/Os), zero cache=EDI
// 0x4004 frame -> compiler auto-emits __chkstk (0x005c6c20)

#include <string.h>  // strcpy, strlen, strncpy (the real C runtime header)
void __cdecl HearBabel(char* text, char* output, unsigned char skillLevel);   // definer's C++ declaration; 0x005063a9
extern "C" int g_0x0062ffe0;                                 // EmptyStringValue


#include "EQ_Book.h"
void EQ_Book::loadText()   // 0x0043f7cd
{
    char lineBuf[8192];
    char srcBuf[8192];
    char* bookText;
    int breakPos;
    int charIndex;
    int sv;
    int length;
    int cp;
    volatile int found;
    int brkFound;
    int wrapFound;
    int wideFound;
    int len;
    int slen;
    char cv;

    bookText = BookText;
    breakPos = 0;
    found = 0;
    LineCount = 0;
    len = strlen(bookText);  // 0x005c69d0
    if (len != 0) {
        cv = BookText[len - 1];
        if (cv == '\n' || cv == '\r') {
            BookText[len - 1] = 0;
            strlen(bookText);  // 0x005c69d0
        }
    }
    strcpy(srcBuf, bookText);  // 0x005c63c0
    slen = strlen(srcBuf);  // 0x005c69d0

    if (Item->IsBook != 0) {
        charIndex = 0;
        if (0 < slen) {
            do {
                if (srcBuf[charIndex] == '`' || srcBuf[charIndex] == '~')
                    found = 1;
                charIndex = charIndex + 1;
            } while (charIndex < slen);
            if (found) {
                do {
                    slen = strlen(srcBuf);  // 0x005c69d0
                    if ((unsigned int)slen <= 0)
                        return;
                    brkFound = 0;
                    length = strlen(srcBuf);  // 0x005c69d0
                    cp = 0;
                    if (length <= 0) {
                        breakPos = 0x1e;
                    } else {
                        do {
                            if (!brkFound && (srcBuf[cp] == '`' || srcBuf[cp] == '~')) {
                                brkFound = 1;
                                breakPos = cp;
                            }
                            cp = cp + 1;
                        } while (cp < length);
                        if (!brkFound)
                            breakPos = 0x1e;
                    }
                    if (breakPos > length)
                        breakPos = length;
                    strcpy(lineBuf, (const char*)&g_0x0062ffe0);  // 0x005c63c0
                    strncpy(lineBuf, srcBuf, breakPos);  // 0x005c6f90
                    lineBuf[breakPos] = 0;
                    strcpy(srcBuf, srcBuf + breakPos + 1);  // 0x005c63c0
                    cv = (char)Item->Language;
                    if (cv < 0 || cv >= 0x20) {
                        strcpy(Lines[LineCount], lineBuf);  // 0x005c63c0
                    } else {
                        HearBabel(lineBuf,   // 0x005063a9
                            Lines[LineCount],
                            g_pCharInfo->Languages[cv]);
                    }
                    LineCount = LineCount + 1;
                    if (!brkFound && length < 0x1f)
                        srcBuf[0] = 0;
                } while (true);
            }
        }
        if (slen <= 0x1e)
            goto LAB_faab;
        while (0x1e < (unsigned int)strlen(srcBuf)) {  // 0x005c69d0
            wrapFound = 0;
            sv = 0x1e;
            do {
                if (!wrapFound && srcBuf[sv] == ' ') {
                    wrapFound = 1;
                    breakPos = sv;
                }
                sv = sv - 1;
            } while (0x14 < sv);
            if (!wrapFound)
                breakPos = 0x1e;
            strcpy(lineBuf, (const char*)&g_0x0062ffe0);  // 0x005c63c0
            strncpy(lineBuf, srcBuf, breakPos);  // 0x005c6f90
            lineBuf[breakPos] = 0;
            strcpy(srcBuf, srcBuf + breakPos);  // 0x005c63c0
            cv = (char)Item->Language;
            if (cv < 0 || cv >= 0x20) {
                strcpy(Lines[LineCount], lineBuf);  // 0x005c63c0
            } else {
                HearBabel(lineBuf,   // 0x005063a9
                    Lines[LineCount],
                    g_pCharInfo->Languages[cv]);
            }
            LineCount = LineCount + 1;
        }
LAB_fbd8:
        slen = strlen(srcBuf);  // 0x005c69d0
        if ((unsigned int)slen <= 0)
            return;
        cv = (char)Item->Language;
        if (cv < 0 || cv >= 0x20) {
            strcpy(Lines[LineCount], srcBuf);  // 0x005c63c0
            goto LAB_fc51;
        }
        HearBabel(srcBuf, Lines[LineCount], g_pCharInfo->Languages[cv]);   // 0x005063a9
        goto LAB_fc51;
    } else {
        if (slen <= 0x32) {
LAB_faab:
            cv = (char)Item->Language;
            if (cv < 0 || cv >= 0x20) {
                strcpy(Lines[0], srcBuf);  // 0x005c63c0
                goto LAB_fc51;
            }
            HearBabel(srcBuf, Lines[0], g_pCharInfo->Languages[cv]);   // 0x005063a9
            goto LAB_fc51;
        } else {
            while (0x32 < (unsigned int)strlen(srcBuf)) {  // 0x005c69d0
                wideFound = 0;
                sv = 0x32;
                do {
                    if (!wideFound && srcBuf[sv] == ' ') {
                        wideFound = 1;
                        breakPos = sv;
                    }
                    sv = sv - 1;
                } while (0x28 < sv);
                if (!wideFound)
                    breakPos = 0x32;
                strcpy(lineBuf, (const char*)&g_0x0062ffe0);  // 0x005c63c0
                strncpy(lineBuf, srcBuf, breakPos);  // 0x005c6f90
                lineBuf[breakPos] = 0;
                strcpy(srcBuf, srcBuf + breakPos);  // 0x005c63c0
                cv = (char)Item->Language;
                if (cv < 0 || cv >= 0x20) {
                    strcpy(Lines[LineCount], lineBuf);  // 0x005c63c0
                } else {
                    HearBabel(lineBuf,   // 0x005063a9
                        Lines[LineCount],
                        g_pCharInfo->Languages[cv]);
                }
                LineCount = LineCount + 1;
            }
            goto LAB_fbd8;
        }
    }
LAB_fc51:
    LineCount = LineCount + 1;
}
