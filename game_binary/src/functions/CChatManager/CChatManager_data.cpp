// CChatManager_data.cpp -- CChatManager's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x007914d0 .data zero-fill, 15908 bytes to the next named address; _g_0x007914d0; reached at 1 address(es); from 0x00413439, 0x004316ae, 0x004cff9d, 0x004e829f ...
#pragma bss_seg(".datz$007914d0")
extern "C" { char g_0x007914d0[15780]; }   // 0x007914d0 zero-fill: placed by its section name (split: the last 0x80 bytes, 0x00795274, have their own symbol below)
// On purpose bytes, not a CRaid: this is the CRaid object (g_RaidInfo, CRaid.h, 0x3DA4 bytes). A CRaid-typed definition makes
// the compiler emit its own construction and exit-destroy functions (measured: $E1..$E4); ours are the files
// 0x005240b2, 0x005240bc (RaidInfo_DynamicInitializer), 0x005240c6 and 0x005240d2. The last 0x80 bytes (0x00795274) are not the
// raid's: CEverQuest keeps the player name there.
#pragma bss_seg()
#pragma bss_seg(".datz$00795274")
extern "C" { char g_0x00795274[128]; }   // 0x00795274 zero-fill: placed by its section name; its own symbol, split from g_0x007914d0: CEverQuest's player name
#pragma bss_seg()
extern "C" {  }   // 0x007cf2dc .data zero-fill, 1920 bytes to the next named address; _g_0x007cf2dc; reached at 2 address(es); from 0x00413439, 0x004f5a37, 0x0053dd81
#pragma bss_seg(".datz$007cf2dc")
extern "C" { char g_0x007cf2dc[1920]; }   // 0x007cf2dc zero-fill: placed by its section name
#pragma bss_seg()
