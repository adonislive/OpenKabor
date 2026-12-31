// COMPILE_FLAGS: /O2
/* T3ddevi.cpp's data; T3ddevi.h says what each is. The section name gives each zero-filled one its address; data_names.csv has the first of
   the others. Names as in the Mac client's symbols. */
#include "T3ddevi.h"

int g_iDesiredDepthBits = -1;           /* 0x100f891c */
#pragma bss_seg(".datz$10638010")
T3DDeviceInfo g_aDeviceInfo[16];        /* 0x10638010 */
#pragma bss_seg(".datz$10638100")
T3DDeviceEntry* device_table;           /* 0x10638100 */
#pragma bss_seg(".datz$10638104")
int g_bUseSVP;                          /* 0x10638104 */
#pragma bss_seg(".datz$10638108")
bool s_bAllowATISVPChange;              /* 0x10638108 */
#pragma bss_seg(".datz$1063810c")
int g_bSoftwareTnL;                     /* 0x1063810c */
#pragma bss_seg(".datz$10638110")
int g_bDoProperTinting;                 /* 0x10638110 */
#pragma bss_seg(".datz$1063811c")
int g_bUseD3DCompressedTextures;        /* 0x1063811c */
#pragma bss_seg(".datz$10638124")
int device_count;                       /* 0x10638124 */
#pragma bss_seg()

/* no code of the DLL uses these: ten sizes of the screen and their bits in T3DDeviceEntry.resolutions, as t3dEnumDevices 0x1006f580 sets
   them (it has 2048 x 1526 for the seventh). The names are ours */
int resolutionWidths[10] = { 640, 800, 1024, 1280, 1600, 1920, 2048, 1152, 1280, 1600 };   /* 0x100f8920 */
int resolutionHeights[10] = { 480, 600, 768, 1024, 1200, 1440, 1536, 864, 720, 900 };       /* 0x100f8948 */
int resolutionBits[10] = { 0x01, 0x02, 0x04, 0x08, 0x10, 0x40, 0x80, 0x20, 0x100, 0x200 };   /* 0x100f8970 */

/* unused: nothing in the DLL reads or writes the variables below; each fills the room between its neighbours. No
   name among the Mac client's symbols fits this one, so it keeps its address for a name */
#pragma bss_seg(".datz$10638114")
int g_0x10638114[2];               /* 0x10638114 */
#pragma bss_seg()
