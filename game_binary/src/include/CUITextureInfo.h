// CUITextureInfo.h -- shared class header.
// Name and members attested by PPC / eqmac: CUITextureInfo 0x00402285 (CXStr, int); Tile 0x005a9170 (CXRect, unsigned long,
// unsigned long) const; Tile 0x005a91e0 (CXRect, unsigned long*, unsigned long*) const; Draw 0x005a8ee0 (CXRect, CXRect, CXRect,
// unsigned long, unsigned long) const; Preload 0x005a9280 (); the free UITextureInfo_Tile 0x00435ba8, UITextureInfo_Draw 0x004358da
// and UITextureInfo_Preload 0x004358ac. MMOBUGS adds Draw 0x005a8f90 (CXRect, CXRect, CXRect, unsigned long*, unsigned long*) const.
// Layout 0x14 B from the ctor 0x00402285 and CListWnd's +0x158 member. Field names from our code (each field's note says what uses it).
#ifndef CUITEXTUREINFO_H
#define CUITEXTUREINFO_H

#include "CXStr.h"
#include "CXRect.h"
struct CXSize;   // 0x00599890's parameter. Left on purpose (measured): declared, not included: with CXSize.h included here
                 // CTrackingWnd's constructor 0x00437f45 is 2 bytes longer; the files that build one include CXSize.h

class CUITextureInfo {
public:
    unsigned char Valid;      // +0x00  the real ctors set 1 (the owners' default 0); both Tile (0x005a9170, 0x005a91e0) and both Draw (0x005a8ee0, 0x005a8f90) overloads return 0 while it is 0
    CXStr Name;               // +0x04  the texture file's name (GetName 0x00419c35; the loader looks it up by it)
    int   Width;              // +0x08  the texture's width: Tile divides the rect width by it
    int   Height;             // +0x0C  the texture's height
    mutable int TextureSlot;  // +0x10  -1 until CreateTexture 0x004196a0 stores the loader's table index (mutable: CreateTexture takes the info as const&, as Mac, PPC and MMOBUGS's list have it, and stores here)
    CUITextureInfo() {}                                                      // inline (its owners set the fields)
    CUITextureInfo(unsigned int textureSlot, int size);                      // 0x00595f70 (MMOBUGS CUITextureInfo(unsigned __int32, int): TextureSlot, then Width = Height = size)
    CUITextureInfo(CXStr name, int size);                                    // 0x00402285
    CUITextureInfo(CXStr name, CXSize size);                                 // 0x00599890 (MMOBUGS CUITextureInfo(CXStr, CXSize); LoadSidl 0x005992c0 builds its Textures from the XML texture entries with it)
    CXStr GetName() const;                                                   // 0x00419c35 (the definer's file name; returns Name)
    int Tile(CXRect rect, unsigned long color1, unsigned long color2) const;   // 0x005a9170
    int Tile(CXRect rect, unsigned long* top, unsigned long* bottom) const;    // 0x005a91e0
    int Draw(CXRect src, CXRect dest, CXRect clip, unsigned long color1, unsigned long color2) const; // 0x005a8ee0 (Mac, MMOBUGS EQClasses.h:4678; our earlier name: CUITexturePiece::prepareTextureForRendering)
    int Draw(CXRect src, CXRect dest, CXRect clip, unsigned long* colors1, unsigned long* colors2) const; // 0x005a8f90 (MMOBUGS EQClasses.h:4677; our earlier name: CUITexturePiece::adjustColorAlphaAndRender)
    int Preload();                                                           // 0x005a9280 (Mac, MMOBUGS EQClasses.h:4679; our earlier name: loadTextureIfNeeded): hands itself to UITextureInfo_Preload 0x004358ac
};   // 0x14 bytes

class CUITexturePiece {   // 0x24 bytes: a texture and the part of it to draw (MMOBUGS CUITexturePiece(CUITextureInfo, CXRect); the exe's string "CUiTexturePiece::Tile failed")
public:
    CUITextureInfo Texture;   // +0x00  the texture: both Draws below draw through its Draw (CUITextureInfo::Draw 0x005a8ee0)
    CXRect Rect;              // +0x14  the part of the texture to draw: Draw 0x005a9070 passes it as the source rect
    CUITexturePiece();        // 0x004042ed (MMOBUGS EQClasses.h:4691; copies g_EmptyTextureInfo, zeroes Rect). Its definer stays on the stand-in stub_004042ed (measured: on this class it is 0xF bytes longer); dedefine.txt points STextureAnimationFrame() 0x004042d6's call at it
    CUITexturePiece& operator=(const CUITexturePiece& src);   // 0x004043fc (out of line in eqgame: STextureAnimationFrame's assignment 0x00404347, AddFrame 0x00595d40 and CSpellGemWnd::Init 0x005a5d50 call it)
    int Draw(CXRect dest, CXRect clip, unsigned long color, unsigned long flags) const;   // 0x005a9070 (Rect as the source)
    int Draw(CXRect src, CXRect dest, CXRect clip, unsigned long color, unsigned long flags) const;   // 0x005a90f0
};   // 0x24 bytes

// An alias, so the link name stays CUITexturePiece_c_tiEmpty (extern "C", defined in CEditBaseWnd_data.cpp); it is declared once at the end of this header (SendCommand_thunk, which cannot include this header, keeps its own labelled declaration).
#define g_EmptyTextureInfo CUITexturePiece_c_tiEmpty   // 0x00630030  built by 0x004042a0 as CUITextureInfo("", 0) (the empty string 0x0062ffe0, size 0); CUITexturePiece's default ctor 0x004042ed copies it

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CUITextureInfo CUITexturePiece_c_tiEmpty;   // g_EmptyTextureInfo

#endif // CUITEXTUREINFO_H
