// CSidlManager::FindTexture(CXStr) (0x0059b8e0) -- the texture of that name
// (MMOBUGS EQClasses.h:3991 and Mac: FindTexture(CXStr) const)
#include "CSidlManager.h"
#include "CUITextureInfo.h"
#pragma optimize("t", on)

CUITextureInfo* CSidlManager::FindTexture(CXStr stringId) const   // 0x0059b8e0
{
    if (stringId.rep == 0)
        goto do_invalid;
    if (*(int*)(stringId.rep + 8) == 0) {
do_invalid:
        return 0;
    }
    {
        for (int i = 0; i < Textures.count; i++) {
            if (Textures[i]->Name == stringId)  // 0x00576a70
                return Textures[i];
        }
    }
    return 0;
}
