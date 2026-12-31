// CTextureFont.h -- class header (the folder functions/CTextureFont/ defines its members
// on this class since the cosmetic pass). Name: the Mac has `vtable for CTextureFont` / typeinfo and a virtual ~CTextureFont, and
// CXWndManager::AddFont(CTextureFont*) / SetSystemFont(CTextureFont*); eqgame's CDisplay::InitNewUI 0x004a5866 passes each
// object of the class whose vtable is 0x005e4c40 ({vptr, int +4 = the font index}) straight to AddFont 0x005a0e10, and that
// class's dtor 0x005a4860 sits in CTextureFont's address block (GetHeight 0x005a4930, GetTextExtent 0x005a48b0, ...).
// Members const as Mac's / MMOBUGS's. The vtable has 1 slot: the scalar deleting dtor 0x0041953a. The ctor is inline in its users (InitNewUI 0x004a5866;
// CCursorAttachment 0x00418840 and CInvSlotWnd 0x005a75e0 still build the object on local stand-ins with the vtable as a literal constant).
// `class`, as CXWndManager.h forward-declares it (?AddFont@CXWndManager@@QAEHPAVCTextureFont@@@Z).
#ifndef CTEXTUREFONT_H
#define CTEXTUREFONT_H

class CXStr;
struct CXRect;
struct CXStr_wtw;   // FillIndexArray's look-alike CXStr (defined in 0x005a4b00): its inline dtor is the producer of the binary's ~CXStr copy at 0x00402247 (a link fact)
template <class T> class ArrayClass2;

class CTextureFont {   // vtable 0x005e4c40 (1 slot)
public:
    CTextureFont(int index) : FontId(index) {}     // inline (the field, then the vtable -- as InitNewUI's 7 fonts)
    virtual ~CTextureFont();   // 0x005a4860; slot 0 = the scalar deleting dtor 0x0041953a
    int GetWidth(unsigned short charCode) const;   // 0x005a4870 (Mac, MMOBUGS; our earlier name: getCachedFontWidth): the font DLL's cached width of charCode
    int GetTextExtent(CXStr text) const;   // 0x005a48b0 (the font DLL's width of text)
    int DrawWrappedText(CXStr text, int x, int y, int maxWidth, CXRect clipRect, unsigned long color, unsigned short flag, int alpha) const;   // 0x005a4970 (the other DrawWrappedText 0x005a4a30 in x, y .. x + maxWidth, clipRect.bottom)
    int DrawWrappedText(CXStr text, CXRect textRect, CXRect clipRect, unsigned long color, unsigned short flags, int alpha) const;   // 0x005a4a30 (Mac, MMOBUGS, Zeal; our earlier name: DrawFormattedText): the font DLL draws text in textRect, clipped
    CXStr GetName() const;     // 0x005a4940 (Mac, MMOBUGS; our earlier name: GetFontName): the font DLL's name for FontId
    int GetKerning(unsigned short charCode, unsigned short unused) const;   // 0x005a4890 (MMOBUGS; our earlier name: GetCharacterWidth): the font DLL's kerning; the second argument is not read
    int FillIndexArray(CXStr_wtw text, int maxWidth, ArrayClass2<int>& lineStarts, int initialLineWidth, int* finalLineWidth) const;   // 0x005a4b00 (Mac; our earlier name: WrapTextToWidth): the line starts of text wrapped at maxWidth; the look-alike CXStr on purpose, above)
    int GetHeight() const;     // 0x005a4930 (the font DLL's height for FontId)
    int FontId;                // +0x04 the font index: InitNewUI passes it; the methods pass it to the font DLL (0x00435xxx)
};

#endif // CTEXTUREFONT_H
