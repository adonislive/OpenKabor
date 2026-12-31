// CXStr_data.cpp -- CXStr's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Zero-filled names the earlier groups held back: C++ type from the decoration; a C name carries no type,
// so its largest declared builtin type is used, any pointer (also function pointers) as void*.
#pragma bss_seg(".datz$00809c74")
char g_0x00809c74;   // 0x00809c74 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00809c7c")
int g_CXStrCacheRefCount;   // 0x00809c7c zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x00809c58 .data zero-fill, 24 bytes to the next named address; _g_0x00809c58; reached at 1 address(es); from 0x00575840, 0x005758e0, 0x00575a60, 0x00575dc0
#pragma bss_seg(".datz$00809c58")
extern "C" { char g_CXStrCriticalSection[24]; }   // 0x00809c58 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00809c70")
int g_0x00809c70;   // 0x00809c70 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0080a0ec")
int g_0x0080a0ec;   // 0x0080a0ec zero-fill: placed by its section name
#pragma bss_seg()
// Stored strings / tables the earlier filters left: callers now spell extern T g[]; each runs to the
// next named address with the binary's bytes.
__declspec(selectany) int g_CXStrCache[10] = {0x20,0x0,0x80,0x0,0x200,0x0,0x10000,0x0,0x0,0x0};   // 0x0062a950 .data, 40 bytes to the next named address; ?g_CXStrCache@@3PAHA; from 0x005758e0
// Held names (data H).
extern "C" char g_0x0062ffe0[];   // the empty string, defined once in EQ_Main_data.cpp (tion 1b; was 14 function files' definitions -- a link duplicate)
__declspec(selectany) char* g_0x0062a978 = g_0x0062ffe0;   // 0x0062a978 .data, the binary stores 0x0062ffe0 (= g_0x0062ffe0); ?g_0x0062a978@@3PADA; from 0x00577e80 CXStr::operator char*
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x00809c78 zero-fill, 4 B no definition of ours covered (after ?g_0x00809c74@@3DA)
#pragma bss_seg(".datz$00809c78")
extern "C" { unsigned char g_0x00809c78[4]; }   // 0x00809c78 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809c80 zero-fill, 56 B no definition of ours covered (after ?g_CXStrCacheRefCount@@3HA)
#pragma bss_seg(".datz$00809c80")
extern "C" { unsigned char g_0x00809c80[8]; }   // 0x00809c80 zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$00809c88")
extern "C" { unsigned char CXStr_c_tiEmpty[24]; }   // 0x00809c88 CXStr_c_tiEmpty: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); its chain follows CXStr's own functions zero-fill: placed by its section name; its own symbol, split from g_0x00809c80
#pragma bss_seg()
#pragma bss_seg(".datz$00809ca0")
extern "C" { unsigned char CListWnd_c_tiEmpty[24]; }   // 0x00809ca0 CListWnd's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00809c80
#pragma bss_seg()
extern "C" {  }   // 0x0080a0f0 zero-fill, 72 B no definition of ours covered (after ?g_0x0080a0ec@@3HA)
#pragma bss_seg(".datz$0080a0f0")
extern "C" { unsigned char CXMLDataManager_c_tiEmpty[24]; }   // 0x0080a0f0 CXMLDataManager_c_tiEmpty: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); its chain follows CXMLDataManager's own functions zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$0080a108")
extern "C" { unsigned char CXMLData_c_tiEmpty[24]; }   // 0x0080a108 CXMLData_c_tiEmpty: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); its chain follows CXMLData's functions, at the end of a long stretch of param and XML classes; the file's real name is unknown zero-fill: placed by its section name; its own symbol, split from g_0x0080a0f0
#pragma bss_seg()
#pragma bss_seg(".datz$0080a120")
extern "C" { unsigned char CPageWnd_c_tiEmpty[24]; }   // 0x0080a120 CPageWnd_c_tiEmpty: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); its chain follows CPageWnd's own functions zero-fill: placed by its section name; its own symbol, split from g_0x0080a0f0
#pragma bss_seg()
