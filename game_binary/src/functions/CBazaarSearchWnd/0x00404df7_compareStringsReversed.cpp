
// 0x00404df7 compareStringsReversed
// cdecl, 2 params - forwards to strcmp(second, first) reversed
// Folder: chosen by position (between CBankWnd's static-init chain and CBazaarSearchWnd's constructor 0x00404e21) and
// unsure; its one caller is CBazaarSearchWnd::SortItemList 0x0040581e (qsort).


#include <string.h>  // strcmp (the real C runtime header)
extern "C" int __cdecl compareStringsReversed(const char* first, const char* second)   // 0x00404df7
{
    return strcmp(second, first);  // 0x005c6940
}
