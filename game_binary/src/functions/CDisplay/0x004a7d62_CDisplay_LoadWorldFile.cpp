// 0x004a7d62 CDisplay_LoadWorldFile
#include <stdio.h>  // fclose, fopen, sprintf (the real C runtime header)
#include <string.h>  // strcat, strstr, _strnicmp, strcpy, strlen (the real C runtime header)
#include "CDisplay.h"
extern "C" __declspec(dllimport) void __stdcall Sleep(int);   // 0x005e315c Sleep
extern "C" char g_0x007f9984[];   // 0x007f9984
extern int g_0x007f9a9c;   // 0x007f9a9c
extern "C" char strings_LoadWorldPoint1[];   // 0x006046dc
extern "C" char strings_LoadWorldEnd[];   // 0x00604534
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

char __stdcall GetWorldFilePath(char* fileData, const char* filePath);   // the definer's declaration (?GetWorldFilePath@@YGDPADPBD@Z, 0x004a7d09)



typedef int  (*FnRead)(unsigned int*, int);
extern "C" FnRead g_0x007f9988;   // 0x007f9988
typedef int  (*FnInit)(char*, int, int, int, unsigned char);
typedef void (__stdcall *FnSleep)(unsigned int);

// 0x004a7d62
unsigned char CDisplay::LoadWorldFile(char* s3dFilePath, char* wldFilePath,
                                         unsigned char unused1, unsigned char unused2,
                                         char useDefaultWorld)
{
    unsigned char rv = 1;
    unsigned int fileHandleBuffer[128];
    char checkFilePath[256];
    char originalFilePath[512];

    // ---- collapse s3d suffix ----
    char* p = strstr(s3dFilePath, "arena2");  // 0x005c7100; strstr "arena2"; 0x00604718
    int n = 6;
    if (p == 0) {
        p = strstr(s3dFilePath, "erudsxing2");  // 0x005c7100; strstr "erudsxing2"; 0x0060470c
        n = 10;
    }
    if (p != 0) {
        strcpy(p + n - 1, p + n);  // 0x005c63c0; strcpy
    }

    // ---- rewrite wld prefix ----
    if (_strnicmp(wldFilePath, "arena2", 6) == 0) {  // 0x005d6660; 0x00604718
        sprintf(wldFilePath, strings_LoadWorldPoint1 + 40, wldFilePath + 6);  // 0x005c5f6c; 0x00604704
    } else if (_strnicmp(wldFilePath, "erudsxing2", 10) == 0) {  // 0x005d6660; 0x0060470c
        sprintf(wldFilePath, strings_LoadWorldPoint1 + 28, wldFilePath + 10);  // 0x005c5f6c; 0x006046f8
    }

    fdebug(strings_LoadWorldPoint1, wldFilePath);             // 0x00564b10; fdebug; 0x006046dc
    strcpy(originalFilePath, s3dFilePath);  // 0x005c63c0; strcpy
    strcat(s3dFilePath, ".s3d");  // 0x005c63d0; strcat ".s3d"; 0x006046d4
    strcat(wldFilePath, strings_LoadWorldEnd + 408);  // 0x005c63d0; strcat ".wld"; 0x006046cc

    // Left on purpose (measured): 0x004a7d09 (MMOBUGS's CDisplay::GetWorldFilePath) is a CDisplay member in eqgame -- its callers pass this in ECX -- but declared as one in CDisplay.h it changes EQ_CharCreateS::EQ_CharCreateS 0x0043fdd4 (still 0xD11 bytes, other registers), so it stays a free stdcall function of that name and this file calls it through the union below, with this in ECX.
    union { char (__stdcall* f)(char*, const char*); char (CDisplay::*m)(unsigned int*, char*); } u;   // 0x004a7d09: the definer's stdcall free function, called with this in ECX as before
    u.f = &::GetWorldFilePath;   // 0x004a7d09
    if ((this->*u.m)(fileHandleBuffer, s3dFilePath) == 0) {
        fdebug(strings_LoadWorldEnd + 364, s3dFilePath);         // 0x00564b10; fdebug; 0x006046a0
    }
    fdebug(strings_LoadWorldEnd + 336, fileHandleBuffer);        // 0x00564b10; fdebug; 0x00604684

    FnRead fn = g_0x007f9988;   // 0x007f9988
    int hnd = fn(fileHandleBuffer, 0x14);
    if (hnd == 0) {
        if (_strnicmp(s3dFilePath, strings_LoadWorldEnd + 324, 8) != 0  // 0x005d6660; 0x00604678
            && _strnicmp(s3dFilePath, strings_LoadWorldEnd + 312, 11) != 0  // 0x005d6660; 0x0060466c
            && _strnicmp(s3dFilePath, strings_LoadWorldEnd + 300, 11) != 0  // 0x005d6660; 0x00604660
            && _strnicmp(s3dFilePath, strings_LoadWorldEnd + 288, 11) != 0  // 0x005d6660; 0x00604654
            && strstr(s3dFilePath, strings_LoadWorldEnd + 280) == 0  // 0x005c7100; 0x0060464c
            && strstr(s3dFilePath, strings_LoadWorldEnd + 272) == 0  // 0x005c7100; 0x00604644
            && strstr(s3dFilePath, strings_LoadWorldEnd + 264) == 0  // 0x005c7100; 0x0060463c
            && strstr(s3dFilePath, strings_LoadWorldEnd + 256) == 0) {  // 0x005c7100; 0x00604634
            fdebug(strings_LoadWorldEnd + 216, fileHandleBuffer);   // 0x00564b10; 0x0060460c
        }
        if (useDefaultWorld) {
            fdebug(strings_LoadWorldEnd + 192);                  // 0x00564b10; fdebug; 0x006045f4
            strcpy(s3dFilePath, strings_LoadWorldEnd + 180);  // 0x005c63c0; strcpy "qeynos.s3d"; 0x006045e8
            strcpy(wldFilePath, strings_LoadWorldEnd + 168);  // 0x005c63c0; strcpy "qeynos.wld"; 0x006045dc
            (this->*u.m)(fileHandleBuffer, s3dFilePath);   // 0x004a7d09
            hnd = fn(fileHandleBuffer, 0x14);
            if (hnd != 0) goto main_load;
            if (_strnicmp(s3dFilePath, strings_LoadWorldEnd + 324, 8) != 0  // 0x005d6660; 0x00604678
                && _strnicmp(s3dFilePath, strings_LoadWorldEnd + 312, 11) != 0  // 0x005d6660; 0x0060466c
                && _strnicmp(s3dFilePath, strings_LoadWorldEnd + 300, 11) != 0  // 0x005d6660; 0x00604660
                && _strnicmp(s3dFilePath, strings_LoadWorldEnd + 288, 11) != 0  // 0x005d6660; 0x00604654
                && strstr(s3dFilePath, strings_LoadWorldEnd + 280) == 0  // 0x005c7100; 0x0060464c
                && strstr(s3dFilePath, strings_LoadWorldEnd + 272) == 0  // 0x005c7100; 0x00604644
                && strstr(s3dFilePath, strings_LoadWorldEnd + 264) == 0  // 0x005c7100; 0x0060463c
                && strstr(s3dFilePath, strings_LoadWorldEnd + 256) == 0) {  // 0x005c7100; 0x00604634
                fdebug(strings_LoadWorldEnd + 216, fileHandleBuffer);   // 0x00564b10; 0x0060460c
            }
            LastResult = 1;
        } else {
            if (_strnicmp(s3dFilePath, strings_LoadWorldEnd + 324, 8) != 0  // 0x005d6660; 0x00604678
                && _strnicmp(s3dFilePath, strings_LoadWorldEnd + 312, 11) != 0  // 0x005d6660; 0x0060466c
                && _strnicmp(s3dFilePath, strings_LoadWorldEnd + 300, 11) != 0  // 0x005d6660; 0x00604660
                && _strnicmp(s3dFilePath, strings_LoadWorldEnd + 288, 11) != 0  // 0x005d6660; 0x00604654
                && strstr(s3dFilePath, strings_LoadWorldEnd + 280) == 0  // 0x005c7100; 0x0060464c
                && strstr(s3dFilePath, strings_LoadWorldEnd + 272) == 0  // 0x005c7100; 0x00604644
                && strstr(s3dFilePath, strings_LoadWorldEnd + 264) == 0  // 0x005c7100; 0x0060463c
                && strstr(s3dFilePath, strings_LoadWorldEnd + 256) == 0) {  // 0x005c7100; 0x00604634
                fdebug(strings_LoadWorldEnd + 140, fileHandleBuffer);   // 0x00564b10; 0x006045c0
            }
        }
        return 0;
    }

main_load:
    fdebug(strings_LoadWorldEnd + 100, World, hnd,   // 0x00564b10; 0x00604598
                 Palette, wldFilePath);   // fdebug
    LastResult = (*(FnInit*)&g_0x007f9a9c)(wldFilePath, World, hnd,   // 0x007f9a9c
                                     Palette, unused2);
    if (LastResult != 0) {
        if (_strnicmp(s3dFilePath, strings_LoadWorldEnd + 324, 8) != 0  // 0x005d6660; 0x00604678
            && _strnicmp(s3dFilePath, strings_LoadWorldEnd + 312, 11) != 0  // 0x005d6660; 0x0060466c
            && _strnicmp(s3dFilePath, strings_LoadWorldEnd + 300, 11) != 0  // 0x005d6660; 0x00604660
            && _strnicmp(s3dFilePath, strings_LoadWorldEnd + 288, 11) != 0  // 0x005d6660; 0x00604654
            && _strnicmp(s3dFilePath, strings_LoadWorldEnd + 92, 7) != 0  // 0x005d6660; 0x00604590
            && strstr(s3dFilePath, strings_LoadWorldEnd + 280) == 0  // 0x005c7100; 0x0060464c
            && strstr(s3dFilePath, strings_LoadWorldEnd + 272) == 0) {  // 0x005c7100; 0x00604644
            fdebug(strings_LoadWorldEnd + 60, wldFilePath, LastResult);   // 0x00564b10; 0x00604570
            if (strlen(wldFilePath) == strlen(s3dFilePath)) {  // 0x005c69d0
                sprintf(checkFilePath, strings_LoadWorldEnd + 52, originalFilePath);  // 0x005c5f6c; 0x00604568
                void* fh = ((void*)fopen(checkFilePath, "w"));  // 0x005c7486; 0x005fdef0
                if (fh != 0) {
                    fclose((FILE *)(fh));  // 0x005c72c1; fclose
                }
            }
        }
        rv = 0;
    } else {
        fdebug(strings_LoadWorldEnd + 24);                          // 0x00564b10; fdebug; 0x0060454c
    }
    if (hnd != 0) {
        (*(void(**)(int))(int)g_0x007f9984)(hnd);   // 0x007f9984
    }
    fdebug(strings_LoadWorldEnd, (unsigned int)rv);            // 0x00564b10; fdebug; 0x00604534
    Sleep(0x32);                              // Sleep; 0x005e315c
    return rv;
}
