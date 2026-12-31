#include "CXWndManager.h"
#include "CEditWnd.h"
// 0x005a4300 CEditWnd::GetHorzOffset (Mac, MMOBUGS; our earlier name: CalculateTextOffset): the text's x offset in the client rect,
// 0 when multi-line (style bit 0x10000); right-aligned when the text (with a | while focused) is too wide or Unknown0FC is 2, centred when it is 1

#include "Interlocked.h"

extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

#include "CXStr.h"

class CEditWnd_to_v;
struct CXStr_to;

#include "CTextureFont.h"

struct CXStr_to {
    int rep;

    CXStr_to(const CXStr_to& o) {
        int r = o.rep;
        if (r) {
            int zero;
            int* volatile vp = (int*)r;
            INTERLOCKED_INCREMENT(vp, zero);
        }
        rep = o.rep;
    }
    ~CXStr_to() {
        if (rep) ((CXStr*)this)->FreeRep(rep); // 0x00575dc0
     rep = 0; }
};

class CEditWnd_to_v { public:   // left on purpose: GetDisplayString (slot 64, 0x005a3890) read into the look-alike CXStr_to; with the real CXStr the build's image came out 0x20 short
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9C();
    virtual void vA0(); virtual void vA4(); virtual void vA8(); virtual void vAC();
    virtual void vB0(); virtual void vB4(); virtual void vB8(); virtual void vBC();
    virtual void vC0(); virtual void vC4(); virtual void vC8(); virtual void vCC();
    virtual void vD0(); virtual void vD4();
    virtual void v54_GetClientRect();   // slot 54 (called as the real GetClientRect below)
    virtual void vDC(); virtual void vE0(); virtual void vE4(); virtual void vE8();
    virtual void vEC(); virtual void vF0(); virtual void vF4(); virtual void vF8();
    virtual void vFC();
    virtual CXStr_to GetText();                   // slot 64 (vtable +0x100), GetDisplayString 0x005a3890: the string returned by value
};


#pragma optimize("t", on)
int CEditWnd::GetHorzOffset() const   // 0x005a4300
{
    if ((unsigned char)(WindowStyleFlags >> 16) & 1) return 0;

    CXStr_to textStr = ((CEditWnd_to_v*)this)->GetText();
    CXRect rect = GetClientRect();   // slot 54

    if ((const CXWnd*)this == (*g_ppCXWndManager)->GetFocusWnd()) { // 0x00809c34; 0x005a07c0 (this as its const CXWnd base: VC6 does not compare a const CEditWnd* with a CXWnd*)
        ((CXStr*)(&textStr))->operator+=((const char*)((int)"|")); // 0x00577310; 0x0062b57c
    }

    int width = (FontPointer->*(int (CTextureFont::*)(CXStr_to))&CTextureFont::GetTextExtent)(textStr);   // 0x005a48b0 (definer takes the real CXStr by value)
    if (width + 5 > rect.right - rect.left) {
        int len = SelRevFlag ? Caret_End : Caret_Start;
        ((CXStr*)(&textStr))->operator=(*(CXStr*)&(((CXStr*)(&textStr))->Left(len))); // 0x00576140
    }

    int width2 = (FontPointer->*(int (CTextureFont::*)(CXStr_to))&CTextureFont::GetTextExtent)(textStr);   // 0x005a48b0 (definer takes the real CXStr by value)
    int offset = 0;
    if (width2 + 5 > rect.right - rect.left || Unknown0FC == 2) {
        offset = rect.right - width2 - rect.left - 5;
    } else if (Unknown0FC == 1) {
        offset = (rect.right - width2 - rect.left) / 2;
    }
    return offset;
}
#pragma optimize("", on)
