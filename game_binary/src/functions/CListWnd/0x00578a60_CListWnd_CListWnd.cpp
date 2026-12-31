// Left on purpose: this file's view of CUITextureInfo.h (the same layout and members) with the dtor written
// explicitly, so its copy is made here in the default state = the binary's 0x004043e4 (the header's implicit one is made at first use,
// under "t": 27 B); the header itself stays as it is -- an explicit dtor there moves CTrackingWnd 0x00437f45
#include "CXStr.h"
#include "CXRect.h"
#define CUITEXTUREINFO_H
// Left on purpose: CUITextureInfo -- see the note at the top of this file (its dtor explicit here: the binary's 0x004043e4).
class CUITextureInfo {
public:
    unsigned char Valid;      // +0x00  the real ctors set 1 (the owners' default 0); both Tile overloads and CUITexturePiece's draw return 0 while it is 0
    CXStr Name;               // +0x04  the texture file's name (GetName 0x00419c35; the loader looks it up by it)
    int   Width;              // +0x08  the texture's width: Tile divides the rect width by it
    int   Height;             // +0x0C  the texture's height
    int   TextureSlot;        // +0x10  -1 until CreateTexture 0x004196a0 stores the loader's table index
    CUITextureInfo() {}                                                      // inline (its owners set the fields)
    ~CUITextureInfo() {}                                                     // explicit: its copy is made here, in the default state = the binary's 0x004043e4
    CUITextureInfo(CXStr name, int size);                                    // 0x00402285
    int Tile(CXRect rect, unsigned long color1, unsigned long color2) const;   // 0x005a9170
    int Tile(CXRect rect, unsigned long* top, unsigned long* bottom) const;    // 0x005a91e0
};   // 0x14 bytes
// 0x00578a60 CListWnd::CListWnd (MMOBUGS, Mac CListWnd(CXWnd*, unsigned int, CXRect)): the CXWnd base, the line and column arrays,
// the background texture and tint, its runtime type appended, the font-based heights, and the two separator animations
#pragma optimize("t", on)

extern "C" char g_0x0062ffe0;   // EmptyStringValue







struct HashTable_0x00580b70 { void Destroy(); };   // definer's declaration (?Destroy@HashTable_0x00580b70@@QAEXXZ, 0x00580b70; produced by 0x00590ce0, compiler_generated.txt)

struct HashTable {   // CXWnd's ArrayClass2<int> RuntimeTypes (ArrayClass2.h's field names), grown by this file's inline Assure (see the note at its use)
    int    PageSize;    // 0x00 (0xac)
    int    PageMask;    // 0x04 (0xb0)
    int    PageShift;   // 0x08 (0xb4)
    int**  Pages;       // 0x0c (0xb8)
    int    Count;       // 0x10 (0xbc)
    int    PageCount;   // 0x14 (0xc0)
    char   Valid;       // 0x18 (0xc4)

    int*  getValueByIndex(int index);      // 0x00591cd0

    void Assure(int idx, int n) {
        {
                        if (Valid != 0 && n > 0) {
                int newSize = ((n - 1) >> PageShift) + 1;
                int* ns = &newSize;
                if (*ns > PageCount) {
                    int** newPages = (int**)::operator new(*ns * 4);  // 0x005c675d
                    if (newPages == 0) {
                        Valid = 0;
                    } else {
                        int pageIndex = 0;
                        if (PageCount > 0) {
                            do {
                                pageIndex = pageIndex + 1;
                                newPages[pageIndex - 1] = Pages[pageIndex - 1];
                            } while (pageIndex < PageCount);
                        }
                        int pageCount = PageCount;
                        if (pageCount < *ns) {
                            int** pp = newPages + pageCount;
                            while (pageCount < *ns) {
                                int* newPage = (int*)::operator new(PageSize * 4);  // 0x005c675d
                                *pp = newPage;
                                if (newPage == 0) { Valid = 0; break; }
                                pageCount++;
                                pp++;
                            }
                        }
                        if (Valid != 0) {
                            ::operator delete(Pages);  // 0x005c63b3
                            Pages = newPages;
                            PageCount = *ns;
                        }
                    }
                }
                if (Valid == 0)
                    ((HashTable_0x00580b70*)this)->Destroy();   // 0x00580b70 (was cleanup(), ?cleanup@HashTable@@QAEXXZ -- defined by no file)
            }
                        if (Valid != 0) {
                Count = idx + 1;
            }
            if (Valid != 0) {
                int* value = getValueByIndex(idx);
                *value = 1;
            }
        }
    }

};

#include "CTextureFont.h"


#include "CListWnd.h"

// Left on purpose: local copies of SListWndLine.h and SListWndColumn.h with their field names: this copy declares ~SListWndLine (0x00579760) and ~SListWndColumn (0x005841e0) out of line, so the member arrays' destruction calls them;
// the files that build, copy or destroy lines and columns differ in which of their compiler-generated members they emit or only declare (compiler_generated.txt 0x00579760 / 0x00589440 / 0x005841e0, dedefine.txt rows 63-64, 129-131), which SListWndLine.h / SListWndColumn.h (no ctor, dtor or copy declared) cannot express per file.
class SListWndCell;
struct SListWndLine {   // SListWndLine.h's fields
    ArrayClass<SListWndCell> Cells;   // +0x00
    unsigned int  Data;               // +0x10
    int           Height;             // +0x14
    unsigned char Selected;           // +0x18
    unsigned char Enabled;            // +0x19
    char          pad1A[2];           // +0x1A
    ~SListWndLine();
};
struct SListWndColumn {   // SListWndColumn.h's fields
    int   Width;          // +0x00
    int   MinWidth;       // +0x04
    CXStr Text;           // +0x08
    int   Unknown0C;      // +0x0C
    int   Flags;          // +0x10
    int   Unknown14;      // +0x14
    int   HeaderTexture;  // +0x18
    int   SortTexture;    // +0x1C
    int   Unknown20;      // +0x20
    ~SListWndColumn();
};


#include "CSidlManager.h"
// 0x00578a60
CListWnd::CListWnd(CXWnd* parent, unsigned int id, CXRect rect)   // 0x00578a60
    : CXWnd(parent, id, rect), Lines(), Columns(), BackgroundTexture(CXStr(&g_0x0062ffe0), 0), BackgroundTint(-1)   // 0x00570e20
{
    HashTable* ht = (HashTable*)&RuntimeTypes;   // CXWnd's array at +0xAC grown through this file's HashTable on purpose: its inline Assure is ArrayClass2<int>'s grow, which eqgame inlines in this ctor (ArrayClass2.h's Assure is the out-of-line 0x005706f0 that CSidlScreenWnd::Init 0x0056e380 calls)

    int count = ht->Count;
    if (count >= 0) {
        ht->Assure(count, count + 1);
    }

    CurSel = -1;
    CurCol = -1;
    PressedLine = -1;
    SortColumn = -1;
    SortAscending = 1;
    Unknown128 = 0;
    OwnerDraw = 0;
    RecalcHeights = 0;
    ColumnsSizable = 0;
    HeaderHeight = FontPointer->GetHeight() + 4;
    TextColor = -1;
    HighlightColor = 0xffffff00;
    SelectedColor = 0xffff0000;
    HeaderTextColor = -1;
    DraggingSeparator = -1;
    HoverSeparator = -1;
    WindowStyleFlags |= 0x400;
    FirstVisibleLine = 0;
    FixedHeight = 1;
    LineHeight = FontPointer->GetHeight();
    EditWnd = 0;
    SeparatorTexture = g_pSidlManager->FindAnimation(CXStr("A_DividerMiddle"));   // 0x00809dbc; 0x0062a990
    ColumnSeparatorTexture = g_pSidlManager->FindAnimation(CXStr("A_DividerVertical"));   // 0x00809dbc; 0x0062a97c
}

















