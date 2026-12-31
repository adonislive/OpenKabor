// 0x004ef62b RaceDefaultLang (Mac's and PPC's RaceDefaultLang(short): it returns the race's default language number as a string, "1", "2", ..., which the callers write as DefaultLanguage and read with atoi 0x005c67f6; ours was GetRaceNameByID)
// __cdecl, short raceID param
// Switch/jump table

extern "C" char strings_False[];   // 0x005fb6e8 (the block; uses below at offsets into it)
extern "C" char strings_24[];   // 0x0060c0f8
extern "C" char g_0x005fba28[];   // 0x005fba28
const char* __cdecl RaceDefaultLang(short raceID)   // 0x004ef62b
{
    int id = raceID;
    switch (id) {
        case 1:
        case 7:
            return g_0x005fba28;   // 0x005fba28
        case 2:
            return "1";   // 0x005fd284
        case 3:
            return "2";   // 0x0060c118
        case 4:
        case 5:
            return "3";   // 0x0060c114
        case 6:
            return strings_24 + 24;   // 0x0060c110
        case 8:
            return strings_False + 8;   // 0x005fb6f0
        case 9:
            return strings_24 + 20;   // 0x0060c10c
        case 10:
            return strings_24 + 16;   // 0x0060c108
        case 11:
            return strings_24 + 12;   // 0x0060c104
        case 12:
            return strings_24 + 8;   // 0x0060c100
        case 0x80:
            return strings_24 + 4;   // 0x0060c0fc
        case 0x82:
            return strings_24;   // 0x0060c0f8
        default:
            return g_0x005fba28;   // 0x005fba28
    }
}
