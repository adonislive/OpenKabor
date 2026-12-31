extern "C" unsigned char g_0x00799774[];   // container of the data around 0x00799774
#include <stdio.h>  // fclose, fopen, fseek, fwrite (the real C runtime header)
#include <string.h>  // strcat, strcpy (the real C runtime header)
#include "EQMisc.h"   // in_game

// 0x00536b25 CEverQuest::saveOptions2
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 debug print -- own pick-any copy


#pragma optimize("y", off)
#include "CEverQuest.h"
extern "C" char strings_EqOptions1[];   // 0x00612978 (the block; uses below at offsets into it)
void CEverQuest::saveOptions2()   // 0x00536b25
{
    if g_LeaveWorld return;   // 0x00799777
    if (!in_game) return;
    if g_ZoneServer return;   // 0x00799776
    char path[128];
    strcpy(path, strings_EqOptions1 + 52);  // 0x005c63c0; 0x006129ac
    strcat(path, ".opt");  // 0x005c63d0; 0x00612970
    int fp = ((int)fopen(path, "wb"));  // 0x005c7486; 0x005fd16c
    if (!fp) {
        EQTRACE(strings_EqOptions1 + 12);   // 0x00402314; 0x00612984
        return;
    }
    fseek((FILE *)(fp), (long)(0), 0);  // 0x005c7b34
    fwrite(&g_filter_pcspells, (size_t)(0x34), (size_t)(1), (FILE *)(fp));  // 0x005c7499; eqOptions2.opt holds the 13 option ints from g_filter_pcspells (0x00799654) to 0x00799687 as one block
    fclose((FILE *)(fp));  // 0x005c72c1
}
#pragma optimize("y", on)
