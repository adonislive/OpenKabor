#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dFastFileInit
extern "C" int g_0x0063d3c0;
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

typedef int (__cdecl *StrcpyFn_lbf)(char*, char*);
typedef int (__cdecl *FileOpenFn_lbf)(char*, int);
char __stdcall GetWorldFilePath(char* fileData, const char* filePath);   // the definer's declaration (?GetWorldFilePath@@YGDPADPBD@Z, 0x004a7d09)



// 0x004a8256 CDisplay_LoadBMPFile
#pragma optimize("y", off)
// 0x004a8256
char CDisplay::LoadBMPFile()
{
    char fileData[256];
    char filePath[256];

    ((StrcpyFn_lbf)(int)strcpy)(filePath, "bmpwad.s3d");  // 0x005c63c0; cast kept on purpose (measured): without it the expression is not a function (C2064); 0x006047b0
    // Left on purpose (measured): 0x004a7d09 (MMOBUGS's CDisplay::GetWorldFilePath) is a CDisplay member in eqgame -- its callers pass this in ECX -- but declared as one in CDisplay.h it changes EQ_CharCreateS::EQ_CharCreateS 0x0043fdd4 (still 0xD11 bytes, other registers), so it stays a free stdcall function of that name and this file calls it through the union below, with this in ECX.
    union { char (__stdcall* f)(char*, const char*); void (CDisplay::*m)(char*, char*); } u;   // 0x004a7d09: the definer's stdcall free function, called with this in ECX as before
    u.f = &::GetWorldFilePath;   // 0x004a7d09
    (this->*u.m)(fileData, filePath);   // 0x004a7d09
    FileOpenFn_lbf fileOpen = t3dFastFileInit;   // 0x007f9988
    int flag = 0x14;
    BmpWad[0] = fileOpen(fileData, flag);
    if (BmpWad[0] == 0) goto fail;

    ((StrcpyFn_lbf)(int)strcpy)(filePath, "bmpwad2.s3d");  // 0x005c63c0; cast kept on purpose (measured): without it the expression is not a function (C2064); 0x006047a4
    (this->*u.m)(fileData, filePath);   // 0x004a7d09
    BmpWad[1] = fileOpen(fileData, flag);
    if (BmpWad[1] == 0) goto fail;

    ((StrcpyFn_lbf)(int)strcpy)(filePath, "bmpwad3.s3d");  // 0x005c63c0; cast kept on purpose (measured): without it the expression is not a function (C2064); 0x0060476c
    (this->*u.m)(fileData, filePath);   // 0x004a7d09
    BmpWad[2] = fileOpen(fileData, flag);

    ((StrcpyFn_lbf)(int)strcpy)(filePath, "bmpwad4.s3d");  // 0x005c63c0; cast kept on purpose (measured): without it the expression is not a function (C2064); 0x00604760
    (this->*u.m)(fileData, filePath);   // 0x004a7d09
    BmpWad[3] = fileOpen(fileData, flag);

    ((StrcpyFn_lbf)(int)strcpy)(filePath, "bmpwad5.s3d");  // 0x005c63c0; cast kept on purpose (measured): without it the expression is not a function (C2064); 0x00604754
    (this->*u.m)(fileData, filePath);   // 0x004a7d09
    BmpWad[4] = fileOpen(fileData, flag);

    ((StrcpyFn_lbf)(int)strcpy)(filePath, "bmpwad6.s3d");  // 0x005c63c0; cast kept on purpose (measured): without it the expression is not a function (C2064); 0x00604748
    (this->*u.m)(fileData, filePath);   // 0x004a7d09
    BmpWad[5] = fileOpen(fileData, flag);

    ((StrcpyFn_lbf)(int)strcpy)(filePath, "bmpwad7.s3d");  // 0x005c63c0; cast kept on purpose (measured): without it the expression is not a function (C2064); 0x0060473c
    (this->*u.m)(fileData, filePath);   // 0x004a7d09
    BmpWad[6] = fileOpen(fileData, flag);

    ((StrcpyFn_lbf)(int)strcpy)(filePath, "bmpwad8.s3d");  // 0x005c63c0; cast kept on purpose (measured): without it the expression is not a function (C2064); 0x00604730
    (this->*u.m)(fileData, filePath);   // 0x004a7d09
    BmpWad[7] = fileOpen(fileData, flag);

    sprintf(filePath, "%sbmpwadui.s3d", (char*)&g_0x0063d3c0);  // 0x005c5f6c; 0x00604720
    (this->*u.m)(fileData, filePath);   // 0x004a7d09
    BmpWadUi = fileOpen(fileData, flag);

    return 1;

fail:
    fdebug("I Can't Open the World BMP (WAD) File %s.\n", fileData);   // 0x00564b10; 0x00604778
    return 0;
}
#pragma optimize("y", on)
