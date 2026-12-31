extern "C" unsigned char g_0x00799b90[];   // container of the data around 0x00799b90
extern "C" unsigned char g_0x007cd64c[];   // container of the data around 0x007cd64c
// EQ_TextIO_data.cpp -- EQ_TextIO's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
#pragma bss_seg(".datz$0063b38c")
int g_0x0063b38c;   // 0x0063b38c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00809430")
int g_0x00809430;   // 0x00809430 zero-fill: placed by its section name
#pragma bss_seg()
// Stored .data strings (DSTR): the bytes are the binary's, up to and including the NUL.
// Names used by several classes: most referencing objects, tie -> lowest-address referencer.
__declspec(selectany) int g_0x00602240 = 11;   // 0x00602240 .data stored; ?g_0x00602240@@3HA; from 0x0049a6e7, 0x0054050c
__declspec(selectany) int g_0x006256e8 = 320;   // 0x006256e8 .data stored; ?g_0x006256e8@@3HA; from 0x00499ec2, 0x0049a6e7, 0x0049ba35, 0x004acc0f
#pragma bss_seg(".datz$007cf260")
extern "C" { int g_0x007cf260; }   // 0x007cf260 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cf278")
int g_0x007cf278;   // 0x007cf278 zero-fill: placed by its section name
#pragma bss_seg()
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled names inside another name's range or a declared table: the callers compile identical only as
// separate variables (measured: one table + element macros changed EQ_DragItem::draw, 4344 -> 4379 B), so each is its own datum.
extern "C" {  }   // 0x00795754 .data zero-fill; _g_0x00795754; from 0x0049a6e7 (callers declare: EQ_Image_v*)
#pragma bss_seg(".datz$00795754")
extern "C" { void* g_0x00795754; }   // 0x00795754 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795758 .data zero-fill; _g_0x00795758; from 0x0049a6e7 (callers declare: EQ_Image_v*)
#pragma bss_seg(".datz$00795758")
extern "C" { void* g_0x00795758; }   // 0x00795758 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0079575c .data zero-fill; _g_0x0079575c; from 0x0049a6e7 (callers declare: EQ_Image_v*)
#pragma bss_seg(".datz$0079575c")
extern "C" { void* g_0x0079575c; }   // 0x0079575c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007986b4")
int g_0x007986b4;   // 0x007986b4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007b9640")
int g_0x007b9640;   // 0x007b9640 zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled names the earlier groups held back: C++ type from the decoration; a C name carries no type,
// so its largest declared builtin type is used, any pointer (also function pointers) as void*.
extern "C" {  }   // 0x007cf274 .data zero-fill; _g_0x007cf274; from 0x0049bc70, 0x0049bca4, 0x0049bd27, 0x0049be12 ... (callers declare: char*; int; unsigned int)
#pragma bss_seg(".datz$007cf274")
extern "C" { void* g_0x007cf274; }   // 0x007cf274 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007cf27c .data zero-fill; _g_0x007cf27c; from 0x0049bd27, 0x0049be12, 0x005264cf, 0x00528318 (callers declare: char*; int; unsigned int)
#pragma bss_seg(".datz$007cf27c")
extern "C" { void* g_0x007cf27c; }   // 0x007cf27c zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007cf284 .data zero-fill; _g_0x007cf284; from 0x0049bc70, 0x0049bd27, 0x0049be12, 0x005264cf ... (callers declare: char*; int; unsigned int)
#pragma bss_seg(".datz$007cf284")
extern "C" { void* g_0x007cf284; }   // 0x007cf284 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809444 .data zero-fill; _g_0x00809444; from 0x00470e08, 0x00498fef, 0x00499282 (callers declare: int; int*; void*)
#pragma bss_seg(".datz$00809444")
extern "C" { void* g_0x00809444; }   // 0x00809444 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809454 .data zero-fill; _g_0x00809454; from 0x00470e08, 0x00498fef, 0x00499282, 0x0049a6e7 ... (callers declare: int; int*; void*)
#pragma bss_seg(".datz$00809454")
extern "C" { void* g_0x00809454; }   // 0x00809454 zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x00799d8d .data zero-fill, 128003 bytes to the next named address; _g_0x00799d8d; reached at 2 address(es); from 0x0049b7c6, 0x0054050c
#pragma bss_seg(".datz$007b9190")
int g_0x007b9190;   // 0x007b9190 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007b91f4")
int g_0x007b91f4;   // 0x007b91f4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007b9258")
short g_0x007b9258;   // 0x007b9258 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007cd64e .data zero-fill, 2 bytes to the next named address; _g_0x007cd64e; reached at 1 address(es); from 0x0049992a, 0x00499ec2, 0x0049b88e, 0x0049b929 ...
extern "C" {  }   // 0x007cf280 .data zero-fill, 4 bytes to the next named address; _g_0x007cf280; reached at 1 address(es); from 0x0049bc70, 0x0049bd27, 0x0049be12, 0x005264cf ...
#pragma bss_seg(".datz$007cf280")
extern "C" { char g_0x007cf280[4]; }   // 0x007cf280 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007cf288 .data zero-fill, 4 bytes to the next named address; _g_0x007cf288; reached at 1 address(es); from 0x0049bc70, 0x0049bd27, 0x005264cf, 0x00528318
#pragma bss_seg(".datz$007cf288")
extern "C" { char g_0x007cf288[4]; }   // 0x007cf288 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0080944c .data zero-fill, 4 bytes to the next named address; _g_0x0080944c; reached at 1 address(es); from 0x00453e94, 0x00454aa1, 0x00470e08, 0x004968ee ...
#pragma bss_seg(".datz$0080944c")
extern "C" { char g_0x0080944c[4]; }   // 0x0080944c zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809450 .data zero-fill, 4 bytes to the next named address; _g_0x00809450; reached at 1 address(es); from 0x004891d5, 0x00498fef, 0x00499282, 0x0049a6e7 ...
#pragma bss_seg(".datz$00809450")
extern "C" { char g_0x00809450[4]; }   // 0x00809450 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809458 .data zero-fill, 4 bytes to the next named address; _g_0x00809458; reached at 1 address(es); from 0x004490ef, 0x00454aa1, 0x00498fef, 0x00499282 ...
#pragma bss_seg(".datz$00809458")
extern "C" { char g_0x00809458[4]; }   // 0x00809458 zero-fill: placed by its section name
#pragma bss_seg()
// Strings the callers once spelled const but the binary keeps writable in .data: callers now spell
// extern char g[]; the datum runs to the next spelled address with the binary's bytes.
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) int g_0x006256ec[3] = {0, 640, 480}; }   // 0x006256ec .data, 12 B: the three ints of the 268 B no definition of ours covered (after ?g_0x006256e8@@3HA); split by field: int[3] (an all-zero int alone is put in .bss, measured)
extern "C" { __declspec(selectany) char string_EqgameExe[256] = "eqgame.exe\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0" "\0"; }   // 0x006256f8 .data, 256 B (field of the 268 B at 0x006256ec); split by field: text
extern "C" {  }   // 0x0063b390 zero-fill, 20 B no definition of ours covered (after ?g_0x0063b38c@@3HA)
#pragma bss_seg(".datz$0063b390")
extern "C" { unsigned char CRaid_c_tiEmpty[20]; }   // 0x0063b390 CRaid's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007b9194 zero-fill, 96 B no definition of ours covered (after ?g_0x007b9190@@3HA)
#pragma bss_seg(".datz$007b9194")
extern "C" { unsigned char g_0x007b9194[36]; }   // 0x007b9194 zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$007b91b8")
extern "C" { unsigned char g_0x007b91b8[60]; }   // 0x007b91b8 zero-fill: placed by its section name; its own symbol, split from g_0x007b9194
#pragma bss_seg()
extern "C" {  }   // 0x007b91f8 zero-fill, 96 B no definition of ours covered (after ?g_0x007b91f4@@3HA)
#pragma bss_seg(".datz$007b91f8")
extern "C" { unsigned char g_0x007b91f8[96]; }   // 0x007b91f8 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007b925c zero-fill, 996 B no definition of ours covered (after ?g_0x007b9258@@3FA)
#pragma bss_seg(".datz$007b925c")
extern "C" { unsigned char g_0x007b925c[996]; }   // 0x007b925c zero-fill: placed by its section name
#pragma bss_seg()
