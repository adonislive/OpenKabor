extern "C" unsigned char g_0x00809ff0[];   // container of the data around 0x00809ff0
// CEditWnd_data.cpp -- CEditWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x00809dc0 .data zero-fill, 8 bytes to the next named address; _g_pImeManager; reached at 1 address(es); from 0x004a5866, 0x004a73cf, 0x0052437f, 0x0055a4f4 ...
#pragma bss_seg(".datz$00809dc0")
extern "C" { char g_pImeManager[8]; }   // 0x00809dc0 zero-fill: placed by its section name; g_pImeManager (Mac's name; declared in CIMEManager.h): kept char[8], not CIMEManager*: this definition runs to the next named address (0x00809dc8) to place it, and a 4-byte pointer would leave that gap unplaced
#pragma bss_seg()
extern "C" {  }   // 0x00809ff1 .data zero-fill, 219 bytes to the next named address; _g_0x00809ff1; reached at 1 address(es); from 0x005a1e90, 0x005a3010
extern "C" {  }   // 0x0080a0cc .data zero-fill, 4 bytes to the next named address; _g_0x0080a0cc; reached at 1 address(es); from 0x005a8dc0, 0x005a8de0, 0x005a8e00, 0x005a8e40
#pragma bss_seg(".datz$0080a0cc")
extern "C" { char g_strTraceMessage[4]; }   // 0x0080a0cc zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0080a0d0 .data zero-fill, 28 bytes to the next named address; _g_0x0080a0d0; reached at 1 address(es); from 0x005a8d70, 0x005a8d90
#pragma bss_seg(".datz$0080a0d0")
extern "C" { char g_strUserMessage[8]; }   // 0x0080a0d0 zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$0080a0d8")
extern "C" { char Error_c_tiEmpty[20]; }   // 0x0080a0d8 Error_c_tiEmpty: Error.cpp's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo; Mac's Error.o has none, ours includes the header that makes one); was CLabel_c_tiEmpty2 until Mac's Error.cpp settled its file; zero-fill: placed by its section name; its own symbol, split from g_strUserMessage
#pragma bss_seg()
// .rdata tables / GUID blocks: callers now spell extern const T g[]; each runs to the next named
// address with the binary's bytes.
__declspec(selectany) extern const int g_0x005eb770[1] = {0x146};   // 0x005eb770 .rdata, 4 bytes to the next named address; ?g_0x005eb770@@3QBHB; from 0x005a2c00
