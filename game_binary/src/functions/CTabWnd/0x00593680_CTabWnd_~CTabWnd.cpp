#include "CXWnd.h"   // the real base: ~CXWnd 0x005711e0
#pragma optimize("gt", on)
#include "ArrayClass.h"
#include "CTabWnd.h"

// 0x00593680 CTabWnd::~CTabWnd (Mac, MMOBUGS ~CTabWnd()): takes the pages out of Pages one by one (each removal moves the rest
// down); then Pages' own destructor frees the array and ~CXWnd 0x005711e0 runs
CTabWnd::~CTabWnd()   // 0x00593680
{
    // the pages leave the array one by one (each removal shifts the rest down), then Pages' own dtor frees it
    if (Pages.count <= 0) goto skip_loop;
    do {
        int* pc = &Pages.count;   // read through its own pointer: eqgame reloads the count here
        int c = *pc;
        if (c > 0 && Pages.data != 0) {
            int i = 0;
            if (i < c - 1) {
                do {
                    CPageWnd** p = Pages.data;
                    i++;
                    p[i - 1] = p[i];
                } while (i < Pages.count - 1);
            }
            Pages.count--;
        }
    } while (Pages.count > 0);
skip_loop:
    ;
}
