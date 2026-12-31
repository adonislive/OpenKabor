
// 0x004a7d09 GetWorldFilePath
// MMOBUGS names it at this address (eqgame.h:333, CDisplay__GetWorldFilePath; its list, EQClasses.cpp:3454, has
// GetWorldFilePath(char*, char const*), a CDisplay member); Mac's and PPC's strings have no name for it. Ours was
// BuildFullPath, and the file name and the label said t3dFastFileInit, the t3d pointer 0x007f9988's name. It puts the
// current directory and the file name together in the buffer.
#include <string.h>  // strcat, strlen (the real C runtime header)
extern "C" char * __cdecl _getdcwd(int, char *, int);  // 0x005c8fa5 __getdcwd (the library_names.h prototype)
extern "C" int __cdecl _getdrive(void);  // 0x005c90da __getdrive (the library_names.h prototype)
extern "C" char g_0x005fcf10;

// Left on purpose (measured): a CDisplay member in eqgame (LoadWorldFile, LoadBMPFile and StartWorldDisplay pass this in
// ECX), kept a free stdcall function: declared as a member in CDisplay.h it changes EQ_CharCreateS::EQ_CharCreateS 0x0043fdd4.
char __stdcall GetWorldFilePath(char* buffer, const char* filename)   // 0x004a7d09
{
    if (buffer && filename && _getdcwd(_getdrive(), buffer, 0x200)) {  // 0x005c8fa5, 0x005c90da (was g_0x005c8fa5(g_0x005c90da(buffer, 0x200)))
        int len = strlen(buffer);  // 0x005c69d0
        if (buffer[len - 1] != '\\')
            strcat(buffer, (const char*)&g_0x005fcf10);  // 0x005c63d0
        strcat(buffer, filename);  // 0x005c63d0
        return 1;
    }
    return 0;
}
