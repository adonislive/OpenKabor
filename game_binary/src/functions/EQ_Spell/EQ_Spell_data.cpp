// EQ_Spell_data.cpp -- EQ_Spell's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// C names whose callers disagree on the type but all use a built-in of one size; a C name carries
// no type, so the definition takes the type most referencing files declare (tie -> the lowest-address referencing file).
extern "C" {
#pragma bss_seg(".datz$006ec6e0")
extern "C" { int g_0x006ec6e0; }   // 0x006ec6e0 zero-fill: placed by its section name
#pragma bss_seg()
}
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled names the earlier groups held back: C++ type from the decoration; a C name carries no type,
// so its largest declared builtin type is used, any pointer (also function pointers) as void*.
struct SpellParticleRecord;   // EQ_Spell.h
#pragma bss_seg(".datz$006ec6dc")
SpellParticleRecord* g_0x006ec6dc;   // 0x006ec6dc zero-fill: placed by its section name; the spell particle table (SpellsNew.eff, loaded by 0x004d77a6)
#pragma bss_seg()
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x0063dec8 .data zero-fill, 4 bytes to the next named address; _g_0x0063dec8; reached at 1 address(es); from 0x004a3237, 0x004d6b40, 0x004d77a6, 0x004d796b
#pragma bss_seg(".datz$0063dec8")
extern "C" { char g_0x0063dec8[4]; }   // 0x0063dec8 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063decc")
int g_0x0063decc;   // 0x0063decc zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795300 .data zero-fill, 256 bytes to the next named address; _g_0x00795300; reached at 7 address(es); from 0x004d7397, 0x0052bcb0
#pragma bss_seg(".datz$00795300")
extern "C" { char g_0x00795300[256]; }   // 0x00795300 zero-fill: placed by its section name
#pragma bss_seg()
// Stored C-name buffers / strings used by address: a C name carries no type; the datum runs to the next
// spelled address with the binary's bytes.
// Strings the callers once spelled const but the binary keeps writable in .data: callers now spell
// extern char g[]; the datum runs to the next spelled address with the binary's bytes.
__declspec(selectany) char strings_UnknownSpell[100] = "Unknown Spell\0" "\0" "\0" "Group\0" "\0" "\0" "PCLOUD6\0" "PCLOUD5\0" "PCLOUD4\0" "PCLOUD3\0" "PCLOUD2\0" "PCLOUD1\0" "PCLOUD0\0" "I_SNOWFLAKESPRITE\0" "\0";   // 0x00608d8c .data, 100 bytes to the next named address; ?strings_UnknownSpell (0x00608d8c)@@3PADA; from 0x004d6b40; typed (text)
// Stored arrays the callers already spell as arrays: each runs to the next named address with
// the binary's bytes.
__declspec(selectany) int g_0x00608ce0[3] = {0x0,0x0,-0x40800000};   // 0x00608ce0 .data, 12 bytes to the next named address; ?g_0x00608ce0@@3PAHA; from 0x004d7397
// Stored strings / tables the earlier filters left: callers now spell extern T g[]; each runs to the
// next named address with the binary's bytes.
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x0063ded0 zero-fill, 170304 B no definition of ours covered (after ?g_0x0063decc@@3HA)
#pragma bss_seg(".datz$0063ded0")
extern "C" { unsigned char g_0x0063ded0[170304]; }   // 0x0063ded0 zero-fill: placed by its section name
#pragma bss_seg()
