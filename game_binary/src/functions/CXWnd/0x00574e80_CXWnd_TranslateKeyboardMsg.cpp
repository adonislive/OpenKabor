// 0x00574e80 CXWnd::TranslateKeyboardMsg (Mac TranslateKeyboardMsg(unsigned int, unsigned int, bool, bool&); vtable slot 25): returns 0.
// Source shape: it builds and drops a local ArrayClass2<int>-shaped bit array (BitArray_CV). The constructor's page loop and
// the destructor's operator delete 0x005c63b3 stay in the original's code; the member stores drop out.
#pragma optimize("t", on)

struct BitArray_CV {
    int PageSize, PageMask, PageShift;   // ArrayClass2<int> (ArrayClass2.h's fields)
    int** Pages;
    int Count, PageCount;
    char Valid;
    BitArray_CV() {
        int zero = 0;
        PageSize = 1;
        PageShift = zero;
        do {
            PageSize <<= 1;
            PageShift++;
        } while (PageSize < 0x20);
        PageMask = PageSize - 1;
        Pages = 0;
        Count = zero;
        PageCount = zero;
        Valid = 1;
    }
    ~BitArray_CV() { operator delete(Pages); }
};

#include "CXWnd.h"
// 0x00574e80
int CXWnd::TranslateKeyboardMsg(unsigned int msg, unsigned int flags, bool down, bool& handled) {   // CXWnd vtable 0x005eaa94 slot 25 (0x00574e80)
    BitArray_CV ba;
    return 0;
}
