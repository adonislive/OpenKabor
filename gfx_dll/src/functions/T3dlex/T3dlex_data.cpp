// COMPILE_FLAGS: /O2
/* T3dlex's data; the section name gives each one its address, but for the pointer: a section name would be taken by its string too, so
   function_map\data_names.csv gives its address. */
#include <windows.h>

extern "C" char* t3dgpszSearchPathEnvVar = "WLDPATH";  /* 0x100f9320: the environment variable with the folders of include files;
                                                                  the pointer's name is the Mac client's */

#pragma bss_seg(".datz$10209a04")
extern "C" { char szFoundFile[MAX_PATH + 1]; }     /* 0x10209a04: the full name of the last include file found in them */
#pragma bss_seg()

/* unused: nothing in the DLL reads or writes the variables below; each fills the room between its neighbours */
#pragma bss_seg(".datz$10209b0c")
int g_0x10209b0c[9];            /* 0x10209b0c */
#pragma bss_seg()
