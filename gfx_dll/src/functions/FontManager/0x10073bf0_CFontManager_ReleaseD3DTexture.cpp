/* 0x10073bf0 CFontManager::ReleaseD3DTexture: releases a texture and takes it off the list. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

#define SAFE_RELEASE(p) { if (p) { (p)->Release(); (p) = NULL; } }

inline void CFontManager::ReleaseD3DTexture(CD3DTexture8PointerNode* node) const
{
    if (node != NULL) {
        SAFE_RELEASE(node->texture);
        textures.Delete(node);
    }
}

/* Inline: the linker never merges an ordinary function with an inline one of the same code. The pointer makes the compiler write it
   out; the linker drops the pointer. */
#pragma inline_depth(0)
inline void writeOut_CFontManager_ReleaseD3DTexture(const CFontManager* manager, CD3DTexture8PointerNode* node)
{
    manager->CFontManager::ReleaseD3DTexture(node);
}
#pragma inline_depth()
__declspec(selectany) void (*g_writeOut_CFontManager_ReleaseD3DTexture)(const CFontManager*, CD3DTexture8PointerNode*)
    = writeOut_CFontManager_ReleaseD3DTexture;
