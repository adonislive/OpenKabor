// 0x005889b0 CStmlWnd::LoadPage (Mac LoadPage(CXStr, ESTMLTargetValue, bool)): reads the file named text (skipping a UTF-8 byte-order mark)
// and shows it with a type 0 link record naming the file: in this window (target 0) or in a new CStmlWnd 0x00580dd0 (target 1, shown),
// added to the history unless noHistory is set (SetSTMLText 0x00588e50)

#include <stdio.h>  // ftell, fseek, fread, fopen (the real C runtime header)

extern "C" {
    typedef struct FILE_lp { int dummy; } FILE_lp;
}

// C++ linkage on purpose: an extern "C" callee counts as not throwing, so it would not be a throw point.
namespace nsp { int __cdecl fclose(FILE_lp* f); }   // 0x005c72c1; kept only as the throw point in PageData_lp(), a call the compiler drops, so the object references no such name (the real fclose call below is _fclose)


#include "CXStr.h"

#include "CXWnd.h"
#include "CStmlWnd.h"
#pragma optimize("t", on)


// Source shape: PageData_lp's text sits in a middle base class (PdBase_lp, then text, then fC), and a never-taken fclose call (0x005c72c1; C++
// linkage, so a throw point) runs in its construction; that gives text its own unwind entry without a state write, as eqgame has it.
struct PdBase_lp {
    int f0;
    int f4;
    PdBase_lp() : f4(-1) {}
};

struct PageData_lp : PdBase_lp {
    CXStr text;
    int fC;
    PageData_lp() {
        if (f4 == 0) nsp::fclose(0);   // 0x005c72c1
    }
};


void CStmlWnd::LoadPage(CXStr text, ESTMLTargetValue target, bool noHistory)   // 0x005889b0
{
    FILE_lp* fh = ((FILE_lp*)fopen((char*)text, "rb"));  // 0x005c7486; 0x005fd168
    if (fh) {
        fseek((FILE *)(fh), (long)(0), 2);  // 0x005c7b34
        unsigned int sz = ((unsigned int)ftell((FILE *)(fh)));  // 0x005c911d
        fseek((FILE *)(fh), (long)(0), 0);  // 0x005c7b34
        char bom[3];
        fread(bom, 1, 3, (FILE *)(fh));  // 0x005c733e
        if (bom[0] == (char)0xef && bom[1] == (char)0xbb && bom[2] == (char)0xbf) {
            sz -= 3;
        } else {
            fseek((FILE *)(fh), (long)(0), 0);  // 0x005c7b34
        }
        char* buf = (char*)::operator new(sz + 1);  // 0x005c675d
        CXStr fileContent;
        unsigned int r = fread(buf, 1, sz, (FILE *)(fh));  // 0x005c733e
        if (r == sz) {
            buf[sz] = 0;
            fileContent = buf;
        }
        ::operator delete(buf);  // 0x005c63b3

        fclose((FILE*)fh);  // 0x005c72c1

        {
        PageData_lp pd;
        pd.fC = 0;
        pd.f0 = 0;
        pd.text = text;

        if (target == 0) {
            SetSTMLText(fileContent, noHistory == 0, (SLinkInfo*)&pd); // 0x00588e50
        } else if (target == 1) {
    CStmlWnd* w = new CStmlWnd((CXWnd*)this, 0, CXRect(100, 100, 300, 300));   // 0x00580dd0 (the header class CStmlWnd and its ctor, masked-bytes work: was the local stub CStmlWnd_st; before that was new CStmlWnd_lp(this, 0, CXRect_lp(..)))
            w->SetSTMLText(fileContent, noHistory == 0, (SLinkInfo*)&pd); // 0x00588e50
            w->WindowStyleFlags = 0x24f;
            w->Show(1, 1); // 0x00572310
        }
        }
    }
}
