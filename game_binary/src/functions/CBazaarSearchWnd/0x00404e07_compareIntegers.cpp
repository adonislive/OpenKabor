// 0x00404e07 compareIntegers
// Folder: chosen by position (between CBankWnd's static-init chain and CBazaarSearchWnd's constructor 0x00404e21) and
// unsure; its one caller is CBazaarSearchWnd::SortItemList 0x0040581e (qsort).
extern "C" int __cdecl compareIntegers(int* a, int* b) {   // 0x00404e07
    return *a - *b;
}
