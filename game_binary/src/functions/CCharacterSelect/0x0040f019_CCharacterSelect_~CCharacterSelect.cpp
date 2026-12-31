#include "CCharacterSelect.h"
#include "CExploreModeWnd.h"
// 0x0040f019 CCharacterSelect::~CCharacterSelect
// SEH destructor, this=EDI, vtable set + child->virt1(1) + base dtor

// 0x0040f019
CCharacterSelect::~CCharacterSelect() {  // CCharacterSelect on the header; the compiler stores ??_7CCharacterSelect@@6B@ itself
    if (ExploreModeWnd) {  // +0x16C
        delete ExploreModeWnd;
        ExploreModeWnd = 0;
    }
}
