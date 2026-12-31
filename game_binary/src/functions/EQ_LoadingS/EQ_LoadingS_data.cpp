// EQ_LoadingS_data.cpp -- EQ_LoadingS's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#pragma bss_seg(".datz$0063b338")
int g_0x0063b338;   // 0x0063b338 zero-fill: placed by its section name
#pragma bss_seg()
// 0x00795600 (?g_0x00795600@@3HA, from 0x004530c9 WriteTextHD_) left undefined: it is inside the EQ_Image table 0x0079541c imageTable[3002]
#pragma bss_seg(".datz$0063b334")
char g_0x0063b334;   // 0x0063b334 zero-fill: placed by its section name
#pragma bss_seg()
// Stored .data: the initial value is the binary's bytes at the address.
__declspec(selectany) unsigned char g_0x005ff784 = 1;   // 0x005ff784 (01); ?g_0x005ff784@@3EA; from 0x00452a3b draw (null_flag (byte))
// Zero-filled names inside another name's range or a declared table: the callers compile identical only as
// separate variables (measured: one table + element macros changed EQ_DragItem::draw, 4344 -> 4379 B), so each is its own datum.
#pragma bss_seg(".datz$00795600")
int g_0x00795600;   // 0x00795600 zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled names the earlier groups held back: C++ type from the decoration; a C name carries no type,
// so its largest declared builtin type is used, any pointer (also function pointers) as void*.
extern "C" {  }   // 0x007957a8 .data zero-fill; _g_0x007957a8; from 0x004530c9, 0x00454aa1, 0x00497aad, 0x004984f5 ... (callers declare: EQ_Image_v*; ImgObj*; Img_ui*; int)
#pragma bss_seg(".datz$007957a8")
extern "C" { void* g_0x007957a8; }   // 0x007957a8 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795a44 .data zero-fill; _g_0x00795a44; from 0x004530c9, 0x00454aa1 (callers declare: Img_ui*; int)
#pragma bss_seg(".datz$00795a44")
extern "C" { void* g_0x00795a44; }   // 0x00795a44 zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
#pragma bss_seg(".datz$0063af34")
char g_0x0063af34[1024];   // 0x0063af34 zero-fill: placed by its section name
#pragma bss_seg()
// Pointer-table entries: the entry is a real pointer to the string it points at in the binary; the string
// is defined once under its own address name (no caller spells it; only the entry reaches it). The link resolves each to the binary's value.
__declspec(selectany) int* g_0x005ff6a0 = (int*)("Attaching Beards to Dwarves");   // 0x005ff6a0 .data, value 0x005ffe98; ?g_0x005ff6a0@@3PAHA; from 0x004530b2
// Strings the callers once spelled const but the binary keeps writable in .data: callers now spell
// extern char g[]; the datum runs to the next spelled address with the binary's bytes.
__declspec(selectany) char strings_EqploadBmp[88] = "eqpload.bmp\0" "%s...\0" "\0" "\0" "Accept\0" "\0" "Wode\0" "\0" "\0" "\0" "Beard Color\0" "Beard\0" "\0" "\0" "Eye Color\0" "\0" "\0" "Hair Color\0" "\0" "Hair\0" "\0" "\0";   // 0x005ffee4 .data, 88 bytes to the next named address; ?strings_EqploadBmp (0x005ffee4)@@3PADA; from 0x00452912; typed (text)
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { extern char strings_YouHaveGottenBetterAtFizzling45[]; }   // the pointer targets (defined below); 0x005ff788
extern "C" { __declspec(selectany) char* g_0x005ff6a4[56] = { strings_YouHaveGottenBetterAtFizzling45 + 1780, strings_YouHaveGottenBetterAtFizzling45 + 1748, strings_YouHaveGottenBetterAtFizzling45 + 1720, strings_YouHaveGottenBetterAtFizzling45 + 1688, strings_YouHaveGottenBetterAtFizzling45 + 1660, strings_YouHaveGottenBetterAtFizzling45 + 1632, strings_YouHaveGottenBetterAtFizzling45 + 1604, strings_YouHaveGottenBetterAtFizzling45 + 1572, strings_YouHaveGottenBetterAtFizzling45 + 1532, strings_YouHaveGottenBetterAtFizzling45 + 1504, strings_YouHaveGottenBetterAtFizzling45 + 1460, strings_YouHaveGottenBetterAtFizzling45 + 1412, strings_YouHaveGottenBetterAtFizzling45 + 1396, strings_YouHaveGottenBetterAtFizzling45 + 1376, strings_YouHaveGottenBetterAtFizzling45 + 1356, strings_YouHaveGottenBetterAtFizzling45 + 1332, strings_YouHaveGottenBetterAtFizzling45 + 1296, strings_YouHaveGottenBetterAtFizzling45 + 1260, strings_YouHaveGottenBetterAtFizzling45 + 1236, strings_YouHaveGottenBetterAtFizzling45 + 1208, strings_YouHaveGottenBetterAtFizzling45 + 1180, strings_YouHaveGottenBetterAtFizzling45 + 1140, strings_YouHaveGottenBetterAtFizzling45 + 1092, strings_YouHaveGottenBetterAtFizzling45 + 1084, strings_YouHaveGottenBetterAtFizzling45 + 1064, strings_YouHaveGottenBetterAtFizzling45 + 1040, strings_YouHaveGottenBetterAtFizzling45 + 996, strings_YouHaveGottenBetterAtFizzling45 + 948, strings_YouHaveGottenBetterAtFizzling45 + 924, strings_YouHaveGottenBetterAtFizzling45 + 884, strings_YouHaveGottenBetterAtFizzling45 + 844, strings_YouHaveGottenBetterAtFizzling45 + 808, strings_YouHaveGottenBetterAtFizzling45 + 768, strings_YouHaveGottenBetterAtFizzling45 + 756, strings_YouHaveGottenBetterAtFizzling45 + 712, strings_YouHaveGottenBetterAtFizzling45 + 672, strings_YouHaveGottenBetterAtFizzling45 + 640, strings_YouHaveGottenBetterAtFizzling45 + 596, strings_YouHaveGottenBetterAtFizzling45 + 576, strings_YouHaveGottenBetterAtFizzling45 + 540, strings_YouHaveGottenBetterAtFizzling45 + 512, strings_YouHaveGottenBetterAtFizzling45 + 484, strings_YouHaveGottenBetterAtFizzling45 + 440, strings_YouHaveGottenBetterAtFizzling45 + 396, strings_YouHaveGottenBetterAtFizzling45 + 360, strings_YouHaveGottenBetterAtFizzling45 + 312, strings_YouHaveGottenBetterAtFizzling45 + 276, strings_YouHaveGottenBetterAtFizzling45 + 228, strings_YouHaveGottenBetterAtFizzling45 + 204, strings_YouHaveGottenBetterAtFizzling45 + 176, strings_YouHaveGottenBetterAtFizzling45 + 132, strings_YouHaveGottenBetterAtFizzling45 + 108, strings_YouHaveGottenBetterAtFizzling45 + 72, strings_YouHaveGottenBetterAtFizzling45 + 44, strings_YouHaveGottenBetterAtFizzling45 + 0, 0 }; }   // 0x005ff6a4 .data, 224 B no definition of ours covered (after ?g_0x005ff6a0@@3PAHA); typed (pointers by symbol, null-terminated); 0x005ff788
extern "C" { __declspec(selectany) char strings_YouHaveGottenBetterAtFizzling45[1808] = "You Have Gotten Better At Fizzling! (45)\0" "\0" "\0" "\0" "Outfitting Pigs With Wings\0" "\0" "Pizza...The Other Other White Meat\0" "\0" "Honk if You Eat Gnomes\0" "\0" "Karnor's... Over 40 Billion Trains Served\0" "\0" "\0" "Grrr.  Bark.  Bark.  Grrr.\0" "\0" "Doing The Impossible\0" "\0" "\0" "\0" "Generating Plans for Faster-Than-Light Travel\0" "\0" "\0" "Told You It Wasn't Made of Cheese\0" "\0" "\0" "Hitting Your Keyboard Won't Make This Faster\0" "\0" "\0" "\0" "Ensuring Everything Works Perfektly\0" "Loading, Don't Wait If You Don't Want To\0" "\0" "\0" "\0" "Adding Randomly Mispeled Words Into Text\0" "\0" "\0" "\0" "Spawning Your_Characters01\0" "\0" "Checking Anti-Camp Radius\0" "\0" "\0" "Creating Randomly Generated Feature\0" "Look Out Behind You\0" "Doing Something You Don't Wanna Know About\0" "\0" "Does Anyone Actually Read This\?\0" "Preparing to Spin You Around Rapidly\0" "\0" "\0" "\0" "Have You Tried Batwing Crunchies Cereal\?\0" "\0" "\0" "\0" "Don't Panic\0" "You Have Gotten Better At Loading! (13)\0" "Delivering the Lion Meat to Halas\0" "\0" "\0" "In The Grey, No One Can Hear You Scream\0" "Why Do Clerics Always Burn the Bread\?\0" "\0" "\0" "Bristlebane Was Here\0" "\0" "\0" "\0" "Wonder If Phinegal Autropos Tires of Seafood\?\0" "\0" "\0" "Isn't It About Time You Washed Your Armor\?\0" "\0" "Ruining My Own Lands\0" "\0" "\0" "\0" "Oiling Clockworks\0" "\0" "\0" "DING!\0" "\0" "\0" "Buy:LurN Tu Tok liK Da OgUr iN Ayt DaYz by OG\0" "\0" "\0" "Now Spawning Fippy_Darkpaw_432,326,312\0" "\0" "Always Frisky Kerrans <AFK>\0" "Looking For Graphics <LFG>\0" "\0" "Teaching Snakes to Kick\0" "Refreshing Death Touch Ammunition\0" "\0" "\0" "Adding Vanilla Flavor to Ice Giants\0" "Dusting Off Spellbooks\0" "\0" "Sharpening Claws\0" "\0" "\0" "\0" "Sharpening Swords\0" "\0" "\0" "Stringing Bows\0" "\0" "If You Squeeze Dark Elves You Don't Get Wine\0" "\0" "\0" "\0" "Warning: Half Elves Are Now .49999 Elves.\0" "\0" "\0" "Starching High Elf Robes\0" "\0" "\0" "\0" "Sanding Wood Elves... now 32% smoother.\0" "Have You Hugged An Iksar Today\?\0" "Hiding Catnip From Vah Shir\0" "Polishing Erudite Foreheads\0" "Filling Halflings With Pie\0" "\0" "Whacking Trolls With Ugly Stick\0" "Looking Up Barbarian Kilts\0" "\0" "Ensuring Gnomes Are Still Short\0" "Stupidificationing Ogres\0" "\0" "\0"; }   // 0x005ff788 .data, 1808 B no definition of ours covered (after ?g_0x005ff784@@3EA); typed (text)
extern "C" {  }   // 0x0063b33c zero-fill, 28 B no definition of ours covered (after ?g_0x0063b338@@3HA)
#pragma bss_seg(".datz$0063b33c")
extern "C" { unsigned char g_0x0063b33c[4]; }   // 0x0063b33c zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$0063b340")
extern "C" { unsigned char EQ_Main_c_tiEmpty[24]; }   // 0x0063b340 EQ_Main_c_tiEmpty: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); its chain follows EQ_Main's own functions (ProcessButton 0x00471a6a, CalcOffense 0x00471236 ...) zero-fill: placed by its section name; its own symbol, split from g_0x0063b33c
#pragma bss_seg()
extern "C" {  }   // 0x00795604 zero-fill, 72 B no definition of ours covered (after ?g_0x00795600@@3HA)
#pragma bss_seg(".datz$00795604")
extern "C" { unsigned char g_0x00795604[72]; }   // 0x00795604 zero-fill: placed by its section name
#pragma bss_seg()
