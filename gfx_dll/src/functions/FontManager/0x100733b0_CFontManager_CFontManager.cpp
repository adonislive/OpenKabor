/* 0x100733b0 CFontManager::CFontManager: for one Direct3D device; the buffers and the table of fonts are made by Init 0x10073640. It
   leaves indexBuffer and language unset; when Init fails, the destructor 0x10073480 comes to an indexBuffer that was never set. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

CFontManager::CFontManager(IDirect3DDevice8* device) : d3dDevice(device)
{
    discard = true;
    screenDC = NULL;
    memoryDC = NULL;
    vertexBuffer = NULL;
    nextIndex = 0;
}
