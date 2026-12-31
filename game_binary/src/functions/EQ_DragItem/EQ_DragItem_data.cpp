extern "C" unsigned char g_0x007d026c[];   // container of the data around 0x007d026c
extern "C" unsigned char g_0x007d0268[];   // container of the data around 0x007d0268
extern "C" unsigned char g_0x007d0270[];   // container of the data around 0x007d0270
extern "C" unsigned char g_0x007d0264[];   // container of the data around 0x007d0264
extern "C" unsigned char g_0x007d0274[];   // container of the data around 0x007d0274
// EQ_DragItem_data.cpp -- EQ_DragItem's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled names inside another name's range or a declared table: the callers compile identical only as
// separate variables (measured: one table + element macros changed EQ_DragItem::draw, 4344 -> 4379 B), so each is its own datum.
extern "C" {  }   // 0x00795e2c .data zero-fill; _g_0x00795e2c; from 0x0044c2fe (callers declare: EQ_Image*)
#pragma bss_seg(".datz$00795e2c")
extern "C" { void* g_0x00795e2c; }   // 0x00795e2c zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795e30 .data zero-fill; _g_0x00795e30; from 0x0044c2fe (callers declare: EQ_Image*)
#pragma bss_seg(".datz$00795e30")
extern "C" { void* g_0x00795e30; }   // 0x00795e30 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795e34 .data zero-fill; _g_0x00795e34; from 0x0044c2fe (callers declare: EQ_Image*)
#pragma bss_seg(".datz$00795e34")
extern "C" { void* g_0x00795e34; }   // 0x00795e34 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795e38 .data zero-fill; _g_0x00795e38; from 0x0044c2fe (callers declare: EQ_Image*)
#pragma bss_seg(".datz$00795e38")
extern "C" { void* g_0x00795e38; }   // 0x00795e38 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0079735c .data zero-fill; _g_0x0079735c; from 0x0044c2fe (callers declare: EQ_Image*)
#pragma bss_seg(".datz$0079735c")
extern "C" { void* g_0x0079735c; }   // 0x0079735c zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled names the earlier groups held back: C++ type from the decoration; a C name carries no type,
// so its largest declared builtin type is used, any pointer (also function pointers) as void*.
extern "C" {  }   // 0x0079573c .data zero-fill; _g_0x0079573c; from 0x0044bda4, 0x0044c2fe (callers declare: EQ_Image*; ImgClass_0x0044fc9b*)
#pragma bss_seg(".datz$0079573c")
extern "C" { void* g_0x0079573c; }   // 0x0079573c zero-fill: placed by its section name
#pragma bss_seg()
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) char strings_DragItem02Bmp[32] = "DragItem02.bmp\0" "\0" "DragItem03.bmp\0"; }   // 0x005fec94 .data, 32 B no definition of ours covered (after ?g_0x005fec84@@3PADA); typed (text)
extern "C" {  }   // 0x00795740 zero-fill, 20 B no definition of ours covered (after _g_0x0079573c)
#pragma bss_seg(".datz$00795740")
extern "C" { unsigned char g_0x00795740[20]; }   // 0x00795740 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795e3c zero-fill, 300 B no definition of ours covered (after _g_0x00795e38)
#pragma bss_seg(".datz$00795e3c")
extern "C" { unsigned char g_0x00795e3c[300]; }   // 0x00795e3c zero-fill: placed by its section name
#pragma bss_seg()
// Data placement (packfix.py): containers for data at addresses that are not multiples of 4
extern "C" {  }   // 0x007d0264..0x007d0268
#pragma bss_seg(".datz$007d0264")
extern "C" { unsigned char g_0x007d0264[4]; }   // 0x007d0264 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007d0268..0x007d026c
#pragma bss_seg(".datz$007d0268")
extern "C" { unsigned char g_0x007d0268[4]; }   // 0x007d0268 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007d026c..0x007d0270
#pragma bss_seg(".datz$007d026c")
extern "C" { unsigned char g_0x007d026c[4]; }   // 0x007d026c zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007d0270..0x007d0274
#pragma bss_seg(".datz$007d0270")
extern "C" { unsigned char g_0x007d0270[4]; }   // 0x007d0270 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007d0274..0x007d0278
#pragma bss_seg(".datz$007d0274")
extern "C" { unsigned char g_0x007d0274[4]; }   // 0x007d0274 zero-fill: placed by its section name
#pragma bss_seg()
