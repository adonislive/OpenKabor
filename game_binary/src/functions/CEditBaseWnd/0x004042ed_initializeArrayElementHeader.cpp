// 0x004042ed initializeArrayElementHeader: CUITexturePiece's default ctor -- the texture copied from g_EmptyTextureInfo
// (0x00630030, built by 0x004042a0, destroyed by 0x004042cc), the rect zeroed. thiscall, returns this.
#include "Interlocked.h"
#include "CUITextureInfo.h"   // CUITextureInfo, g_EmptyTextureInfo

// Left on purpose (measured): stub_004042ed is CUITexturePiece and this function is its default ctor: the
// texture copied from g_EmptyTextureInfo, the rect zeroed. Written on the real class
// (CUITexturePiece() : Texture(g_EmptyTextureInfo) {}) it compiles to 0x1F bytes, not 0x5A: eqgame copies the texture member
// by member with the name's reference count raised inline and zeroes the rect left first, while CUITextureInfo's implicit
// copy ctor is called out of line and CXRect() zeroes bottom first. 0x004042d6 calls it under this link name.
struct stub_004042ed {   // CUITextureInfo.h's member names
    char Valid;          // +0x00 Texture.Valid
    char pad[3];
    int* NameRep;        // +0x04 Texture.Name (its rep)
    int Width;           // +0x08
    int Height;          // +0x0C
    int TextureSlot;     // +0x10
    int RectLeft;        // +0x14 Rect
    int RectTop;
    int RectRight;
    int RectBottom;
    void* initializeArrayElementHeader();   // 0x004042ed
};

void* stub_004042ed::initializeArrayElementHeader()   // 0x004042ed
{
    int zero = 0;
    Valid = g_EmptyTextureInfo.Valid;
    int* p = (int*)g_EmptyTextureInfo.Name.rep;
    if (p) {
        int lockResult;
        int* volatile vp = p;
        INTERLOCKED_INCREMENT(vp, lockResult);
    }
    NameRep = (int*)g_EmptyTextureInfo.Name.rep;
    Width = g_EmptyTextureInfo.Width;
    Height = g_EmptyTextureInfo.Height;
    TextureSlot = g_EmptyTextureInfo.TextureSlot;
    RectLeft = zero;
    RectTop = zero;
    RectRight = zero;
    RectBottom = zero;
    return this;
}
