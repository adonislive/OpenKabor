// 0x005a4b00 CTextureFont::FillIndexArray (Mac; our earlier name: WrapTextToWidth): fills the array with the line starts of the text
// wrapped at maxWidth; returns the line count (0 when it fails), the last line's width out through finalLineWidth

extern "C" void g_ctx_pad_CTextureFont_FillIndexArray(void) { }   // 0x005a4b00; the same original pad, named per file (as 0x00579dc0's g_ctx_pad_sit): one shared name _g_ctx_pad would be defined in 32 objects (a link duplicate)

#include "CXStr.h"
struct CXStr_wtw {
    int rep;
    ~CXStr_wtw() {
        if (rep) ((CXStr*)this)->FreeRep(rep); // 0x00575dc0
     rep = 0; }
};

#include "ArrayClass2.h"

#include "CTextureFont.h"

#pragma optimize("t", on)
int CTextureFont::FillIndexArray(CXStr_wtw textString, int maxWidth, ArrayClass2<int>& arr,
                                  int initialLineWidth, int* finalLineWidth) const   // 0x005a4b00
{
    struct WtwSlots { int cwPix; int lbPos; int lnCnt; };
    WtwSlots v;
    v.lnCnt = 0;
    int value = 0;
    int currentLineWidth = 0;
    int lastSpacePos = -1;
    v.cwPix = initialLineWidth;
    int totalHeight = 0;
    int textLen;
    int textPosition;
    int currentChar;
    unsigned int count;
    unsigned short lineBuffer[200];

    (&arr)->Assure(0);   // 0x005706f0
    if ((&arr)->Pages) (&arr)->Count = 0;

    {
        int idx0 = (&arr)->Count;
        v.lbPos = idx0;
        if (idx0 >= 0) {
            idx0++;
            (&arr)->Assure(idx0);   // 0x005706f0
            if ((&arr)->Valid)
                (&arr)->Count = idx0;
            if ((&arr)->Valid) {
                int* p = &(&arr)->GetElementRefIdx(v.lbPos);   // 0x00591cd0
                *p = 0;
            }
        }
    }

    if (maxWidth <= 0) {
        if (finalLineWidth) *finalLineWidth = 0;
        return 0;
    }
    v.lbPos = 0 + (int)((char*)&v.lbPos - (char*)&v.lbPos);
    textPosition = 0;

    while (1) {
        if (textString.rep) { textLen = *((int*)textString.rep + 2); } else { textLen = 0; }
        if (textPosition >= textLen) goto done;
        currentChar = (((CXStr*)&textString)->*(int (__fastcall CXStr::*)(int, int))&CXStr::GetUnicode)(textString.rep, textPosition);   // 0x005762c0 through a fastcall-typed member pointer (the rep passed as its second argument and the result taken whole, as in eqgame); the reference is the real ?GetUnicode@CXStr@@QAEFH@Z; cast kept on purpose (measured): without it there are more arguments than the declaration takes (C2197)
        currentLineWidth += GetKerning(value, currentChar);   // 0x005a4890
        currentLineWidth += GetWidth(currentChar);   // 0x005a4870
        while (1) {
            if ((unsigned short)currentChar == 0x20) {
                lastSpacePos = textPosition;
                if ((currentLineWidth >> value) != currentLineWidth + 1) goto width_check;
                if (currentLineWidth != value) goto width_check;
                goto width_check;
            }
            if ((unsigned short)currentChar == 0x0a) {
                int lineStart = textPosition + 1;
                count = (unsigned int)(&arr)->Count;
                if ((int)count >= 0) {
                    (&arr)->Assure((int)count + 1);   // 0x005706f0
                    if ((&arr)->Valid)
                        (&arr)->Count = (int)count + 1;
                    if ((&arr)->Valid)
                        (&arr)->Pages[(int)count >> (&arr)->PageShift][(&arr)->PageMask & (int)count] = lineStart;
                }
                break;
            } else goto width_check;

        width_check:
            if (currentLineWidth > maxWidth) {
                int spacePos = lastSpacePos;
                int ls;
                if (spacePos >= 0) { ls = spacePos; goto have_sp; }
                if (textPosition == 0) goto fail_path;
                spacePos = textPosition - 1;
                ls = spacePos;
            have_sp:
                count = (unsigned int)(&arr)->Count;
                textPosition = spacePos;
                int lineStart = ls + 1;
                if ((int)count >= 0) {
                    (&arr)->Assure((int)count + 1);   // 0x005706f0
                    if ((&arr)->Valid)
                        (&arr)->Count = (int)count + 1;
                    if ((&arr)->Valid)
                        (&arr)->Pages[(int)count >> (&arr)->PageShift][(&arr)->PageMask & (int)count] = lineStart;
                }
                break;
            }

            v.cwPix += GetKerning(value, currentChar);   // 0x005a4890
            if (v.lbPos < 200) {
                lineBuffer[v.lbPos] = (unsigned short)currentChar;
                v.lbPos++;
            }
            v.cwPix += GetWidth(currentChar);   // 0x005a4870
            value = currentChar;
            goto bump;
        }

        v.lnCnt++;
        totalHeight += GetHeight();   // 0x005a4930
        v.cwPix = 0;
        currentLineWidth = 0;
        lastSpacePos = -1;
        v.lbPos = 0;
        value = 0;
    bump:
        textPosition = textPosition + 1;
    }


done:
    if (finalLineWidth) *finalLineWidth = v.cwPix;
    return v.lnCnt + 1;

fail_path:
    return 0;
}
#pragma optimize("", on)

