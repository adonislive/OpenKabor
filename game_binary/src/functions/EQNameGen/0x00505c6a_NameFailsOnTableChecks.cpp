
// 0x00505c6a NameFailsOnTableChecks
// PPC NameFailsOnTableChecks__FPcs (in this function's slot, between NameContains 0x00505bda and SpeakBabel 0x00505cfd); Mac
// has no such name. Ours was NameContainsRaceWord, and the label and file name NameContains (0x00505bda's name).
extern char* g_0x0060e570[];   // 0x0060e570 (the block; uses below at offsets into it)
extern "C" char __cdecl NameContains(char* name, char* part, unsigned char ignoreCase);   // 0x00505bda

#pragma optimize("s", on)
char __cdecl NameFailsOnTableChecks(char* name, short raceIndex)   // 0x00505c6a
{
    int zero = 0;
    if (name == 0)
        return 1;
    if (raceIndex < 0)
        return 0;
    if (raceIndex > 0xf)
        return 0;

    short i;
    short j;
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            int idx = j + (i + raceIndex * 5) * 5;
            char* entry = *(char**)((int)((char*)g_0x0060e570 + 3000) + idx * 4);   // 0x0060f128
            if (NameContains(name, entry, 0))   // 0x00505bda
                return 1;
        }
    }
    return 0;
}
#pragma optimize("", on)
