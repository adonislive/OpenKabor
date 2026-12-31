
// 0x0054c69b save_guilds
// cdecl, 1 stack param, plain RET

int __cdecl save_guilds_ex(int);  // 0x0054c60c
extern "C" __declspec(dllimport) void __stdcall Sleep(int);  // 0x005e315c Sleep

int __cdecl save_guilds(int guildId)   // 0x0054c69b
{
    for (int i = 0; i <= 9; i++) {
        if (save_guilds_ex(guildId))   // 0x0054c60c
            return 1;
        Sleep(100); // 0x005e315c
    }
    return 0;
}
