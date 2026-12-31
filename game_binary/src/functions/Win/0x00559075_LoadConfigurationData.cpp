#include <stdio.h>  // fclose, fopen, fread, fwrite (the real C runtime header)

// 0x00559075 LoadConfigurationData

extern "C" {
}

extern "C" char g_0x006253e8;  // buf1
extern "C" char g_0x006254e8;  // buf2
extern "C" char g_0x00809330;  // buf3

struct eq_file {
    char pad[0xc];
    char _flag;
};

extern "C" void LoadConfigurationData()   // 0x00559075
{
    eq_file* configFile = (eq_file*)((void*)fopen((const char *)("Keyboard.txt"),(const char *)("rt")));  // 0x005c7486; 0x00625e98; 0x00601fe0
    if (configFile == 0) {
        eq_file* writeFile = (eq_file*)((void*)fopen((const char *)("Keyboard.txt"),(const char *)("wt")));  // 0x005c7486; 0x00625e98; 0x005fe6d4
        if (writeFile != 0) {
            ((int)fwrite(&g_0x006253e8, (size_t)(0x100), (size_t)(1), (FILE *)(writeFile)));  // 0x005c7499
            ((int)fwrite(&g_0x006254e8, (size_t)(0x100), (size_t)(1), (FILE *)(writeFile)));  // 0x005c7499
            fclose((FILE *)(writeFile));  // 0x005c72c1
        }
    } else {
        ((int)fread(&g_0x006253e8, (size_t)(0x100), (size_t)(1), (FILE *)(configFile)));  // 0x005c733e
        ((int)fread(&g_0x006254e8, (size_t)(0x100), (size_t)(1), (FILE *)(configFile)));  // 0x005c733e
        if ((configFile->_flag & 0x10) == 0) {
            ((int)fread(&g_0x00809330, (size_t)(0x100), (size_t)(1), (FILE *)(configFile)));  // 0x005c733e
        }
        fclose((FILE *)(configFile));  // 0x005c72c1
    }
}
