// 0x005c1c60 CPageWnd::~CPageWnd (Mac, MMOBUGS EQClasses.h:3055): destroys TabText (+0x134), then the CSidlScreenWnd part
// (~CSidlScreenWnd 0x0056e680)
// Left on purpose (tested): eqgame's ~CPageWnd is the compiler-made dtor -- the real class's implicit dtor is exactly
// this code, while a declared one stores the vptr. So this file keeps the novtable local copy below: it is the only definer of
// ??1CPageWnd@@UAE@XZ, which the ctor 0x005c1ae0's object calls (checked).


#pragma optimize("t", on)

#include "CXStr.h"

class CSidlScreenWnd {   // definer's declaration (??1CSidlScreenWnd@@UAE@XZ, 0x0056e680)
public:
    virtual ~CSidlScreenWnd();
};
struct __declspec(novtable) CPageWnd : CSidlScreenWnd {   // the real CSidlScreenWnd view as the base (its dtor 0x0056e680, which the original's unwind calls directly); novtable: the original's dtor stores no vptr
    char pad[0x134 - 4];
    CXStr TabText;  // +0x134 (CPageWnd.h's name)
    ~CPageWnd();
};

CPageWnd::~CPageWnd() {}   // 0x005c1c60
