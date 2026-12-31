#include <stdlib.h>  // atoi (the real C runtime header)
#include "Interlocked.h"

extern "C" int  g_0x005eb76c;

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE (variadic to prevent cleanup combining) -- own pick-any copy

#include "CXStr.h"
CXStr operator+(const CXStr& source, const CXStr& rhs);   // 0x004136f2 (PPC operator+(const CXStr &, const CXStr &); declared here, not in CXStr.h: one more line there changes ArrayClass<CListboxColumnTemplate>::Assure 0x00580c00)

// CXStr operator+(const CXStr& a, const CXStr& b);          // operator+   // now operator+ in CXStr.h
#include "CStmlWnd.h"   // CStmlWnd::MakeWndNotificationTag 0x00581520

// Left on purpose (measured): `rep ? *(int*)((char*)rep + 8): 0` is the string's length (CXStr's rep +8), inline as
// the binary has it; with CXStr::GetLength() 0x00589360 instead the object's first code section is 537 bytes, not 542.
// Left on purpose (measured): flag stays char though Mac and PPC give bool. As bool, CEverQuest::dsp_chat 0x00537f99,
// which passes the byte g_bNewUI, converts it with != 0 and is 4 bytes longer (the link was 0 of 4).
void __cdecl ConvertItemTags(CXStr& str, char flag)   // 0x00502322
{
    int i = 0;
    while (i < (str.rep ? *(int*)((char*)str.rep + 8) : 0)) {
        if (str.GetUnicode(i) == 0x12) {
            EQTRACE("Found a tag in newtext");   // 0x00402314; 0x0060e398
            int j = i + 2;
            for (;;) {
                if (j >= (str.rep ? *(int*)((char*)str.rep + 8) : 0))
                    goto notfound;
                if (str.GetUnicode(j) == 0x12)
                    break;
                j++;
            }
            if (j == -1) {
            notfound:
                str.Delete(i, 1);
                i--;
            } else {
                int tagType = (unsigned short)(str.GetUnicode(i + 1)) - 0x30;
                if (flag) {
                    CXStr idText = str.Mid(i + 2, 6);
                    atoi(idText.operator char*());  // 0x005c67f6
                    CXStr dispText = str.Mid(i + 8, j - i - 8);
                    CXStr combined = operator+(idText, dispText);
                    CXStr tag = CStmlWnd::MakeWndNotificationTag(0x1a, dispText, combined);   // 0x00581520
                    EQTRACE("Tag created:");   // 0x00402314; 0x0060e388
                    EQTRACE(tag.operator char*());   // 0x00402314
                    tag += " ";   // CXStr::operator+=(const char*) 0x00577310; 0x005fbefc
                    str.Delete(i, j - i + 1);
                    str.Insert(i, tag);
                    i = i + (tag.rep ? *(int*)((char*)tag.rep + 8) : 0) - 1;
                } else {
                    str.Delete(j, 1);
                    str.Delete(i, (&g_0x005eb76c)[tagType] - 1);
                    i--;
                }
            }
        }
        i++;
    }
}
