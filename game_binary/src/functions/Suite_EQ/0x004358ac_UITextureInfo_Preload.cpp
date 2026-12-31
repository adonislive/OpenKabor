#include "CEQSuiteTextureLoader.h"
#include "CUITextureInfo.h"

// 0x004358ac UITextureInfo_Preload
// Mac (__Z21UITextureInfo_PreloadP14CUITextureInfo) and PPC (UITextureInfo_Preload__FP14CUITextureInfo); the file was
// loadTextureIfNeeded. One of the Suite_EQ module's free functions.


#include "EQMisc.h"   // g_DrawHandler
class CEQSuiteTextureLoader; extern "C" CEQSuiteTextureLoader g_0x00630398;

extern "C" int __cdecl UITextureInfo_Preload(CUITextureInfo* texturePtr)   // 0x004358ac; CUITextureInfo::Preload 0x005a9280 hands itself here
{
    if (!texturePtr)
        return 0;

    if (texturePtr->TextureSlot == -1) {
        g_DrawHandler.CreateTexture(*texturePtr); // 0x00630398; 0x004196a0
    }
    g_DrawHandler.GetTexture(*texturePtr); // 0x00630398; 0x00419941
    return 0;
}
