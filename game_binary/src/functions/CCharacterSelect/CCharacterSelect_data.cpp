// CCharacterSelect_data.cpp -- CCharacterSelect's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// C names stored in .rdata: extern const inside extern "C" so each lands in .rdata like the binary
// (a C name carries no type or const); type = the one most referencing files declare (tie -> the lowest-address file).
extern "C" {
}
// .rdata constants a caller declared without const: the caller now declares extern const T g, so
// its name is ?g@@3<T>B; extern const gives the definition external linkage and puts it in .rdata; the value is the binary's.
__declspec(selectany) extern const float g_0x005e44c0 = 140.0f;   // 0x005e44c0 .rdata (bytes 00 00 0c 43); ?g_0x005e44c0@@3MB; from 0x0040f858 SetLoadZonePlayerLocation (SetYon; caller was extern float)
// .rdata float constants a caller declared int and read as *(float*)&g (DR1F): the caller now declares
// extern const float g and reads g, so the name is ?g@@3MB; extern const puts the definition in .rdata; the value is the binary's.
__declspec(selectany) extern const float g_0x005e44b8 = 684.0f;   // 0x005e44b8 .rdata (bytes 00002b44); ?g_0x005e44b8@@3MB; from 0x0040f0d9
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
#pragma bss_seg(".datz$0079897c")
int g_0x0079897c;   // 0x0079897c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f7c98")
int g_0x007f7c98;   // 0x007f7c98 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f7c9c")
int g_0x007f7c9c;   // 0x007f7c9c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f7ca0")
int g_0x007f7ca0;   // 0x007f7ca0 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f7ca4")
int g_0x007f7ca4;   // 0x007f7ca4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f7ca8")
int g_0x007f7ca8;   // 0x007f7ca8 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f7cac")
int g_0x007f7cac;   // 0x007f7cac zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f7c84")
int g_0x007f7c84;   // 0x007f7c84 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f7c88")
int g_0x007f7c88;   // 0x007f7c88 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f7c8c")
int g_0x007f7c8c;   // 0x007f7c8c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f7c90")
int g_0x007f7c90;   // 0x007f7c90 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007f7c94")
int g_0x007f7c94;   // 0x007f7c94 zero-fill: placed by its section name
#pragma bss_seg()
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) char string_Load2S3d[12] = "load2.s3d\0" "\0"; }   // 0x005fc554 .data, 12 B no definition of ours covered (after ?g_0x005fc53c@@3PADA); typed (text)
extern "C" {  }   // 0x007f7cb0 zero-fill, 6096 B no definition of ours covered (after ?g_0x007f7cac@@3HA)
#pragma bss_seg(".datz$007f7cb0")
extern "C" { unsigned char g_0x007f7cb0[6096]; }   // 0x007f7cb0 zero-fill: placed by its section name
#pragma bss_seg()
