#include "CGaugeWnd.h"
#include "CXWnd.h"
extern char g_0x0062c12c[]; // 0x0062c12c: a byte per gauge type (EQType), 0 = no tooltip
// 0x005c2d80 CGaugeWnd::SpecialToolTip (Mac, MMOBUGS EQClasses.h:1957): for a gauge type with tooltips, when the text or value has
// changed, sets the tooltip (CXWnd::SetTooltip 0x00408365) to the text with its newlines as spaces and, for a value above 0, " <N%>";
// then keeps the text and value

#include "Interlocked.h"

#include <stdio.h>   // sprintf 0x005c5f6c (the real C runtime header)


#include "CXStr.h"
#pragma optimize("t", on)


// 0x005c2d80
void CGaugeWnd::SpecialToolTip()
{
    if (g_0x0062c12c[EQType] == 0) return;

    if (GaugeText.Compare(PrevGaugeText, 0) == 0 && GaugeValue == PrevGaugeValue) return;   // CXStr::Compare 0x00576380

    CXStr local(GaugeText);

    int i = 0;
    while (i < (local.rep ? *(int*)(local.rep + 8) : 0)) {
        if ((char)local.GetChar(i) == '\n') local.SetChar(i, ' ');
        i++;
    }

    if (GaugeValue > 0) {
        if (local.rep && *(int*)(local.rep + 8) > 0) {
            local += " ";   // 0x005fbefc
        }
        local += "<";   // 0x0062a94c
        char buf[20];
        sprintf(buf, "%d", (GaugeValue + 5) / 10);  // 0x005fb348
        local += buf;
        local += "%>";   // 0x0062c16c
    }

    SetTooltip(local);
    PrevGaugeText = GaugeText;
    PrevGaugeValue = GaugeValue;
}

#pragma optimize("", on)
