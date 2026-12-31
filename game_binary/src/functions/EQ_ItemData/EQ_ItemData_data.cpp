// EQ_ItemData_data.cpp -- EQ_ItemData's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// .rdata constants a caller declared without const: the caller now declares extern const T g, so
// its name is ?g@@3<T>B; extern const gives the definition external linkage and puts it in .rdata; the value is the binary's.
__declspec(selectany) extern const float g_0x005e5ba0 = 0.1f;   // 0x005e5ba0 .rdata (bytes cdcccc3d); ?g_0x005e5ba0@@3MB; from 0x0044fe20
// .rdata tables / GUID blocks: callers now spell extern const T g[]; each runs to the next named
// address with the binary's bytes.
// Held names (data H).
// 0x005e8798..0x005e8c58: six SearchEntry tables, each ending with a ("0", -1) record and followed by an int = its record count; the Mac binary names the first four search_slot / search_race / search_class / search_mod (renames wait until later)
struct SearchEntry { char name[10]; short value1; short value2; };   // name chosen for this project (not attested); field names chosen for this project
__declspec(selectany) extern const SearchEntry g_0x005e8798[23] = { {"HELD", -1, 0}, {"EAR", -1, 1}, {"HEAD", -1, 2}, {"FACE", -1, 3}, {"EAR", -1, 4}, {"NECK", -1, 5}, {"SHOULDERS", -1, 6}, {"ARMS", -1, 7}, {"BACK", -1, 8}, {"WRIST", -1, 9}, {"WRIST", -1, 10}, {"RANGE", -1, 11}, {"HANDS", -1, 12}, {"PRIMARY", -1, 13}, {"SECONDARY", -1, 14}, {"FINGERS", -1, 15}, {"FINGERS", -1, 16}, {"CHEST", -1, 17}, {"LEGS", -1, 18}, {"FEET", -1, 19}, {"WAIST", -1, 20}, {"AMMO", -1, 21}, {"0", -1, -1} };   // 0x005e8798 .rdata, 322 B (Mac: search_slot); from 0x0044fe20 EQ_ItemData::draw (name at +0, value2 at +0xC); replaces g_0x005e8798[12] + g_0x005e87a4[1204]; typed (SearchEntry records)
__declspec(selectany) extern const int g_0x005e88dc = 23;   // 0x005e88dc .rdata: the record count of g_0x005e8798; typed (int)
__declspec(selectany) extern const SearchEntry g_0x005e88e0[15] = { {"HUM", -1, 1}, {"BAR", -1, 2}, {"ERU", -1, 3}, {"ELF", -1, 4}, {"HIE", -1, 5}, {"DEF", -1, 6}, {"HEF", -1, 7}, {"DWF", -1, 8}, {"TRL", -1, 9}, {"OGR", -1, 10}, {"HLF", -1, 11}, {"GNM", -1, 12}, {"IKS", -1, 128}, {"VAH", -1, 130}, {"0", -1, -1} };   // 0x005e88e0 .rdata, 210 B (Mac: search_race); typed (SearchEntry records)
__declspec(selectany) extern const int g_0x005e89b4 = 15;   // 0x005e89b4 .rdata: the record count of g_0x005e88e0; typed (int)
__declspec(selectany) extern const SearchEntry g_0x005e89b8[16] = { {"WAR", -1, 1}, {"CLR", -1, 2}, {"PAL", -1, 3}, {"SHD", -1, 5}, {"RNG", -1, 4}, {"DRU", -1, 6}, {"MNK", -1, 7}, {"BRD", -1, 8}, {"ROG", -1, 9}, {"SHM", -1, 10}, {"NEC", -1, 11}, {"WIZ", -1, 12}, {"MAG", -1, 13}, {"ENC", -1, 14}, {"VAH", -1, 15}, {"0", -1, -1} };   // 0x005e89b8 .rdata, 224 B (Mac: search_class); typed (SearchEntry records)
__declspec(selectany) extern const int g_0x005e8a98 = 16;   // 0x005e8a98 .rdata: the record count of g_0x005e89b8; typed (int)
__declspec(selectany) extern const SearchEntry g_0x005e8aa0[16] = { {"STR", -1, 0}, {"STA", -1, 1}, {"AGI", -1, 2}, {"DEX", -1, 3}, {"INT", -1, 4}, {"WIS", -1, 5}, {"CHA", -1, 6}, {"MAGIC", -1, 7}, {"COLD", -1, 8}, {"FIRE", -1, 9}, {"POISON", -1, 10}, {"DISEASE", -1, 11}, {"MANA", -1, 12}, {"HP", -1, 13}, {"AC", -1, 14}, {"0", -1, -1} };   // 0x005e8aa0 .rdata, 224 B (Mac: search_mod); typed (SearchEntry records)
__declspec(selectany) extern const int g_0x005e8b80 = 16;   // 0x005e8b80 .rdata: the record count of g_0x005e8aa0; typed (int)
__declspec(selectany) extern const SearchEntry g_0x005e8b88[8] = { {"STR", -1, 0}, {"STA", -1, 1}, {"AGI", -1, 2}, {"DEX", -1, 3}, {"INT", -1, 4}, {"WIS", -1, 5}, {"CHA", -1, 6}, {"0", -1, -1} };   // 0x005e8b88 .rdata, 112 B; typed (SearchEntry records)
__declspec(selectany) extern const int g_0x005e8bf8 = 8;   // 0x005e8bf8 .rdata: the record count of g_0x005e8b88; typed (int)
__declspec(selectany) extern const SearchEntry g_0x005e8c00[6] = { {"MAGIC", -1, 0}, {"COLD", -1, 1}, {"FIRE", -1, 2}, {"POISON", -1, 3}, {"DISEASE", -1, 4}, {"0", -1, -1} };   // 0x005e8c00 .rdata, 84 B; typed (SearchEntry records)
__declspec(selectany) extern const int g_0x005e8c54 = 6;   // 0x005e8c54 .rdata: the record count of g_0x005e8c00; typed (int)
