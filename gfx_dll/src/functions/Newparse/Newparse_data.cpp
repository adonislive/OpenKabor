// COMPILE_FLAGS: /O2
/* Newparse's data. The section name gives each zero-filled one its address; data_names.csv has the first of the others. */
#include <stdio.h>

#pragma bss_seg(".datz$102089c8")
extern "C" { int t3dgn_NumObseleteObjects; }  /* 0x102089c8: how many objects in an old form were read since the last s3dGetNumObsoleteObjects */
#pragma bss_seg(".datz$102089cc")
extern "C" { int s3dgn_PatchLighting; }  /* 0x102089cc: s3dParsePatchLighting's switch */
#pragma bss_seg(".datz$102089d0")
extern "C" { FILE* s3dg_LitPatchFile; }  /* 0x102089d0: and its file; nothing writes to it */
#pragma bss_seg()
/* unused: nothing in the DLL reads or writes the variables below; each fills the room between its neighbours */
#pragma bss_seg(".datz$102089d4")
char g_0x102089d4[4108];           /* 0x102089d4; the scanner's variables follow */
#pragma bss_seg()

char szMsgFNF[36] = "cannot connectopen world file: %s";    /* 0x100db5d8: between the texts of t3dParseReadWorld */
