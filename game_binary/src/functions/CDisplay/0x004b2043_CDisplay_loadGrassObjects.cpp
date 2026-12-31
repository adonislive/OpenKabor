#include <string.h>  // strcat, strcpy, strlen (the real C runtime header)
#include <stdlib.h>  // malloc, free (the real C runtime header)
#include <stdio.h>  // ftell, fseek, fread, fopen, fclose (the real C runtime header)
extern int g_0x00602570[36];
#include "EQMisc.h"   // g_GrassObjects, g_GrassFileData, g_GrassCount
extern void* g_0x0063d5c4; // src buffer
extern int g_0x0063d5c8; // record count
extern int g_0x007cf270; // float const
// 0x004b2043 CDisplay_loadGrassObjects
// From t8 (variadic gCDL + signed cast: strcpy & texture loop now byte-perfect).
// Remaining: block 11 guard had extra `mov ecx` from DOUBLE guard
// (outer if + for-loop pre-test). Original 0x004b2218 = `CMP [count],EBX; JLE`
// (memory-direct, single guard). Fix: remove outer if, bare for-loop rotates
// to the single guard + do-while body.

#include "CDisplay.h"

extern "C" int __cdecl _getdrive(void);  // 0x005c90da __getdrive (the library_names.h prototype)
extern "C" char * __cdecl _getdcwd(int, char *, int);  // 0x005c8fa5 __getdcwd (the library_names.h prototype)
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

#include "EQGfx_Dx8.h"   // RadialFloraObject, RadialFloraPoint
extern "C" RadialFloraObject* g_0x0063d5c0;   // dest buffer

extern "C" int g_0x005fcf10;


struct GrassSrc_lgo {   // 0x20
    RadialFloraPoint a;     // 0x00
    RadialFloraPoint b;     // 0x0c
    float f;        // 0x18
    int   n;        // 0x1c
};



// 0x004b2043
void CDisplay::loadGrassObjects(char* zoneName)
{
    char grassTextureFilename[256];
    char grassDataFilePath[256];
    char texturePath[256];
    int textureHandle;
    int i;

    t3dSetRadialFloraObjectList(World, 0, 0);   // 0x007f9928
    strcpy(grassDataFilePath, zoneName);  // 0x005c63c0
    strcat(grassDataFilePath, ".dat");  // 0x005c63d0; 0x006052d8
    if (g_GrassFileData != 0) {   // 0x0063d5c4
        free(g_GrassFileData);  // 0x0063d5c4; 0x005c7bed
        g_GrassFileData = 0;   // 0x0063d5c4
    }
    g_GrassCount = 0;   // 0x0063d5c8
    void* file = fopen(grassDataFilePath, "rb");  // 0x005c7486; 0x005fd168
    if (file != 0) {
        fseek((FILE *)(file), (long)(0), 2);  // 0x005c7b34
        g_GrassCount = ((unsigned int)ftell((FILE *)(file))) >> 5;  // 0x0063d5c8; 0x005c911d
        fseek((FILE *)(file), (long)(0), 0);  // 0x005c7b34
        g_GrassFileData = malloc((g_GrassCount + 1) << 5);  // 0x0063d5c4; 0x0063d5c8; 0x005c8414
        if (g_GrassFileData == 0) {   // 0x0063d5c4
            g_GrassCount = 0;   // 0x0063d5c8
        } else {
            fread(g_GrassFileData, (size_t)(0x20), (size_t)(g_GrassCount), (FILE *)(file));  // 0x0063d5c4; 0x0063d5c8; 0x005c733e
        }
        fclose((FILE *)(file));  // 0x005c72c1
    }
    if (g_GrassFileData != 0) {   // 0x0063d5c4
        strcpy(texturePath, "grass.s3d");  // 0x005c63c0; 0x006052cc
        _getdcwd(_getdrive(), grassTextureFilename, 0x100);  // 0x005c8fa5, 0x005c90da (was g_0x005c8fa5(g_0x005c90da(grassTextureFilename, 0x100)))
        i = strlen(grassTextureFilename);  // 0x005c69d0
        if (grassTextureFilename[i - 1] != 0x5c) {
            strcat(grassTextureFilename, (char*)&g_0x005fcf10);  // 0x005c63d0
        }
        strcat(grassTextureFilename, texturePath);  // 0x005c63d0
        textureHandle = t3dFastFileInit(grassTextureFilename, 0x14);   // 0x007f9988
        if (textureHandle == 0) {
            fdebug("I Can't Open (WAD) File %s.\n", grassTextureFilename);   // 0x00564b10; 0x006052ac
        } else {
            int* tex = g_0x00602570;
            do {
                LastBMInfo = t3dDefineBMInfo(World, (char*)*tex, (char*)*tex, textureHandle);   // 0x007f9938
                if (LastBMInfo == 0) {
                    fdebug("t3dDefineBMInfo FAILED reading grass.s3d, file: %s \n", *tex);   // 0x00564b10; 0x00605274
                }
                tex++;
            } while ((int)tex < (int)(g_0x00602570 + 36));   // 0x00602600
            t3dFastFileFinish(textureHandle);   // 0x007f9984
        }
        g_GrassObjects = (RadialFloraObject*)malloc((g_GrassCount + 1) * 0x34);  // 0x0063d5c0; 0x0063d5c8; 0x005c8414
        if (g_GrassObjects != 0) {   // 0x0063d5c0
            for (i = 0; i < g_GrassCount; i++) {   // 0x0063d5c8
                g_GrassObjects[i].n = ((GrassSrc_lgo*)g_GrassFileData)[i].n;   // 0x0063d5c0; 0x0063d5c4
                g_GrassObjects[i].a = ((GrassSrc_lgo*)g_GrassFileData)[i].a;   // 0x0063d5c0; 0x0063d5c4
                g_GrassObjects[i].b = ((GrassSrc_lgo*)g_GrassFileData)[i].b;   // 0x0063d5c0; 0x0063d5c4
                g_GrassObjects[i].c = ((GrassSrc_lgo*)g_GrassFileData)[i].a;   // 0x0063d5c0; 0x0063d5c4
                g_GrassObjects[i].d = ((GrassSrc_lgo*)g_GrassFileData)[i].b;   // 0x0063d5c0; 0x0063d5c4
                g_GrassObjects[i].c.z = ((GrassSrc_lgo*)g_GrassFileData)[i].f + g_GrassObjects[i].c.z;   // 0x0063d5c0; 0x0063d5c4
                g_GrassObjects[i].d.z = ((GrassSrc_lgo*)g_GrassFileData)[i].f + g_GrassObjects[i].d.z;   // 0x0063d5c0; 0x0063d5c4
            }
            free(g_GrassFileData);  // 0x0063d5c4; 0x005c7bed
            g_GrassFileData = 0;   // 0x0063d5c4
            t3dSetRadialFloraObjectList(World, g_GrassObjects, g_GrassCount);   // 0x007f9928; 0x0063d5c0; 0x0063d5c8
            t3dSetRadialFloraRadius(*(float*)&g_0x007cf270);   // 0x007f9930
            t3dSetRadialFloraCenter(0.0f, 0.0f, 0.0f);   // 0x007f992c
        } else {
            free(g_GrassFileData);  // 0x0063d5c4; 0x005c7bed
            g_GrassFileData = 0;   // 0x0063d5c4
            g_GrassCount = 0;   // 0x0063d5c8
        }
    }
}
