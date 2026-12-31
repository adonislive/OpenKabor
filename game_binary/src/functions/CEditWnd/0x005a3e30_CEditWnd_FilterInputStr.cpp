#include <ctype.h>  // iswalpha, iswdigit, iswalnum (the real C runtime header)
#include "CXStr.h"
#include "CEditWnd.h"
// 0x005a3e30 CEditWnd::FilterInputStr (Mac, MMOBUGS)
// Filter characters in a CXStr based on filter mode and accepted character list.


#pragma optimize("t", on)

struct stub_cxstr {
    int rep;
    int GetLength() { return rep ? *(int*)(rep + 8) : 0; }
};


void CEditWnd::FilterInputStr(CXStr& str)   // 0x005a3e30
{
    int i = 0;
    while (true) {
        if (i >= ((stub_cxstr*)&str)->GetLength()) return;

        short c = (&str)->GetUnicode(i);   // 0x005762c0
        int allowed = 1;
        int filterMode = FilterMode;

        if (filterMode == 2 || filterMode == 1) {
            allowed = iswalpha(c);  // 0x005ca2b2
            goto LAB_aa;
        }
        if (filterMode == 3) {
            allowed = iswdigit(c);  // 0x005ca2c3
            goto LAB_aa;
        }
        if (filterMode == 4) {
            allowed = iswalnum(c);  // 0x005ca2df
            goto LAB_aa;
        }
        if ((unsigned short)c == 0x12) {
            (&str)->Delete(i, 1); // 0x00577510
            i++;
            continue;
        }
        goto LAB_b3;

    LAB_aa:
        if (allowed == 0) goto LAB_dd;

    LAB_b3:
        {
            CXStr* ac = &AcceptedChars;
            if (ac->rep != 0 && *(int*)(ac->rep + 8) > 0) {
                int dummy;
                if ((char)ac->Find((unsigned short)c, dummy) != 0) goto LAB_dd;   // 0x005782d0
            }
        }
        if (allowed != 0) goto LAB_e7;

    LAB_dd:
        (&str)->Delete(i, 1); // 0x00577510

    LAB_e7:
        i++;
    }
}

#pragma optimize("", on)
