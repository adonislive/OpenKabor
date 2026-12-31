// EQMissile_data.cpp -- EQMissile's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// C names stored in .rdata: extern const inside extern "C" so each lands in .rdata like the binary
// (a C name carries no type or const); type = the one most referencing files declare (tie -> the lowest-address file).
extern "C" {
__declspec(selectany) extern const int g_0x005e8d3c = 1135542272;   // 0x005e8d3c .rdata; from 0x00503582, 0x00509e09; RC: declared float / int; int in 1 of 2 files (tie -> lowest-address referencer); MC 1 of 2 tie
}
// .rdata constants a caller declared without const: the caller now declares extern const T g, so
// its name is ?g@@3<T>B; extern const gives the definition external linkage and puts it in .rdata; the value is the binary's.
__declspec(selectany) extern const double g_0x005e8d20 = 0.7;   // 0x005e8d20 .rdata (bytes 666666666666e63f); ?g_0x005e8d20@@3NB; from 0x00502540
// .rdata float constants a caller declared int and read as *(float*)&g (DR1F): the caller now declares
// extern const float g and reads g, so the name is ?g@@3MB; extern const puts the definition in .rdata; the value is the binary's.
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
struct EQMissile;
#pragma bss_seg(".datz$007f94a4")
extern "C" { EQMissile* g_0x007f94a4; }   // 0x007f94a4 zero-fill: placed by its section name (g_pMissileList, EQMissile.h)
#pragma bss_seg()
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) char string_XYZHVPFHVXYZLVZ00[84] = "XYZ=%1.3f, %1.3f, %1.3f H=%3.1f VP=%3.1f FH=%1.3f VXYZ=%1.4f, %1.4f, %1.4f LVZ=0.0\0"; }   // 0x0060e3f4 .data, 84 B (of the 88 B no definition of ours covered, after ?g_0x0060e3d0@@3PADA); typed (text)
extern "C" { __declspec(selectany) int g_0x0060e448 = -1; }   // 0x0060e448 .data, 4 B (the last 4 of the 88 B at 0x0060e3f4); split: int
