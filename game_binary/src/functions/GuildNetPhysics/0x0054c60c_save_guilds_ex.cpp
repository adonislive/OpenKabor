#include <stdio.h>  // fclose, fopen, fwrite, sprintf (the real C runtime header)
extern int g_0x0061a344; // num_guilds
// 0x0054c60c save_guilds_ex

extern "C" {
}

extern "C" char g_0x007f9c90;   // GuildRelated

int save_guilds_ex(int guildId)   // 0x0054c60c; guildId unused here (Mac save_guilds_ex(int); save_guilds 0x0054c69b passes its own)
{
    char filename[256];
    int success_flag;

    sprintf(filename, "guilds2.dat");  // 0x005c5f6c; 0x0061a34c
    void* fp = ((void*)fopen(filename, "wb"));  // 0x005c7486; 0x005fd16c
    if (fp == 0)
        return 0;

    if (fwrite(&g_0x0061a344, 4, 1, (FILE *)(fp)) == 1) {  // 0x005c7499
        success_flag = 1;
        if (g_0x0061a344 > 0x200)
            g_0x0061a344 = 0x200;
        if (g_0x0061a344 <= 0 ||
            fwrite(&g_0x007f9c90, 0x60, g_0x0061a344, (FILE *)(fp)) == (unsigned int)g_0x0061a344)  // 0x005c7499
            goto done;
    }
    success_flag = 0;
done:
    fclose((FILE *)(fp));  // 0x005c72c1
    return success_flag;
}
