
// 0x0049cb32 ChannelServerApi_SortBuddyList
// MMOBUGS's list (EQClasses.cpp:3050) names it as our code does; ours was SortChannelItems (the file said
// ChannelManager_SortChannelItems, on a class we don't have).
#include <stdlib.h>  // qsort (the real C runtime header)
#include "ChannelServerApi.h"
int __cdecl CompareItemsForSort(int* a, int* b);   // definer's C++ declaration; 0x0049cad3 CompareItemsForSort
// 0x0049cb32
void ChannelServerApi::SortBuddyList() { qsort(mBuddyList, mBuddyCount, 4, (int (__cdecl*)(const void*, const void*))CompareItemsForSort); }  // 0x0049cad3; 0x005c6a4b; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
