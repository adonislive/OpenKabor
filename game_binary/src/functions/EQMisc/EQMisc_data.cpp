extern "C" unsigned char g_0x007d0304[];   // container of the data around 0x007d0304
extern "C" unsigned char g_0x007d02f0[];   // container of the data around 0x007d02f0
// EQMisc_data.cpp -- EQMisc's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// 0x00786fd4 (?g_0x00786fd4@@3HA, from 0x004f35e5) left undefined: inside int g_0x00786fd0[55] (0x004f3662 RandNbr)
#pragma bss_seg(".datz$0078bcc0")
extern "C" { int g_0x0078bcc0; }   // 0x0078bcc0 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0078bcc4")
int g_0x0078bcc4;   // 0x0078bcc4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0078bcc8")
int g_0x0078bcc8;   // 0x0078bcc8 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0078bcd0")
extern "C" { int g_0x0078bcd0; }   // 0x0078bcd0 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0078bcec")
int g_0x0078bcec;   // 0x0078bcec zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0078bcf0")
extern "C" { int g_0x0078bcf0; }   // 0x0078bcf0 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0078bcf4")
extern "C" { int g_0x0078bcf4; }   // 0x0078bcf4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0078bcf8")
extern "C" { int g_0x0078bcf8; }   // 0x0078bcf8 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0078bcfc")
extern "C" { int g_0x0078bcfc; }   // 0x0078bcfc zero-fill: placed by its section name
#pragma bss_seg()
// 0x00806114 (?g_0x00806114@@3HA, from 0x004f8ee3) left undefined: an _itoa output buffer (passed by address) -- its size is not an int's
#pragma bss_seg(".datz$00807dd8")
int g_0x00807dd8;   // 0x00807dd8 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00809484")
extern "C" { unsigned char g_0x00809484; }   // 0x00809484 zero-fill: placed by its section name
#pragma bss_seg()
// Stored .data: the initial value is the binary's bytes at the address.
extern "C" { __declspec(selectany) int g_0x0060b628 = 94; }   // 0x0060b628 (5e 00 00 00); _g_0x0060b628; from 0x004f1d6b getnextfield (best guess: null_0000005Eh_0060b628)
// Names used by several classes: most referencing objects, tie -> lowest-address referencer.
#pragma bss_seg(".datz$0063d6b0")
class CSoulmarkWnd; extern "C" { CSoulmarkWnd* g_0x0063d6b0; }   // g_pSoulmarkWnd; 0x0063d6b0 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cf1e0")
extern "C" { int g_0x007cf1e0; }   // 0x007cf1e0 zero-fill: placed by its section name
#pragma bss_seg()
// 0x007d01e8-0x007d0253: the three /hitsmode sets (EQMisc.h: HitsMode MyHits / OtherHitsMe / OtherHitsOther), nine ints each;
// do_hitsmode 0x00500373 sets and saves them, CEverQuest::CEverQuest 0x005264cf loads them. Each int is defined under its own
// name, placed by its section name; the files that read them declare each set's first int as a HitsMode.
extern "C" {
#pragma bss_seg(".datz$007d01e8")
extern "C" { int g_0x007d01e8; }   // 0x007d01e8 zero-fill: placed by its section name (moved here from CEverQuest::ReportSuccessfulHit 0x005297d2)
#pragma bss_seg()
#pragma bss_seg(".datz$007d01ec")
extern "C" { int g_0x007d01ec; }   // 0x007d01ec zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d01f0")
extern "C" { int g_0x007d01f0; }   // 0x007d01f0 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d01f4")
extern "C" { int g_0x007d01f4; }   // 0x007d01f4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d01f8")
extern "C" { int g_0x007d01f8; }   // 0x007d01f8 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d01fc")
extern "C" { int g_0x007d01fc; }   // 0x007d01fc zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d0200")
extern "C" { int g_0x007d0200; }   // 0x007d0200 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d0204")
extern "C" { int g_0x007d0204; }   // 0x007d0204 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d0208")
extern "C" { int g_0x007d0208; }   // 0x007d0208 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d020c")
extern "C" { int g_0x007d020c; }   // 0x007d020c zero-fill: placed by its section name (moved here from CEverQuest::ReportSuccessfulHit 0x005297d2)
#pragma bss_seg()
#pragma bss_seg(".datz$007d0210")
extern "C" { int g_0x007d0210; }   // 0x007d0210 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d0214")
extern "C" { int g_0x007d0214; }   // 0x007d0214 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d0218")
extern "C" { int g_0x007d0218; }   // 0x007d0218 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d021c")
extern "C" { int g_0x007d021c; }   // 0x007d021c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d0220")
extern "C" { int g_0x007d0220; }   // 0x007d0220 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d0224")
extern "C" { int g_0x007d0224; }   // 0x007d0224 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d0228")
extern "C" { int g_0x007d0228; }   // 0x007d0228 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d022c")
extern "C" { int g_0x007d022c; }   // 0x007d022c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d0230")
extern "C" { int g_0x007d0230; }   // 0x007d0230 zero-fill: placed by its section name (moved here from CEverQuest::ReportSuccessfulHit 0x005297d2)
#pragma bss_seg()
#pragma bss_seg(".datz$007d0234")
extern "C" { int g_0x007d0234; }   // 0x007d0234 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d0238")
extern "C" { int g_0x007d0238; }   // 0x007d0238 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d023c")
extern "C" { int g_0x007d023c; }   // 0x007d023c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d0240")
extern "C" { int g_0x007d0240; }   // 0x007d0240 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d0244")
extern "C" { int g_0x007d0244; }   // 0x007d0244 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d0248")
extern "C" { int g_0x007d0248; }   // 0x007d0248 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d024c")
extern "C" { int g_0x007d024c; }   // 0x007d024c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007d0250")
extern "C" { int g_0x007d0250; }   // 0x007d0250 zero-fill: placed by its section name
#pragma bss_seg()
}
// Names whose callers declare them inside a multi-line list or block; a name used by several
// classes goes to the class with the most referencing objects, a tie to the class of the lowest-address referencer.
extern "C" {
#pragma bss_seg(".datz$0078bcd4")
extern "C" { float g_0x0078bcd4; }   // 0x0078bcd4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0078bcd8")
extern "C" { float g_0x0078bcd8; }   // 0x0078bcd8 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0078bcdc")
extern "C" { float g_0x0078bcdc; }   // 0x0078bcdc zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0078bce0")
extern "C" { float g_0x0078bce0; }   // 0x0078bce0 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0078bce4")
extern "C" { float g_0x0078bce4; }   // 0x0078bce4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0078bce8")
extern "C" { float g_0x0078bce8; }   // 0x0078bce8 zero-fill: placed by its section name
#pragma bss_seg()
}
// Short strings whose callers declare them int: the whole string + NUL lies inside the 4 bytes, so an
// int with the binary's 4 bytes owns all of it (the comment shows the text).
__declspec(selectany) int g_0x0060c998 = 7546147;   // 0x0060c998; the bytes are the string "#%s"; from 0x004f8754; SF
__declspec(selectany) int g_0x0060c9cc = 8236;   // 0x0060c9cc; the bytes are the string ", "; from 0x004f8ee3; SF
__declspec(selectany) int g_0x0060daac = 4671816;   // 0x0060daac; the bytes are the string "HIG"; from 0x004ff0b3; SF
// .rdata constants a caller declared without const: the caller now declares extern const T g, so
// its name is ?g@@3<T>B; extern const gives the definition external linkage and puts it in .rdata; the value is the binary's.
__declspec(selectany) extern const float g_0x005e8cbc = 42.0f;   // 0x005e8cbc .rdata (bytes 00002842); ?g_0x005e8cbc@@3MB; from 0x004f20db
__declspec(selectany) extern const float g_0x005e8d08 = 0.0027777778f;   // 0x005e8d08 .rdata (bytes 610b363b); ?g_0x005e8d08@@3MB; from 0x004f3887
__declspec(selectany) extern const float g_0x005e8d0c = 511.5f;   // 0x005e8d0c .rdata (bytes 00c0ff43); ?g_0x005e8d0c@@3MB; from 0x004f3887
// .rdata float constants a caller declared int and read as *(float*)&g (DR1F): the caller now declares
// extern const float g and reads g, so the name is ?g@@3MB; extern const puts the definition in .rdata; the value is the binary's.
// Zero-filled names inside another name's range or a declared table: the callers compile identical only as
// separate variables (measured: one table + element macros changed EQ_DragItem::draw, 4344 -> 4379 B), so each is its own datum.
#pragma bss_seg(".datz$00786fc8")
extern "C" { int g_0x00786fc8; }   // 0x00786fc8 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00786fd4")
int g_0x00786fd4;   // 0x00786fd4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0079858c")
extern "C" { int g_0x0079858c; }   // 0x0079858c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798594")
extern "C" { int g_0x00798594; }   // 0x00798594 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00799678")
extern "C" { int g_0x00799678; }   // 0x00799678 zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x007849d0 .data zero-fill, 9720 bytes to the next named address; _g_0x007849d0; reached at 6 address(es); from 0x00500dbf, 0x00501483
#pragma bss_seg(".datz$007849d0")
extern "C" { char g_0x007849d0[9720]; }   // 0x007849d0 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00786fd0 .data zero-fill, 4 bytes to the next named address; _g_0x00786fd0; reached at 1 address(es); from 0x004f35e5, 0x004f3662
#pragma bss_seg(".datz$00786fd0")
extern "C" { char g_0x00786fd0[4]; }   // 0x00786fd0 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007870c0 .data zero-fill, 9728 bytes to the next named address; _g_0x007870c0; reached at 7 address(es); from 0x00500dbf, 0x00501483
#pragma bss_seg(".datz$007870c0")
extern "C" { char g_0x007870c0[9728]; }   // 0x007870c0 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007896c0 .data zero-fill, 9720 bytes to the next named address; _g_0x007896c0; reached at 6 address(es); from 0x00500dbf, 0x00501483
#pragma bss_seg(".datz$007896c0")
extern "C" { char g_0x007896c0[9720]; }   // 0x007896c0 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0078bcb8 .data zero-fill, 8 bytes to the next named address; _g_0x0078bcb8; reached at 2 address(es); from 0x004eefd6, 0x004f25a7, 0x004f2672
#pragma bss_seg(".datz$0078bcb8")
extern "C" { char g_0x0078bcb8[8]; }   // 0x0078bcb8 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00799760")
extern "C" { int g_0x00799760; }   // 0x00799760 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007ce45c .data zero-fill, 3136 bytes to the next named address; _g_0x007ce45c; reached at 5 address(es); from 0x00413439, 0x004f847d, 0x004f8531, 0x004f85c1 ...
#pragma bss_seg(".datz$007ce45c")
extern "C" { char g_0x007ce45c[3136]; }   // 0x007ce45c zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007f7c80 .data zero-fill, 4 bytes to the next named address; _g_0x007f7c80; reached at 7 address(es); from 0x0040f0d9, 0x004f1e5b, 0x004f2afa, 0x00524560 ...
#pragma bss_seg(".datz$007f7c80")
extern "C" { char g_0x007f7c80[4]; }   // 0x007f7c80 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007f9c58 .data zero-fill, 56 bytes to the next named address; _g_0x007f9c58; reached at 1 address(es); from 0x004f7ea2, 0x0054be47
#pragma bss_seg(".datz$007f9c58")
extern "C" { char g_GrammarRules[56]; }   // 0x007f9c58 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00806114")
int g_0x00806114;   // 0x00806114 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x008092d0 .data zero-fill, 8 bytes to the next named address; _g_0x008092d0; reached at 2 address(es); from 0x004f35c7, 0x00559c87
#pragma bss_seg(".datz$008092d0")
extern "C" { char g_0x008092d0[8]; }   // 0x008092d0 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00786fcc")
extern "C" { int g_0x00786fcc; }   // 0x00786fcc zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cf09c")
char g_0x007cf09c;   // 0x007cf09c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$007cf0dc")
extern "C" { int g_0x007cf0dc; }   // 0x007cf0dc zero-fill: placed by its section name
#pragma bss_seg()
// GFX DLL entry slots: the dllimport files call through __imp__g_0x..., the Init files write the same
// symbol spelled extern C _imp__g_0x...; one zero-filled slot each (filled at run time).
extern "C" {  }   // 0x007f97e0 .bss zero-fill slot; __imp__g_0x007f97e0; from 0x004b166d, 0x004d7397, 0x004fabac ...
#pragma bss_seg(".datz$007f97e0")
extern "C" { int _imp__g_0x007f97e0; }   // 0x007f97e0 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007f995c .bss zero-fill slot; __imp__g_0x007f995c; from 0x004a3011, 0x004fabac, 0x004faf6c ...
#pragma bss_seg(".datz$007f995c")
extern "C" { int _imp__g_0x007f995c; }   // 0x007f995c zero-fill: placed by its section name
#pragma bss_seg()
// Tables the callers once spelled as their first element: callers now spell extern T g[]; the
// table runs to the next spelled address with the binary's bytes.
extern "C" { __declspec(selectany) int g_0x0060b0ac[13] = {0x0,0x1,0x1,0x1,0x1,0x1,0x1,0x1,0x1,0x1,0x1,0x1,0x1}; }   // 0x0060b0ac .data, 52 bytes to the next named address; _g_0x0060b0ac; from 0x004ef555
__declspec(selectany) int g_0x0060b0e4[337] = {0x1,0xa,0x1,0xf,0x14,0x14,0xa,0xf,0x19,0xf,0xf,0xa,0x14,0xf,0x1e,0x5,0x14,0x1,0x23,0x23,0x17,0x19,0x23,0x14,0x14,0x14,0x23,0x14,0xa,0x14,0x19,0x1e,0x1,0x1,0x19,0x1,0xa,0x19,0x19,0x19,0xa,0x19,0x1e,0x19,0xa,0x19,0xf,0xf,0x1,0xf,0xf,0x1e,0x1e,0xf,0xf,0x1e,0x1e,0x14,0x19,0x1e,0xa,0xa,0x19,0xa,0x1,0x14,0x14,0x19,0xa,0x14,0x1e,0xf,0xf,0x19,0x19,0x19,0xd,0x14,0x19,0x1,0x5,0x14,0x1e,0xf,0x1e,0xf,0xf,0x19,0x19,0x19,0xd,0x14,0x19,0x5,0x1,0x14,0x1e,0xf,0x1e,0x14,0x19,0xf,0xa,0xa,0x19,0xa,0xf,0x19,0x19,0x1e,0x1,0x14,0x1e,0xf,0xa,0x14,0x14,0x14,0xa,0xf,0x14,0x14,0x14,0x1,0x19,0x19,0x1e,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0xc,0xc,0xc,0xc,0xc,0xc,0xc,0xc,0xc,0xc,0xc,0xc,0xc,0xc,0x19,0x1e,0x1e,0xf,0xf,0x1e,0xf,0x1e,0x1e,0x1e,0xf,0x14,0x1e,0x1e,0xf,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0xf,0xf,0x14,0x14,0xf,0x14,0x14,0xf,0x14,0xf,0xf,0xf,0xf,0x14,0x14,0x14,0xf,0xf,0xf,0x14,0xa,0xf,0xa,0xa,0xa,0xa,0xa,0xa,0xa,0xa,0xa,0xf,0xf,0xf,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x1,0xc,0x1e,0x1e,0xf,0xf,0xc,0xf,0x1e,0xc,0xc,0xf,0x14,0xc,0x1e,0xf,0xf,0xf,0xf,0xf,0xf,0xf,0xf,0xf,0xf,0xf,0xf,0x1,0xf,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x14,0x1e,0x1e,0x1e,0x1e,0x1e,0x1e,0x1e,0x1e,0x1e,0x1e,0x1e,0x1e,0x1e,0x1e,0x28,0x28,0x28,0x28,0x28,0x28,0x28,0x28,0x28,0x28,0x28,0x28,0x28,0x28,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x63,0x1};   // 0x0060b0e4 .data, 1348 bytes to the next named address; ?g_0x0060b0e4@@3PAHA; from 0x004ef555
// Stored int scalars held as used by address: int g = the binary value.
__declspec(selectany) int g_0x0060b0e0 = 0x1;   // 0x0060b0e0 .data; ?g_0x0060b0e0@@3HA; from 0x004ef555
// link duplicates, data: each name below was defined by several function files (their extern "C" definitions); the one definition is here; the callers' lines become extern declarations.
extern "C" {  }   // 0x0063d5d0 .data zero-fill, 4 bytes to the next named address; _g_0x0063d5d0; reached at 1 address(es); referenced by 26 objects, defined by 4 of them (a link duplicate: 0x004f799f, 0x004fdb05, 0x00535eca, 0x0054050c)
#pragma bss_seg(".datz$0063d5d0")
class CChatManager;
extern "C" { CChatManager* g_0x0063d5d0; }   // 0x0063d5d0 zero-fill: placed by its section name (the chat manager pointer, as its callers declare it)
#pragma bss_seg()
extern "C" {  }   // 0x007f9490 .data zero-fill, 4 bytes to the next named address; _g_0x007f9490; reached at 2 address(es); referenced by 389 objects, defined by 29 of them (a link duplicate: 0x004209bd, 0x0043c8af, 0x0044ee1d, 0x004932bf, 0x004bdf2f, 0x004c5a5d, 0x004dbfc5, 0x004dc47c, 0x004ddf48, 0x004dfc2a, 0x004e6624, 0x004e7075, 0x004f43e2, 0x004f5c8b, 0x004f5eeb, 0x004f6041, 0x004f60f6, 0x004f799f, 0x00528e16, 0x005297d2, 0x0052edc0, 0x0052f075, 0x005302c1, 0x005304e5, 0x0053069c, 0x00530829, 0x00537476, 0x0054050c, 0x005460b5)
#pragma bss_seg(".datz$007f9490")
class StringTable; extern "C" { StringTable* g_0x007f9490; }   // g_pStringTable; 0x007f9490 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007f94ec .data zero-fill, 4 bytes to the next named address; _g_0x007f94ec; reached at 1 address(es); referenced by 85 objects, defined by 16 of them (a link duplicate: 0x004209bd, 0x0043600d, 0x0043c8af, 0x0047f11d, 0x004bdf2f, 0x004e7231, 0x004f45af, 0x004f47b8, 0x004f5eeb, 0x004f8c9b, 0x004fa723, 0x00528e16, 0x005297d2, 0x0052edc0, 0x0052f075, 0x005302c1)
#pragma bss_seg(".datz$007f94ec")
extern "C" { char g_0x007f94ec[4]; }   // 0x007f94ec zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x008060f4 .data zero-fill, 32 bytes to the next named address; _g_0x008060f4; reached at 1 address(es); referenced by 5 objects, defined by 2 of them (a link duplicate: 0x004b479e, 0x004fa723)
#pragma bss_seg(".datz$008060f4")
extern "C" { char g_0x008060f4[32]; }   // 0x008060f4 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809478 .data zero-fill, 4 bytes to the next named address; _g_0x00809478; reached at 1 address(es); referenced by 591 objects, defined by 41 of them (a link duplicate: 0x004033a0, 0x004209bd, 0x0043600d, 0x0043c8af, 0x0044ee1d, 0x0047f11d, 0x004b43e1, 0x004b479e, 0x004bdf2f, 0x004c0150, 0x004c5a5d, 0x004dbfc5, 0x004dc47c, 0x004ddc39, 0x004ddf48, 0x004dfc2a, 0x004e0907, 0x004e6624, 0x004e7075, 0x004e7231, 0x004e781c, 0x004e7ab9, 0x004f43e2, 0x004f45af, 0x004f47b8, 0x004f5c8b, 0x004f5eeb, 0x004f6041, 0x004f60f6, 0x004f799f, 0x004f8c9b, 0x004fa723, 0x00528c88, 0x00528e16, 0x005297d2, 0x00537476, 0x0053c821, 0x00543cb9, 0x005460b5, 0x0055a3d6, 0x005a5f60)
#pragma bss_seg(".datz$00809478")
extern "C" { char g_0x00809478[4]; }   // 0x00809478 zero-fill: placed by its section name
#pragma bss_seg()
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
__declspec(selectany) extern const unsigned char g_0x005e8cdc[4] = {0x00,0x00,0x00,0x00};   // 0x005e8cdc .rdata, 4 B no definition of ours covered (after __real@4@3ffb8000000000000000)
extern "C" { __declspec(selectany) unsigned char strings_24[28] = "24\0" "\0" "18\0" "\0" "8\0" "\0" "\0" "9\0" "\0" "\0" "7\0" "\0" "\0" "6\0" "\0" "\0" "4\0" "\0"; }   // 0x0060c0f8 .data, 28 B no definition of ours covered (after ?g_0x0060c0ec@@3PADA); typed (text)
extern "C" { __declspec(selectany) unsigned char strings_ERRORCouldnTWriteToDestFile[172] = "ERROR: Couldn't write to dest file %s!\n\0" "ERROR: Unable to update %s! Please look at the Properties of this file to ensure that 'Read-only' is NOT checked, then try again.\n\0"; }   // 0x0060c700 .data, 172 B no definition of ours covered (after ?g_0x0060c6f4@@3PADA); typed (text)
extern "C" { __declspec(selectany) unsigned char string_KEY[4] = "KEY"; }   // 0x0060c99c .data, 4 B no definition of ours covered (after ?g_0x0060c998@@3HA); typed (text); text 'KEY'
extern "C" { __declspec(selectany) unsigned char strings_GROUP[24] = "GROUP\0" "\0" "\0" "TrackPlayers\0" "\0" "\0"; }   // 0x0060ca3c .data, 24 B no definition of ours covered (after ?g_0x0060c9e8@@3PADA); typed (text)
extern "C" { __declspec(selectany) unsigned char strings_MousePointerSpeedMod[72] = "MousePointerSpeedMod\0" "\0" "\0" "\0" "ShowSpellEffects\0" "\0" "\0" "\0" "CombatMusic\0" "SoundMixAhead\0" "\0"; }   // 0x0060ca90 .data, 72 B no definition of ours covered (after ?g_0x0060ca84@@3PADA); typed (text)
extern "C" { __declspec(selectany) unsigned char strings_DISCONNECTINGQuitCommandReceived[52] = "*** DISCONNECTING: Quit command received.\n\0" "\0" "%1.2f\0" "\0"; }   // 0x0060caec .data, 52 B no definition of ours covered (after ?g_0x0060cae4@@3PADA); typed (text)
extern "C" { __declspec(selectany) unsigned char strings_SNOWCLOUD[68] = "SNOW_CLOUD\0" "\0" "SNOWW_CLOUD\0" "SNOWS_CLOUD\0" ";afk off silent\0" ";afk on silent\0"; }   // 0x0060cb64 .data, 68 B no definition of ours covered (after ?g_0x0060cb58@@3PADA); typed (text)
extern "C" { __declspec(selectany) unsigned char strings_WinTrans[40] = "WinTrans\0" "\0" "\0" "\0" "WinBlue\0" "WinGreen\0" "\0" "\0" "\0" "WinRed\0"; }   // 0x0060cdec .data, 40 B no definition of ours covered (after ?g_0x0060cdcc@@3PADA); typed (text)
extern "C" { __declspec(selectany) unsigned char strings_ThisCommandWillPreventYouFromReceivingSp[372] = "This command will prevent you from receiving spell messages and combat hits. Previously these messages were only filtered on the client, now they can be filtered on the server. This should provide better performance for those with slower connections.\0" "\0" "Format: /serverfilter <on/off>\0" "\0" "Server side MSG filtering is *ON*\0" "\0" "\0" "ServerFilter\0" "\0" "\0" "\0" "Server side MSG filtering is *OFF*\0"; }   // 0x0060d8d8 .data, 372 B no definition of ours covered (after ?g_0x0060d8d0@@3PADA); typed (text)
extern "C" { __declspec(selectany) unsigned char string_TargetGroupBuff[16] = "TargetGroupBuff"; }   // 0x0060dab0 .data, 16 B no definition of ours covered (after ?g_0x0060daac@@3HA); typed (text); text 'TargetGroupBuff'
extern "C" { __declspec(selectany) unsigned char strings_Leave[20] = ";leave\0" "\0" ";leave %s\0" "\0"; }   // 0x0060ddc8 .data, 20 B no definition of ours covered (after ?g_0x0060ddbc@@3PADA); typed (text)
extern "C" { __declspec(selectany) unsigned char strings_List[48] = ";list\0" "\0" "\0" ";list %s\0" "\0" "\0" "\0" ";announce\0" "\0" "\0" ";announce %s\0" "\0" "\0"; }   // 0x0060dde8 .data, 48 B no definition of ours covered (after ?g_0x0060dddc@@3PADA); typed (text)
extern "C" {  }   // 0x00786fd8 zero-fill, 216 B no definition of ours covered (after ?g_0x00786fd4@@3HA)
#pragma bss_seg(".datz$00786fd8")
extern "C" { unsigned char g_0x00786fd8[216]; }   // 0x00786fd8 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0078bccc zero-fill, 4 B no definition of ours covered (after ?g_0x0078bcc8@@3HA)
#pragma bss_seg(".datz$0078bccc")
extern "C" { unsigned char g_0x0078bccc[4]; }   // 0x0078bccc zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007cf0a0 zero-fill, 60 B no definition of ours covered (after ?g_0x007cf09c@@3DA)
#pragma bss_seg(".datz$007cf0a0")
extern "C" { unsigned char g_0x007cf0a0[60]; }   // 0x007cf0a0 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00806118 zero-fill, 60 B no definition of ours covered (after ?g_0x00806114@@3HA)
#pragma bss_seg(".datz$00806118")
extern "C" { unsigned char g_0x00806118[60]; }   // 0x00806118 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00807ddc zero-fill, 4 B no definition of ours covered (after ?g_0x00807dd8@@3HA)
#pragma bss_seg(".datz$00807ddc")
extern "C" { unsigned char g_0x00807ddc[4]; }   // 0x00807ddc zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809488 zero-fill, 8 B no definition of ours covered (after _g_0x00809484)
#pragma bss_seg(".datz$00809488")
extern "C" { unsigned char g_0x00809488[8]; }   // 0x00809488 zero-fill: placed by its section name
#pragma bss_seg()
