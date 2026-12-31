// CEQSuiteTextureLoader.h -- shared class header.
// No ctor found in its folder.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctors / dtors (the later ctor /
// dtor step), overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CEQSUITETEXTURELOADER_H
#define CEQSUITETEXTURELOADER_H

#include "CXStr.h"
#include "CXRect.h"
#include "ArrayClass.h"   // the Textures member

class CUITextureInfo;

// One texture, 0x88 bytes: CreateTexture 0x004196a0 fills one (active, name); GetTexture 0x00419941 loads it on
// first use and keeps the result in renderCtx; UnloadAllTextures 0x004198b5 releases that and zeroes it. The loader keeps them in
// an ArrayClass<TextureEntry> at +0x08 (grown by ArrayClass<TextureEntry>::Assure 0x00419ba7). Moved here from CreateTexture 0x004196a0
// and UnloadAllTextures 0x004198b5, which each defined it.
struct TextureEntry {
    char active;                   // +0x00 in use (CreateTexture 0x004196a0 looks for 1, reuses a 0)
    char name[0x7f];               // +0x01
    char term;                     // +0x80 the name's terminator when it is cut to 0x7f characters
    int  renderCtx;                // +0x84 GetTexture 0x00419941's result (0 until loaded)
};

class CEQSuiteTextureLoader {
public:
    unsigned int CreateTexture(const CUITextureInfo&);                        // 0x004196a0 (Mac's, PPC's and MMOBUGS's list's name and type; ours: loadTextureByName(void*))
    void UnloadAllTextures();                                                 // 0x004198b5
    int GetTexture(const CUITextureInfo&);                                    // 0x00419941 (Mac's, PPC's and MMOBUGS's list's name and parameter type; ours: getTextureRenderContext(void*); the list returns T3D_tagBMINFO*)

    int Unknown0x00;                     // +0x00  zeroed by the constructor (0x00419ca4) and CDisplay::InitNewUI; nothing reads it
    int World;                           // +0x04  CDisplay::InitNewUI stores the display's World; t3dDefineBMInfo / t3dUndefineBMInfo take it
    ArrayClass<TextureEntry> Textures;   // +0x08  the loaded textures (CreateTexture 0x004196a0, GetTexture 0x00419941, UnloadAllTextures 0x004198b5)
};                                       // 0x18 bytes (g_DrawHandler, 0x00630398, is the one object; MMOBUGS __DrawHandler //g_SuiteTextureLoader)

#endif // CEQSUITETEXTURELOADER_H
