#include <io.h>  // _filelength (the real C runtime header)
#include <string.h>  // _stricmp, strrchr, memcpy, strcpy (the real C runtime header)
#include <stdio.h>  // fclose, fopen, fread (the real C runtime header)
#include "SoundManager.h"
// 0x0054f757 SoundAsset::SoundAsset(SoundManager*, char*, char*, int) (Mac)
// Use initializer list for base ctor → state level set AFTER base call

#pragma optimize("s", on)



#include "SoundAsset.h"   // on the header class (was the stand-ins SoundAsset_t : AudioObject_t)

// 0x0054f757 SoundAsset::SoundAsset
SoundAsset::SoundAsset(SoundManager* m, char* n, char* d, int s)   // (manager, file name, bytes or 0 to read the file, their size)
    : SoundObject()
{
    Manager = m;
    Buffer = 0;
    BufferSize = 0;
    Type = 0;

    strcpy(Name, n);  // 0x005c63c0

    Instances = 0;

    char* dot = strrchr(Name, '.');  // 0x005c7090
    if (dot) {
        if (_stricmp(dot, ".xmi") == 0) {  // 0x005ca3d0; 0x00608c68
            Type = 3;
        } else if (_stricmp(dot, (const char*)".wav") == 0) {  // 0x005ca3d0; 0x00608c2c
            Type = 1;
        } else if (_stricmp(dot, (const char*)".mp3") == 0) {  // 0x005ca3d0; 0x00608c70
            Type = 2;
        }
    }

    if (d) {
        BufferSize = s;
        Buffer = ::operator new(s);  // 0x005c675d
        memcpy(Buffer, d, BufferSize);  // 0x005c6c50
    } else {
        int* fp = ((int*)fopen(Name, "rb"));  // 0x005c7486; 0x005fd168
        if (fp) {
            BufferSize = ((int)_filelength(fp[4]));  // 0x005c96b4
            Buffer = ::operator new(BufferSize);  // 0x005c675d
            ((int)fread(Buffer, (size_t)(1), (size_t)(BufferSize), (FILE *)(fp)));  // 0x005c733e
            fclose((FILE *)(fp));  // 0x005c72c1
        }
    }

    Manager->AssetAdd(this); // 0x0054ec6a
}

#pragma optimize("", on)
