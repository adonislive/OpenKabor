// COMPILE_FLAGS: /O1 /EHa
// Left on purpose (tested): this file keeps the novtable local copy of CHelpWnd below instead of CHelpWnd.h.
// With the real class the destructor stores the vptr and runs the CXStr member's destructor (one more EH state), and the
// code changes; eqgame's ~CHelpWnd frees the string in its body and stores no vptr (the same form as ~CPageWnd 0x005c1c60).

#include "CXStr.h"
struct CXStrRep_232 {
    int data;
    CXStrRep_232() : data(0) {}
    // no destructor: orig EH has one state (the base); the member is freed in ~CHelpWnd's body (0x0041f689)
};

class CSidlScreenWnd {   // definer's declaration (??1CSidlScreenWnd@@UAE@XZ, 0x0056e680)
public:
    virtual ~CSidlScreenWnd();
};

struct __declspec(novtable) CHelpWnd : CSidlScreenWnd {   // the real class name (was g_0x0041f689)   // (placement): the real base (the file's view), novtable = no vptr store in this dtor as the original's, so the unwind calls ~CSidlScreenWnd 0x0056e680 directly
    char pad_base[0x144 - 4];   // the old base's bytes after the vptr
    CXStrRep_232 rep;
    ~CHelpWnd();
};

// 0x0041f689
CHelpWnd::~CHelpWnd()
{
    if (rep.data) {
        ((CXStr*)&rep)->FreeRep(rep.data); // 0x00575dc0
    }
    rep.data = 0;
}
