#include "Account.h"

// 0x100184b0 -- the program that opens web pages, as Windows has it in the registry, or Internet Explorer in its usual place. Always returns true.
// Mistakes of the DLL: when the registry key can't be opened, it closes key all the same, which does no harm only where Windows has set key to 0, as
// Windows 11 does; it asks for all rights to the key where reading would do, so that it can't be opened without them; and a command longer than path sets
// size to its own length, with which wcsncpy then writes past the end of path
bool __cdecl getBrowserPath(wchar_t *path, DWORD size)
{
    HKEY key;
    char *text;
    wchar_t *end;

    if (RegOpenKeyExA(HKEY_CLASSES_ROOT, "HTTP\\shell\\open\\command", 0, KEY_ALL_ACCESS, &key) == 0) {
        text = new char[size];
        RegQueryValueExA(key, emptyText, 0, 0, (BYTE *)text, &size);   // 0x1005e130
        wcsncpy(path, IncommingConvert(text), size);
        delete[] text;
        wcslwr(path);
        end = wcsstr(path, L".exe");
        if (end != 0) {
            end += 4;
            if (*end == L'"')
                end++;
            *end = 0;
        }
    } else {
        wcsncpy(path, L"c:\\program files\\internet explorer\\iexplore.exe", size);
        path[size - 1] = 0;
    }
    if (key != 0)
        RegCloseKey(key);
    return true;
}
