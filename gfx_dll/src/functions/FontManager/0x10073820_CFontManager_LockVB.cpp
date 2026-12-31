/* 0x10073820 CFontManager::LockVB: locks the two buffers for writing and gives where they start: both NULL when Direct3D refuses one.
   Two mistakes of the DLL's own: a buffer that could be locked when the other is refused stays locked, for the callers unlock only when they
   got a pointer; and without buffers it leaves the caller's two pointers as they are, in CCachedFont those of the last text, which are then
   written to. */
// COMPILE_FLAGS: /O2
#include "FontManager.h"

void CFontManager::LockVB(FONT_D3DTLVERTEX** corners, unsigned short** numbers)
{
    bool failed = false;

    if (vertexBuffer != NULL && indexBuffer != NULL) {
        if (discard) {
            if (FAILED(vertexBuffer->Lock(0, 0, (BYTE**)corners, D3DLOCK_DISCARD)))
                failed = true;
            if (FAILED(indexBuffer->Lock(0, 0, (BYTE**)numbers, D3DLOCK_DISCARD)))
                failed = true;
            discard = false;
        } else {
            if (FAILED(vertexBuffer->Lock(0, 0, (BYTE**)corners, D3DLOCK_NOOVERWRITE)))
                failed = true;
            if (FAILED(indexBuffer->Lock(0, 0, (BYTE**)numbers, D3DLOCK_NOOVERWRITE)))
                failed = true;
        }
        if (failed) {
            discard = true;
            *corners = NULL;
            *numbers = NULL;
        }
    }
}
