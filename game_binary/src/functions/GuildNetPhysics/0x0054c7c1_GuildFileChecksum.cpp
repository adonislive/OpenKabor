// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
extern int g_0x0061a344; // guild count

// 0x0054c7c1 GuildFileChecksum
unsigned int __cdecl crc32mem(char* buffer, long length);   // definer's C++ declaration; 0x0054ce78

int __cdecl GuildFileChecksum()   // 0x0054c7c1
{
    int count = g_0x0061a344;
    int result = 0;
    if (count) {
        result = crc32mem((char*)((void*)0x7f9c90), count * 3 * 32);   // 0x0054ce78
    }
    return result;
}
