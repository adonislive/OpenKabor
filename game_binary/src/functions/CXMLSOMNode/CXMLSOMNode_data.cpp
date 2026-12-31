// CXMLSOMNode_data.cpp -- CXMLSOMNode's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Zero-filled names the earlier groups held back: C++ type from the decoration; a C name carries no type,
// so its largest declared builtin type is used, any pointer (also function pointers) as void*.
extern "C" {  }   // 0x00809d24 .data zero-fill; _g_0x00809d24; from 0x00591b00, 0x00591c40 (callers declare: int*; void*)
#pragma bss_seg(".datz$00809d24")
extern "C" { void* g_0x00809d24; }   // 0x00809d24 zero-fill: placed by its section name; Mac / MMOBUGS's CXMLSOMNode::pFreeHead (the pool's free slots)
#pragma bss_seg()
extern "C" {  }   // 0x00809d28 .data zero-fill; _g_0x00809d28; from 0x00591ad0, 0x00591b00 (callers declare: int; void*)
#pragma bss_seg(".datz$00809d28")
extern "C" { void* g_0x00809d28; }   // 0x00809d28 zero-fill: placed by its section name; Mac / MMOBUGS's CXMLSOMNode::pAllAlloc (the pool's blocks)
#pragma bss_seg()
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
#pragma bss_seg(".datz$00809d20")
int g_CXMLSOMAllocLockDepth;   // 0x00809d20 zero-fill: placed by its section name; the lock's count: with g_CXMLSOMAllocLock, Mac / MMOBUGS's CXMLSOMNode::mutexAccess (a CMutexSync)
#pragma bss_seg()
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x00809d2c zero-fill, 76 B no definition of ours covered (after _g_0x00809d28)
#pragma bss_seg(".datz$00809d2c")
extern "C" { unsigned char g_0x00809d2c[4]; }   // 0x00809d2c zero-fill: placed by its section name (split: the objects after it have their own symbols, below)
#pragma bss_seg()
#pragma bss_seg(".datz$00809d30")
extern "C" { unsigned char CXMLSOMDocumentBase_c_tiEmpty[24]; }   // 0x00809d30 CXMLSOMDocumentBase_c_tiEmpty: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); its chain follows the XML SOM classes' code (CXMLSOMElement, CXMLSOMAttributeType ...), filed under CXMLSOMDocumentBase/ zero-fill: placed by its section name; its own symbol, split from g_0x00809d2c
#pragma bss_seg()
#pragma bss_seg(".datz$00809d48")
extern "C" { unsigned char CTabWnd_c_tiEmpty[24]; }   // 0x00809d48 CTabWnd's copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo, 234 copies there) zero-fill: placed by its section name; its own symbol, split from g_0x00809d2c
#pragma bss_seg()
#pragma bss_seg(".datz$00809d60")
extern "C" { unsigned char CButtonWnd_c_tiEmpty[24]; }   // 0x00809d60 CButtonWnd_c_tiEmpty: a copy of c_tiEmpty (the Mac build's name for the per-file empty CUITextureInfo); its chain follows CButtonWnd's own functions (SetCheck 0x00595790, SetAttributesFromSidl 0x005957b0) zero-fill: placed by its section name; its own symbol, split from g_0x00809d2c
#pragma bss_seg()
