
// 0x0054c6c3 load_guilds

int __cdecl load_guilds_ex();  // 0x0054c6e8
extern "C" __declspec(dllimport) void __stdcall Sleep(int);  // 0x005e315c Sleep

int __cdecl load_guilds()   // 0x0054c6c3
{
    int i = 0;
    for (;;) {
        if (load_guilds_ex())   // 0x0054c6e8
            return 1;
        if (++i >= 10)
            return 0;
        Sleep(100); // 0x005e315c
    }
}
