// 0x0054c6e8 load_guilds_ex
#include <sys/types.h>  // for <sys/stat.h>
#include <sys/stat.h>  // _stat (the real C runtime header)
#include <stdio.h>  // fclose, fopen, fread (the real C runtime header)
extern "C" int __cdecl sprintf(char*, const char*, ...);
int __cdecl save_guilds(int);   // 0x0054c69b

#include "Packets.h"   // guild_dat, the guild table's record
extern "C" guild_dat g_0x007f9c90[0x200];   // the guild table
extern int g_0x0061a344;

int __cdecl load_guilds_ex()   // 0x0054c6e8
{
    char filename[256];
    int stat_buf[9];
    int count;

    g_0x0061a344 = 0x200;   // 0x0061a344
    sprintf(filename, "guilds2.dat");   // 0x0061a34c

    for (int i = 0; i < 0x200; i++) {
        g_0x007f9c90[i].warguild = -1;
        g_0x007f9c90[i].faction_num = -1;
        g_0x007f9c90[i].name[0] = 0;
        g_0x007f9c90[i].active = 0;
        g_0x007f9c90[i].extdat1 = 0;
        g_0x007f9c90[i].extdat2 = 0;
        g_0x007f9c90[i].warRequest = -1;
        g_0x007f9c90[i].endWardate = 0;
    }

    if (_stat(filename, (struct _stat *)(stat_buf)) != 0) {  // 0x005c99a7
        save_guilds(-1);   // 0x0054c69b
        return 0;
    }

    void* fp = ((void*)fopen(filename, "rb"));  // 0x005c7486; 0x005fd168
    if (fp == 0)
        return 0;

    if (fread(&count, 4, 1, (FILE *)(fp)) != 1) {  // 0x005c733e
        fclose((FILE *)(fp));  // 0x005c72c1
        return 0;
    }

    count = 0x200;
    if (fread(g_0x007f9c90, sizeof(guild_dat), count, (FILE *)(fp)) != count) {  // 0x005c733e
        fclose((FILE *)(fp));  // 0x005c72c1
        g_0x0061a344 = 0x200;   // 0x0061a344
        return 1;
    }
    fclose((FILE *)(fp));  // 0x005c72c1
    g_0x0061a344 = 0x200;   // 0x0061a344
    return 1;
}
