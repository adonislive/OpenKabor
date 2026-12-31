#include "CXStr.h"
#include "CEditWnd.h"
#include "CTextureFont.h"
// 0x005a4230 CEditWnd::CalculateScrollRange (Mac, MMOBUGS)
// with ScrollToEnd and style bit 0x10000 set: the line breaks again (FillIndexArray 0x005a2570), then the vertical scroll range from the line count times the font height, the position kept inside it
#include "Interlocked.h"




static inline int clamp_zero_csr(int x) { return ((x < 0) - 1) & x; }

#pragma optimize("t", on)
void CEditWnd::CalculateScrollRange()   // 0x005a4230
{
    if (ScrollToEnd) {
        if ((unsigned char)(WindowStyleFlags >> 16) & 1) {
            CXRect rect = GetClientRect();   // slot 54
            FillIndexArray(*(CXStr*)&(Text)); // 0x005a2570
            int lc = LineBreaks.Count;
            int totalHeight = FontPointer->GetHeight() * lc;
            if (totalHeight > rect.bottom - rect.top) {
                int newScrollPos = rect.top - rect.bottom + totalHeight;
                VScrollMax = newScrollPos;
                int currentScroll = VScrollPos;
                if (newScrollPos >= (currentScroll < 0 ? 0 : currentScroll)) {
                    newScrollPos = ((currentScroll < 0) - 1) & currentScroll;
                }
                VScrollPos = newScrollPos;
                return;
            }
            VScrollMax = 0;
            VScrollPos = 0;
        }
    }
}
#pragma optimize("", on)
