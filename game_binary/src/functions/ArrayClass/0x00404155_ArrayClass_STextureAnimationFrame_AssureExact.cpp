// 0x00404155 ArrayClass<STextureAnimationFrame>::AssureExact (Mac has ArrayClass<T>::AssureExact(int), ArrayClass<SListWndLine>'s 0x0057d260;
// our earlier names: Container::reallocateArray, then Assure). When n is above the count (or there is no array), it reallocates for
// exactly n frames and copies the old ones over; its Assure 0x005965d0 grows to n * 2 + 8 when n passes the allocated count.
#include "CXStr.h"   // first (CXStr checklist item 15)
#include "CTextureAnimation.h"   // STextureAnimationFrame; ArrayClass.h declares AssureExact

// Left on purpose: TextureCell is STextureAnimationFrame (CTextureAnimation.h, 0x30 bytes) under the names its
// out-of-line members are linked by -- ??1TextureCell 0x004043e4, ??_ETextureCell 0x0040424b (compiler_generated.txt). Its default
// ctor is STextureAnimationFrame::STextureAnimationFrame 0x004042d6; CTextureAnimation.h's class declares no dtor.
struct TextureCell {   // the 0x30-byte element: ctor 0x004042d6, dtor 0x004043e4
    char pad[0x30];
    TextureCell();   // no body here: dedefine.txt's rename line points new TextureCell[n]'s reference at STextureAnimationFrame::STextureAnimationFrame 0x004042d6
    ~TextureCell();
};

// The new elements are made as TextureCell (see the note above TextureCell).
template<> void ArrayClass<STextureAnimationFrame>::AssureExact(int n)   // 0x00404155
{
    if (n != 0 && (n > this->count || this->data == 0)) {
        STextureAnimationFrame* newArr = (STextureAnimationFrame*)new TextureCell[n];   // 0x004042d6 / 0x004043e4
        if (newArr != 0) {
            if (this->data != 0) {
                for (int i = 0; i < this->count; i++) {
                    newArr[i] = this->data[i];   // 0x00404347 STextureAnimationFrame::operator=
                }
            }
            if (this->data != 0) {
                delete[] (TextureCell*)this->data;
            }
            this->alloc = n;
            this->data = newArr;
        } else {
            if (this->data != 0) {
                delete[] (TextureCell*)this->data;
            }
            this->flag = 0;
            this->data = 0;
            this->alloc = 0;
        }
    }
}
