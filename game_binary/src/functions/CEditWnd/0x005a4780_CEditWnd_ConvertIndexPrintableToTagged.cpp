#include "CEditWnd.h"

// 0x005a4780 CEditWnd::ConvertIndexPrintableToTagged (Mac, MMOBUGS): a printable index to its index in the tagged text (each link before it adds its tag's length, g_0x005eb76c)
extern "C" int g_0x005eb76c;
#pragma optimize("t", on)
int CEditWnd::ConvertIndexPrintableToTagged(int printableIndex)   // 0x005a4780
{
    int numTags = item_link_count;
    int idx = printableIndex;
    int offset;
    int i;
restart:
    offset = 0;
    i = 0;
    while (i < numTags) {
        if (idx <= LinkStartIndex[i]) {
        } else if (idx < LinkEndIndex[i]) {
            idx = LinkStartIndex[i];
            goto restart;
        }
        if (idx >= LinkEndIndex[i]) {
            int type = LinkTagType[i];
            offset += (&g_0x005eb76c)[type];
        }
        i++;
    }
    return offset + idx;
}
#pragma optimize("", on)
