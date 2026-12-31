/* 0x100737f0 CFontManager::ReleaseVertexBuffer: releases the two buffers. Gives 0. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

#define SAFE_RELEASE(p) { if (p) { (p)->Release(); (p) = NULL; } }

int CFontManager::ReleaseVertexBuffer()
{
    SAFE_RELEASE(indexBuffer);
    SAFE_RELEASE(vertexBuffer);
    return 0;
}
