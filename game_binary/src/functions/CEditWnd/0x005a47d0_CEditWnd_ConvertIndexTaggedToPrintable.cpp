#include "CEditWnd.h"

// 0x005a47d0 CEditWnd::ConvertIndexTaggedToPrintable (MMOBUGS; our earlier name: ConvertTaggedToPrintableIndex): an index in the tagged text to its printable index (each link ending at or before it takes off its tag's length, g_0x005eb76c)

extern "C" int g_0x005eb76c[];

#pragma optimize("t", on)
int CEditWnd::ConvertIndexTaggedToPrintable(int taggedIndex)   // 0x005a47d0
{
    int count = item_link_count;
    int offset = 0;
    if (count > 0) {
        int i = 0;
        for (; count > 0; count--) {
            if (taggedIndex >= LinkEndTagged[i])
                offset -= g_0x005eb76c[LinkTagType[i]];
            i++;
        }
    }
    return offset + taggedIndex;
}
#pragma optimize("s", on)
