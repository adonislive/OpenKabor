#include "CXStr.h"
#include "CEditWnd.h"
// 0x005a2a00 CEditWnd::ProcessText (Mac, MMOBUGS; our earlier name: ProcessEditWindowTags): Text from InputText without the item-link
// marks, each link's start, end, type and text kept (at most ten); then the line breaks (FillIndexArray 0x005a2570)

#include "Interlocked.h"

extern "C" {
    __declspec(selectany) extern const int g_0x005eb76c = 0x9;
}

class CXStr_pewt {
public:
    int rep;
    CXStr_pewt(const CXStr_pewt& src) {
        if (src.rep) {
            int zero;
            int* volatile vp = (int*)src.rep;
            INTERLOCKED_INCREMENT(vp, zero);
        }
        rep = src.rep;
    }
    CXStr_pewt() {}  // default ctor: no init (uninitialized rep)
    ~CXStr_pewt() { if (rep) ((CXStr*)this)->FreeRep(rep); rep = 0; } // 0x00575dc0
    int GetLength() { return rep ? *(int*)(rep + 8) : 0; }
};


#pragma optimize("y", off)
#pragma optimize("t", on)
void CEditWnd::ProcessText()   // 0x005a2a00
{
    CXStr_pewt* pText = &*(CXStr_pewt*)&Text;   // Text through this file's string type on purpose: its inline GetLength is the inline length read eqgame has here (measured: CXStr.h's GetLength is the out-of-line 0x00589360 and changes the code)
    item_link_count = 0;
    ((CXStr*)pText)->operator=(InputText);   // 0x00576140

    int tagOffset = 0;
    int currentPos = 0;

    while (currentPos < pText->GetLength()) {
        if ((short)((CXStr*)pText)->GetUnicode(currentPos) == 0x12) {   // 0x005762c0
            short charCode = ((CXStr*)pText)->GetUnicode(currentPos + 1);   // 0x005762c0
            short tagNumSpill = charCode - 0x30;
            int endTagPos = currentPos + 1;

            while (charCode != 0x12) {
                if (charCode == 0) break;
                endTagPos++;
                charCode = ((CXStr*)pText)->GetUnicode(endTagPos);   // 0x005762c0
            }

            if (charCode == 0) {
                ((CXStr*)(pText))->Delete(currentPos, 1); // 0x00577510
                tagOffset++;
                currentPos--;
            } else {
                LinkStartIndex[item_link_count] = currentPos;
                LinkStartTagged[item_link_count] = LinkStartIndex[item_link_count] + tagOffset;
                ((CXStr*)(pText))->Delete(endTagPos, 1); // 0x00577510
                int tagNum = (tagNumSpill & 0xffff) + (int)((char*)&tagNumSpill - (char*)&tagNumSpill);
                ((CXStr*)(pText))->Delete(currentPos, (&g_0x005eb76c)[tagNum] - 1); // 0x00577510
                tagOffset += (&g_0x005eb76c)[tagNum];
                LinkEndIndex[item_link_count] = (LinkStartIndex[item_link_count] - currentPos) - 8 + endTagPos;
                LinkEndTagged[item_link_count] = LinkEndIndex[item_link_count] + tagOffset;
                LinkTagType[item_link_count] = tagNum;

                LinkText[item_link_count].operator=((((CXStr*)(pText))->Mid(currentPos, LinkEndIndex[item_link_count] - currentPos))); // 0x004136d5; operator= 0x00576140

                currentPos = LinkEndIndex[item_link_count] - 1;
                item_link_count++;
            }
        }
        currentPos++;
    }
    FillIndexArray(*(CXStr*)&(*pText)); // 0x005a2570
}
#pragma optimize("", on)
