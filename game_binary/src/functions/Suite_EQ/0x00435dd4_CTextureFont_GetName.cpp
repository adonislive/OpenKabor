// 0x00435dd4 CTextureFont_GetName
// Mac (__Z20CTextureFont_GetName11EFontStyles) and PPC (CTextureFont_GetName__F11EFontStyles); the file was
// CTextureFont_InitializeTextureFont. One of the Suite_EQ module's free functions.
#include "Interlocked.h"

#include "CXStr.h"
#include "EQGfx_Dx8.h"   // t3dGetCachedFontName

struct CXStr_tf {
    int rep;
    CXStr_tf(int fontId) { rep = 0; t3dGetCachedFontName(fontId, &rep); }   // 0x007f9c04
    CXStr_tf(const CXStr_tf& o) {
        if (o.rep) {
            int zero;
            int* volatile vp = (int*)o.rep;
            INTERLOCKED_INCREMENT(vp, zero);
        }
        rep = o.rep;
    }
    ~CXStr_tf() { if (rep) ((CXStr*)this)->FreeRep(rep);  rep = 0; } // 0x00575dc0
};

CXStr __cdecl CTextureFont_GetName(int fontId) {   // 0x00435dd4; returns the real CXStr (0x00402247)
    CXStr_tf local(fontId);   // filled inside its own construction, as the binary does (no unwind state for it)
    return *(CXStr*)&local;
}
