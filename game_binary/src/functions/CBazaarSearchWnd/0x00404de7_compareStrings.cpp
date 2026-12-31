
// 0x00404de7 compareStrings
// cdecl, 2 params — forwards to strcmp(first, second)
// The 16B after this are compareStringsReversed 0x00404df7, which SortItemList 0x0040581e passes to qsort.
// Folder: chosen by position (after CBankWnd's static-init chain, which closes CBankWnd's file, and before
// CBazaarSearchWnd's constructor 0x00404e21) and unsure: compareStrings is shared by four classes (CBazaarSearchWnd's
// SortItemList 0x0040581e and UpdatePlayerCombo 0x0040557d through qsort; CActionsWnd 0x00403213, CGroupWnd 0x0041f06e,
// CRaid 0x0049dd01 directly).

#include <string.h>  // strcmp (the real C runtime header)
extern "C" int __cdecl compareStrings(const char* first, const char* second)   // 0x00404de7
{
    return strcmp(first, second);  // 0x005c6940
}
