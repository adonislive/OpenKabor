/* FontManager.h -- the fonts drawn from textures. The classes, their functions and the parameter types are named after the Mac
   client's symbols, which were made from this DLL's own source (EQGfx_Dx8/INCLUDE/FontManager.h); the members' names are
   ours, for what the code does with them. */
#ifndef FONTMANAGER_H
#define FONTMANAGER_H
#include <windows.h>
#include <d3d8.h>
#include "CXStr.h"
#include "ArrayClass2.h"

enum EFontStyles { FontStyle_0 };                /* the number of a font as the game asks for it, 0 to 6. The clients' symbols
                                                    give only the types' names of these three, not those of the values */
enum ESupportedLanguages { SupportedLanguage_0 };   /* the number of a language, 0 to 7 */
enum EAvailableLogFonts { AvailableLogFont_0 };  /* the number of an entry in CFontManager's logFonts, 0 to 27 */

struct CXRect {
    int left, top, right, bottom;

    CXRect() { left = top = right = bottom = 0; }                                                   /* the copy the compiler made of it: 0x100769d0 */
    CXRect(int l, int t, int r, int b) { left = l; top = t; right = r; bottom = b; }
    int Width() const { return right - left; }
    int Height() const { return bottom - top; }
    bool IsEmpty() const { return Width() <= 0 || Height() <= 0; }
    CXRect& operator=(const CXRect& from)
    {
        left = from.left;
        top = from.top;
        right = from.right;
        bottom = from.bottom;
        return *this;
    }
};

struct FONT_D3DTLVERTEX {               /* a corner of a character, ready for the screen; the fields of Direct3D's D3DTLVERTEX */
    float sx, sy, sz, rhw;
    unsigned long color, specular;      /* the top byte of specular is the fog: 0xff none */
    float tu, tv;
};

struct CD3DTexture8PointerNode {
    IDirect3DTexture8* texture;         /* +0x00 */
    CD3DTexture8PointerNode* next;      /* +0x04 */
    CD3DTexture8PointerNode* previous;  /* +0x08 */

    IDirect3DTexture8* GetTexture() const { return texture; }                                       /* the name is ours */
    CD3DTexture8PointerNode(IDirect3DTexture8* texture) { this->texture = texture; next = NULL; previous = NULL; }
};

/* The functions of the lists have names of ours; the Mac symbols give only the destructors. */
class CD3DTexture8PointerList {
public:
    int count;                          /* +0x04: how many */
    CD3DTexture8PointerNode* first;     /* +0x08 */
    CD3DTexture8PointerNode* last;      /* +0x0C */

    CD3DTexture8PointerList() : count(0), first(NULL), last(NULL) { }
    virtual ~CD3DTexture8PointerList()                                                              /* 0x100761b0 */
    {
        while (first != NULL)
            Delete(first);
    }
    void Insert(CD3DTexture8PointerNode* node)                                                      /* called as in CCachedFontGlyphList */
    {
        if (first == NULL && last == NULL) {
            first = node;
        } else {
            last->next = node;
            node->previous = last;
            node->next = NULL;
        }
        last = node;
    }
    CD3DTexture8PointerNode* InsertAndNew(IDirect3DTexture8* texture)                               /* called as in CCachedFontGlyphList */
    {
        CD3DTexture8PointerNode* node = new CD3DTexture8PointerNode(texture);

        if (node != NULL) {
            count++;
            Insert(node);
        }
        return node;
    }
    CD3DTexture8PointerNode* Remove(CD3DTexture8PointerNode* node);                                 /* 0x100762e0, one copy with CCachedFontList's */
    void Delete(CD3DTexture8PointerNode* node)
    {
        if (node != NULL) {
            Remove(node);
            delete node;
            count--;
        }
    }
};

class CCachedFont;
struct CCachedFontNode {                /* the name is the PPC client's */
    CCachedFont* font;                  /* +0x00 */
    CCachedFontNode* next;              /* +0x04 */
    CCachedFontNode* previous;          /* +0x08 */

    CCachedFontNode(CCachedFont* font) { this->font = font; next = NULL; previous = NULL; }
};

class CCachedFontList {
public:
    int count;                          /* +0x04: how many */
    CCachedFontNode* first;             /* +0x08 */
    CCachedFontNode* last;              /* +0x0C: the one used last */

    CCachedFontList() : count(0), first(NULL), last(NULL) { }
    virtual ~CCachedFontList()                                                                      /* 0x100762a0 */
    {
        while (first != NULL)
            Delete(first);
    }
    CCachedFontNode* Remove(CCachedFontNode* node);                                                 /* 0x100762e0 */
    void Delete(CCachedFontNode* node)
    {
        if (node != NULL) {
            Remove(node);
            delete node;
            count--;
        }
    }
    void Insert(CCachedFontNode* node)                                                              /* called as in CCachedFontGlyphList */
    {
        if (first == NULL && last == NULL) {
            first = node;
        } else {
            last->next = node;
            node->previous = last;
            node->next = NULL;
        }
        last = node;
    }
    CCachedFontNode* InsertAndNew(CCachedFont* font)                                                /* called as in CCachedFontGlyphList */
    {
        CCachedFontNode* node = new CCachedFontNode(font);

        if (node != NULL) {
            count++;
            Insert(node);
        }
        return node;
    }
    void MoveToEnd(CCachedFontNode* node)
    {
        if (node != NULL) {
            Remove(node);
            Insert(node);
        }
    }
};

struct SLogFontEntry : LOGFONTA {
    CXStr name;                         /* +0x3C */
    int maxTextures;                    /* +0x40: how many textures it may have */
    int textureSize;                    /* +0x44: the size of its textures */
    CCachedFontNode* fontNode;          /* +0x48: the font, once it is made */

    SLogFontEntry() : maxTextures(1), textureSize(256), fontNode(NULL) { }                          /* the copy the compiler made of it: 0x10078f10 */
};

struct CCachedFontGlyphTextureInfo {    /* where a character is in the textures */
    int row, column;                    /* +0x00, +0x04: the row and the column of its place */
    CXRect rect;                        /* +0x08: in the texture */
    int textureNumber;                  /* +0x18: the number of the texture; -1: none */

    /* the names of these are ours */
    int GetLeft() const { return rect.left; }
    int GetTop() const { return rect.top; }
    int GetRight() const { return rect.right; }
    int GetBottom() const { return rect.bottom; }
    CCachedFontGlyphTextureInfo() : row(0), column(0), textureNumber(0) { }
};

struct CCachedFontGlyphInfo {           /* the name is the PPC client's */
    bool inTexture;                     /* +0x00: it is in a texture */
    int character;                      /* +0x04 */
    int width;                          /* +0x08 */
    CCachedFontGlyphTextureInfo textureInfo; /* +0x0C */

    CCachedFontGlyphInfo() : character(0), width(0) { }
};

struct CCachedFontGlyphNode {           /* the name is the PPC client's */
    CCachedFontGlyphInfo glyph;         /* +0x00 */
    CCachedFontGlyphNode* next;         /* +0x28 */
    CCachedFontGlyphNode* previous;     /* +0x2C */

    CCachedFontGlyphNode(const CCachedFontGlyphInfo& glyph) : glyph(glyph), next(NULL), previous(NULL) { }
};

struct CCachedFontGlyphNodePointer {    /* an element of the table by character */
    CCachedFontGlyphNode* node;         /* +0x00 */

    CCachedFontGlyphNodePointer() : node(NULL) { }
};

class CCachedFontGlyphList {
public:
    int count;                          /* +0x04: how many */
    CCachedFontGlyphNode* first;        /* +0x08: the one used longest ago */
    CCachedFontGlyphNode* nextToReuse;  /* +0x0C: the one whose place is given up next */
    CCachedFontGlyphNode* last;         /* +0x10 */

    CCachedFontGlyphList() : count(0), first(NULL), nextToReuse(NULL), last(NULL) { }
    virtual ~CCachedFontGlyphList()                                                                 /* 0x100763b0 */
    {
        while (first != NULL)
            Delete(first);
    }
    void Insert(CCachedFontGlyphNode* node)
    {
        if (first == NULL && last == NULL) {
            first = node;
            last = node;
            nextToReuse = node;
        } else {
            last->next = node;
            node->previous = last;
            node->next = NULL;
            last = node;
            if (nextToReuse == NULL)
                nextToReuse = node;
        }
    }
    CCachedFontGlyphNode* InsertAndNew(CCachedFontGlyphInfo glyph);                                 /* 0x100763f0 */
    CCachedFontGlyphNode* Remove(CCachedFontGlyphNode* node);                                       /* 0x10076460 */
    void Delete(CCachedFontGlyphNode* node)
    {
        if (node != NULL) {
            Remove(node);
            delete node;
            count--;
        }
    }
    void MoveToEnd(CCachedFontGlyphNode* node)
    {
        if (node != NULL) {
            Remove(node);
            Insert(node);
        }
    }
};

struct CCachedFontGlyphTextureStatus {  /* a texture and which of its places are taken */
    int number;                         /* +0x00: its number */
    int rows, columns;                  /* +0x04, +0x08: how many rows and columns of places */
    int placeWidth, placeHeight;        /* +0x0C, +0x10: the width and the height of a place */
    ArrayClass2<ArrayClass2<bool> > taken; /* +0x14: [row][column]: the place is taken */
};

class CCachedFontGlyphTextureAllocator {
public:
    ArrayClass2<CCachedFontGlyphTextureStatus> textures; /* +0x04 */
    int placeCount;                     /* +0x20: how many places there are */
    int freeCount;                      /* +0x24: how many are free */
    CCachedFontGlyphTextureInfo lastPlace; /* +0x28: the place given last */

    CCachedFontGlyphTextureAllocator() : placeCount(0), freeCount(0) { }
    virtual ~CCachedFontGlyphTextureAllocator();                                                    /* 0x10075ca0 */
    void AddTexture(unsigned int number, int size, int width, int height);                          /* 0x10075d10 */
    void GetFreeTexturePiece(CCachedFontGlyphTextureInfo* info);                                    /* 0x10075fc0 */
};

struct STextureVertexBuffer {           /* what one texture has to draw */
    int indexCount;                     /* +0x00: how many indices (numbers of corners) it will have */
    int firstIndex;                     /* +0x04: where they start */
    int indicesWritten;                 /* +0x08: how many there are by now */

    STextureVertexBuffer() : indexCount(0), firstIndex(0), indicesWritten(0) { }
};

struct SUnicodeCharPos {                /* a character of a line */
    wchar_t code;                       /* +0x00 */
    int x;                              /* +0x04: x in the line */
    bool visible;                       /* +0x08: to be drawn */

    void Set(wchar_t c, int x, bool visible) { code = c; this->x = x; this->visible = visible; }    /* the name is ours */
    SUnicodeCharPos() : code(0), x(0), visible(true) { }
};

struct SUnicodeCharLine {
    ArrayClass2<SUnicodeCharPos> characters; /* +0x00 */
    int y;                              /* +0x1C */
    int usedWidth, start;               /* +0x20, +0x24: the width of its characters; where it starts in the text */
    int offsetX;                        /* +0x28: what centering or right alignment adds to each x */

    void Add(SUnicodeCharPos character) { characters.AddElement(character); }
    void RemoveLast() { characters.DeleteElement(characters.GetCount() - 1); }
    void Align(int width, bool center, bool right)                                                  /* the name is ours */
    {
        int used = usedWidth;

        offsetX = 0;
        if (center)
            offsetX = (width - used) / 2;
        else if (right)
            offsetX = width - used;
    }
};

class CFontManager;
class CCachedFont {
public:
    HDC characterDC;                    /* +0x04: the drawing context its characters are made with */
    TEXTMETRICA metrics;                /* +0x08 */
    HFONT fontHandle;                   /* +0x40 */
    HGDIOBJ oldFont;                    /* +0x44: the one selected before it */
    HBITMAP bitmap;                     /* +0x48: where a character is drawn */
    HGDIOBJ oldBitmap;                  /* +0x4C: the one selected before it */
    unsigned long* bitmapBits;          /* +0x50: the bitmap's points */
    EAvailableLogFonts logFontNumber;   /* +0x54: its entry */
    CFontManager* fontManager;          /* +0x58 */
    int maxTextures;                    /* +0x5C: how many textures it may have */
    int textureSize;                    /* +0x60: the size of its textures */
    CXStr faceName;                     /* +0x64: the font's name */
    mutable ArrayClass2<CD3DTexture8PointerNode*> textures; /* +0x68 */
    int charHeight;                     /* +0x84: the height of a character's place */
    int maxCharWidth;                   /* +0x88: the width of the place */
    mutable ArrayClass2<CCachedFontGlyphNodePointer> glyphsByCharacter; /* +0x8C: by character */
    mutable CCachedFontGlyphList glyphList; /* +0xA8 */
    mutable CCachedFontGlyphTextureAllocator textureAllocator; /* +0xBC */
    mutable ArrayClass2<STextureVertexBuffer> textureBuffers; /* +0x100: by texture */
    mutable FONT_D3DTLVERTEX* lockedVertices; /* +0x11C: the locked vertex buffer */
    mutable unsigned short* lockedIndices; /* +0x120: the locked index buffer */
    mutable int indicesWritten;         /* +0x124: the indices of all textures by now */

    CCachedFont(CFontManager* manager, EAvailableLogFonts entry, int textures, int size);           /* 0x100752e0 */
    virtual int RenderWrappedText() const;                                                          /* 0x10078590 */
    virtual ~CCachedFont();                                                                         /* 0x10075080 */
    void ReleaseAllTextures();                                                                      /* a part of the next one */
    void ReleaseAllResources();                                                                     /* all of it; both names are the PPC client's */
    int Init(LOGFONTA font, HDC dc);                                                                /* 0x10075480; 0 when it worked */
    void CreateCachedFontGlyph(wchar_t character) const;                                            /* 0x100756d0 */
    CCachedFontGlyphNode* GetCachedFontGlyph(wchar_t character) const;                              /* 0x10075840 */
    void CopyBitmapToTexture(CCachedFontGlyphTextureInfo info) const;                               /* 0x100759f0 */
    void GetFreeTexturePieceWrapper(wchar_t character, CCachedFontGlyphTextureInfo* info) const;    /* 0x10075ae0 */
    void CreateTexture(int size) const;                                                             /* built into its callers, below */
    void DrawCharacter(wchar_t character) const;                                                    /* the same; the name is ours */
    CXStr GetName() const { return faceName; }                                                      /* the compiler's copy: 0x10070ec0; the PPC client's name */
    const CCachedFontGlyphTextureInfo& FindFontChar(wchar_t character) const                        /* built into its callers; the Mac names it and gti */
    {
        if (glyphsByCharacter[character].node != NULL) {
            const CCachedFontGlyphNode* node = glyphsByCharacter[character].node;

            if (node->glyph.inTexture)
                return node->glyph.textureInfo;
        }
#pragma bss_seg(".datz$10646808")   /* gti 0x10646810 and its "made" flag 0x10646808 */
        static CCachedFontGlyphTextureInfo gti;

        gti.row = gti.column = -1;
        gti.rect.left = 0;
        gti.rect.top = 0;
        gti.rect.right = 0;
        gti.rect.bottom = 0;
        return gti;
    }
#pragma bss_seg()
    int GetHeight() const { return charHeight; }                                                    /* the names of these two are eqgame's, CTextureFont's */
    int GetKerning(wchar_t previous, wchar_t character) const { return 0; }
    int GetWidth(wchar_t character) const;                                                          /* 0x10076500 */
    /* AddToTextureCount for text that is drawn whole; the name is the PPC client's */
    void AddToTextureCountNoClip(ArrayClass2<SUnicodeCharLine>* lines, int line, int character) const
    {
        wchar_t c = (*lines)[line].characters[character].code;
        int texture = FindTexture(c);

        if (texture != -1)
            textureBuffers[texture].indexCount += 6;
    }
    void ClearCounts() const;                                                                       /* the names of these two are ours */
    void Lock(int total) const;
    int FindTexture(wchar_t character) const;                                                       /* 0x10076570: its texture's number, or -1; our name */
    int DrawCharPiece(wchar_t character, int x, int y, CXRect clip, unsigned long color) const;     /* 0x100765e0 */
    int DrawCharPieceScaled(wchar_t character, float x, float y, unsigned long color, float width, float height, float depth) const;   /* 0x100769e0 */
    void AddToTextureCount(ArrayClass2<SUnicodeCharLine>* lines, int line, int index, CXRect clip) const;   /* 0x10076d10 */
    int GetTextExtent(CXStr text) const;                                                            /* 0x10076e90 */
    int DrawWrappedText(CXStr text, CXRect place, CXRect clip, unsigned long color, unsigned short flags, int start) const;   /* 0x10076fa0 */
    int DrawNameTagText(CXStr text, CXRect place, unsigned long color, unsigned short flags, float depth) const;              /* 0x10077d10 */
    /* named after the same function in eqgame, CTextureFont's; in the Mac and PPC clients that one takes an ArrayClass2<unsigned int> */
    int FillIndexArray(CXStr text, int width, ArrayClass2<int>& starts, int begin, int* end) const;                                 /* 0x100786d0 */
};

class CFontManager {
public:
    virtual void InitializeFontArrays();                                                            /* 0x10073c30 */
    virtual CD3DTexture8PointerNode* CreateD3DTexture(int size) const;                              /* 0x10073b40 */
    virtual void ReleaseD3DTexture(CD3DTexture8PointerNode* node) const;                            /* 0x10073bf0 */
    virtual ~CFontManager();                                                                        /* 0x10073480 */

    HDC memoryDC;                       /* +0x04: a drawing context like the screen's */
    HDC screenDC;                       /* +0x08: the screen's */
    IDirect3DVertexBuffer8* vertexBuffer; /* +0x0C */
    IDirect3DIndexBuffer8* indexBuffer; /* +0x10 */
    mutable bool discard;               /* +0x14: throw the buffers' contents away at the next lock */
    mutable int nextIndex;              /* +0x18: where the next text's indices start in the buffer */
    IDirect3DDevice8* d3dDevice;        /* +0x1C */
    mutable CD3DTexture8PointerList textures; /* +0x20 */
    mutable CCachedFontList fonts;      /* +0x30 */
    ArrayClass2<ArrayClass2<EAvailableLogFonts> > logFontNumbers; /* +0x40: the entry for each language and style */
    ArrayClass2<SLogFontEntry> logFonts; /* +0x5C */
    ESupportedLanguages language;       /* +0x78: 1 Korean, 3 Japanese, 6 Chinese; 0, 2, 4, 5 and 7: the Arial fonts */

    void Release()                      /* the destructor's first half; the name is ours. The PPC client has the loop as a function of its own,
                                           DeleteAllCachedFonts; with that the destructor would get other bytes here */
    {
        ReleaseVertexBuffer();
        for (int i = 0; i < 28; i++) {
            CCachedFontNode* node = logFonts[i].fontNode;

            if (node != NULL)
                DeleteCachedFont(node);
        }
        DeleteObject(memoryDC);
        ReleaseDC(NULL, screenDC);
    }
    int GetStart() const { return nextIndex; }                                                      /* the names of these two and of UnlockVB are ours */
    void SetStart(int start) const { nextIndex = start; }
    void UnlockVB(int count) const      /* after LockVB: count numbers of corners were written; the name is ours */
    {
        if (vertexBuffer != NULL && indexBuffer != NULL) {
            SetStart(GetStart() + count);
            vertexBuffer->Unlock();
            indexBuffer->Unlock();
        }
    }
    IDirect3DVertexBuffer8* GetVertexBuffer() const { return vertexBuffer; }                        /* the names of these two are ours */
    IDirect3DIndexBuffer8* GetIndexBuffer() const { return indexBuffer; }
    CFontManager(IDirect3DDevice8* device);                                                         /* 0x100733b0 */
    int Init();                                                                                     /* 0x10073640; 0 when it worked */
    void SetDiscard(bool on) const;                                                                 /* 0x10073720 */
    int CreateVertexBuffer();                                                                       /* 0x10073740 */
    int ReleaseVertexBuffer();                                                                      /* 0x100737f0 */
    void LockVB(FONT_D3DTLVERTEX** corners, unsigned short** numbers);                              /* 0x10073820 */
    CCachedFontNode* CreateCachedFont(EAvailableLogFonts entry) const;                              /* 0x100738e0 */
    CCachedFont* GetCachedFont(EFontStyles style) const;                                            /* 0x10073a10 */
    void DeleteCachedFont(CCachedFontNode* node) const;                                             /* 0x10073ad0; the name is the PPC client's */
};

inline void CCachedFont::ClearCounts() const
{
    for (int i = 0; i < textureBuffers.GetCount(); i++) {
        STextureVertexBuffer* buffer = &textureBuffers[i];

        buffer->indexCount = 0;
        buffer->firstIndex = 0;
        buffer->indicesWritten = 0;
    }
}

inline void CCachedFont::Lock(int total) const
{
    if (fontManager->nextIndex + total > 0x1800)   /* the room of the index buffer: 1024 characters */
        fontManager->SetDiscard(true);
    indicesWritten = 0;
    fontManager->LockVB(&lockedVertices, &lockedIndices);
}

/* Functions without a copy of their own in the DLL: the compiler built them into their callers. */
inline void CCachedFont::CreateTexture(int size) const
{
    CD3DTexture8PointerNode* texture = NULL;

    texture = fontManager->CreateD3DTexture(size);
    if (texture != NULL) {
        int number = textures.GetCount();

        textures.AddElement(texture);
        textureAllocator.AddTexture(number, size, maxCharWidth, charHeight);
        textureBuffers.SetCount(textures.GetCount());
    }
}

inline void CCachedFont::DrawCharacter(wchar_t character) const
{
    wchar_t text[2];

    text[0] = character;
    text[1] = 0;
    GdiFlush();
    if (ExtTextOutW(characterDC, 0, 0, ETO_OPAQUE, NULL, text, 1, NULL) < 0)
        GetLastError();
}

struct _deferredCachedText {            /* text to draw later; the name is the PPC client's, as the next one's */
    EFontStyles style;                  /* +0x00 */
    CXStr text;                         /* +0x04 */
    CXRect place, clip;                 /* +0x08, +0x18 */
    unsigned long color;                /* +0x28 */
    unsigned short flags;               /* +0x2C */
    int start;                          /* +0x30 */
};

struct _deferredCachedNameTagText {     /* a name tag to draw later */
    EFontStyles style;                  /* +0x00 */
    CXStr text;                         /* +0x04 */
    CXRect place;                       /* +0x08 */
    unsigned long color;                /* +0x18 */
    float depth;                        /* +0x1C */
};

extern _deferredCachedText s_aDeferredCachedText[1000];   /* 0x10638128 */
extern _deferredCachedNameTagText s_aDeferredCachedNameTagText[200];   /* 0x10644c48 */
extern int s_iNumDeferredCachedText;            /* 0x10646548: how many texts wait */
extern int s_iNumDeferredCachedNameTagText;     /* 0x1064654c: how many name tags wait */
extern CFontManager* g_pFontManager;            /* 0x10646550; these five names are from the Mac symbols */

extern "C" void t3dAddDeferred2DItem(int type, int index);   /* 0x1006b7c0 */

/* The compiler writes these five array classes out only in the files of their own (0x10078b80 and on): their functions stand behind those of
   CCachedFont in the DLL, and the exception tables of Assure follow the order of the object files. */
#ifndef ARRAYCLASS2_WRITTEN_OUT_HERE
extern template class ArrayClass2<ArrayClass2<EAvailableLogFonts> >;
extern template class ArrayClass2<SLogFontEntry>;
extern template class ArrayClass2<ArrayClass2<bool> >;
extern template class ArrayClass2<SUnicodeCharLine>;
extern template class ArrayClass2<CCachedFontGlyphTextureStatus>;
#endif
#endif
