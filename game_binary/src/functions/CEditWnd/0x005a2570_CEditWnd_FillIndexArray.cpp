// COMPILE_FLAGS: /O2
#pragma optimize("s", on)   // CXStr's inline members defined /Os: its out-of-line ~CXStr / copy ctor are the binary's (CXStr checklist item 15)
#include "CXStr.h"
#pragma optimize("", on)     // back to this file's /O2
#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
// 0x005a2570 CEditWnd::FillIndexArray (Mac, MMOBUGS; our earlier name: ProcessEditWindowText): fills LineBreaks from the text: for a
// multi-line window the font's line breaks at the client width (CTextureFont::FillIndexArray 0x005a4b00), else one line from 0


#include "CTextureFont.h"
#include "CEditWnd.h"

void CEditWnd::FillIndexArray(CXStr textString) const   // 0x005a2570
{
    if ((((unsigned char)((unsigned int)WindowStyleFlags >> 16)) & 1) && FontPointer) {
        // CTextureFont::FillIndexArray 0x005a4b00 through a member pointer typed with the real CXStr on purpose: its own parameter is the look-alike CXStr_wtw (the same 4 bytes)
        (FontPointer->*(void (CTextureFont::*)(CXStr, int, ArrayClass2<int>*, int, int*))&CTextureFont::FillIndexArray)(textString, GetClientRect().Width(), &LineBreaks, 0, 0);   // 0x004187e6; slot 54, CXWnd::GetClientRect 0x00572390   // 0x005a4b00 (definer: int (CXStr_wtw, int, ArrayClass2<int>&, int, int*) const)
    } else {
        ArrayClass2<int>* p = &LineBreaks;
        if (p->Pages != 0)
            p->Count = 0;
        int oldCount = p->Count;
        if (oldCount >= 0) {
            int newCount = oldCount + 1;
            p->Assure(newCount);
            if (p->Valid)
                p->Count = newCount;
            if (p->Valid)
                p->Pages[oldCount >> p->PageShift][oldCount & p->PageMask] = 0;
        }
    }
}
