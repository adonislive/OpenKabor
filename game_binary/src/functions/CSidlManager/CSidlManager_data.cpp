// CSidlManager_data.cpp -- CSidlManager's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x00809d80 .data zero-fill, 52 bytes to the next named address; _g_0x00809d80; reached at 1 address(es); from 0x0059cbd0, 0x0059cbf0
#pragma bss_seg(".datz$00809d80")
extern "C" { char g_UTF16Prefix[8]; }   // 0x00809d80 zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$00809d88")
extern "C" { char CTextureAnimation_c_tiEmpty[24]; }   // 0x00809d88 CTextureAnimation_c_tiEmpty: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); its chain follows CTextureAnimation's own functions zero-fill: placed by its section name; its own symbol, split from g_UTF16Prefix
#pragma bss_seg()
#pragma bss_seg(".datz$00809da0")
extern "C" { char CParamFrame_c_tiEmpty[20]; }   // 0x00809da0 CParamFrame_c_tiEmpty: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); its chain follows CParamFrame / CParamRGB helper code (the nearest class); the file's real name is unknown zero-fill: placed by its section name; its own symbol, split from g_UTF16Prefix
#pragma bss_seg()
