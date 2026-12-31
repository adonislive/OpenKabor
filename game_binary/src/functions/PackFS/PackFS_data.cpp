// PackFS_data.cpp -- PackFS's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// 0x00809724 (?g_0x00809724@@3HA, from 0x00564cd0) left undefined: a filename buffer passed to fopen by address -- its size is not an int's
#pragma bss_seg(".datz$0080992c")
int g_0x0080992c;   // 0x0080992c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00809958")
int g_PackFSSignature;   // 0x00809958 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00809964")
int g_0x00809964;   // 0x00809964 zero-fill: placed by its section name
#pragma bss_seg()
// Stored .data: the initial value is the binary's bytes at the address.
__declspec(selectany) char g_0x00628ca4 = 1;   // 0x00628ca4 (01); ?g_0x00628ca4@@3DA; from 0x00564f30 initializeSoundCritical... (best guess: null_01h_00628ca4)
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled names the earlier groups held back: C++ type from the decoration; a C name carries no type,
// so its largest declared builtin type is used, any pointer (also function pointers) as void*.
extern "C" {  }   // 0x00809928 .data zero-fill; _g_0x00809928; from 0x00564c00 (callers declare: FNPTR)
#pragma bss_seg(".datz$00809928")
extern "C" { void* g_0x00809928; }   // 0x00809928 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0080994c .data zero-fill; _g_0x0080994c; from 0x00564f60, 0x00565510 (callers declare: RBNode*; int)
#pragma bss_seg(".datz$0080994c")
extern "C" { void* g_0x0080994c; }   // 0x0080994c zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x00809518 .data zero-fill, 8 bytes to the next named address; _g_0x00809518; reached at 2 address(es); from 0x00564c00
#pragma bss_seg(".datz$00809518")
extern "C" { char g_0x00809518[8]; }   // 0x00809518 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00809724")
int g_0x00809724;   // 0x00809724 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809930 .data zero-fill, 24 bytes to the next named address; _g_0x00809930; reached at 1 address(es); from 0x00564f60, 0x00565510
#pragma bss_seg(".datz$00809930")
extern "C" { char g_0x00809930[24]; }   // 0x00809930 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809948 .data zero-fill, 4 bytes to the next named address; _g_0x00809948; reached at 1 address(es); from 0x00564f60, 0x00565510
#pragma bss_seg(".datz$00809948")
extern "C" { char g_PackFileSystems[4]; }   // 0x00809948 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0080995c .data zero-fill, 4 bytes to the next named address; _g_0x0080995c; reached at 1 address(es); from 0x00564d50, 0x00564d70, 0x00564f60, 0x00565510 ...
#pragma bss_seg(".datz$0080995c")
extern "C" { char g_PackFileSystemList[4]; }   // 0x0080995c zero-fill: placed by its section name
#pragma bss_seg()
// Strings the callers once spelled const but the binary keeps writable in .data: callers now spell
// extern char g[]; the datum runs to the next spelled address with the binary's bytes.
__declspec(selectany) char strings_S05uS[40] = "[%s]%05u:%s\0" ".txt\0" "\0" "\0" "\0" "prelogin\0" "\0" "\0" "\0" "bzrlog_";   // 0x00611e50 .data, 40 bytes to the next named address; ?strings_S05uS (0x00611e50)@@3PADA; from 0x00564b10; typed (text)
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) char string_QFFCREATE2FfPackfsCpp[28] = "q\\FFCREATE2\\ff\\packfs.cpp\0" "\0"; }   // 0x00628d74 .data, 28 B no definition of ours covered (after _g_0x00628d70); text 'q\\FFCREATE2\\ff\\packfs.cpp'; typed (text)
#pragma data_seg(".data")
extern "C" { __declspec(selectany) unsigned char g_0x00628dec[4] = {0}; }   // 0x00628dec .data zeros, 4 B no definition of ours covered (after ??_R0?AU_PackFileData@@@8)
#pragma data_seg()
extern "C" { __declspec(selectany) char strings_NewPackFileDataRawFile0[76] = "new _PackFileDataRawFile( 0 )\0" "\0" "\0" "new _PackFileData( iter->second.offset )\0" "\0" "\0"; }   // 0x00628e14 .data, 76 B no definition of ours covered (after ??_R0?AU_PackFileDataRawFile@@@8); typed (text)
#pragma data_seg(".data")
extern "C" { __declspec(selectany) unsigned char g_0x00628e74[4] = {0}; }   // 0x00628e74 .data zeros, 4 B no definition of ours covered (after ?g_0x00628e60@@3PADA)
#pragma data_seg()
extern "C" {  }   // 0x00809524 zero-fill, 512 B no definition of ours covered (after _g_0x00809520)
#pragma bss_seg(".datz$00809524")
extern "C" { unsigned char g_0x00809524[512]; }   // 0x00809524 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809728 zero-fill, 508 B no definition of ours covered (after ?g_0x00809724@@3HA)
#pragma bss_seg(".datz$00809728")
extern "C" { unsigned char g_0x00809728[508]; }   // 0x00809728 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00809950 zero-fill, 8 B no definition of ours covered (after _g_0x0080994c)
#pragma bss_seg(".datz$00809950")
extern "C" { unsigned char g_0x00809950[8]; }   // 0x00809950 zero-fill: placed by its section name
#pragma bss_seg()
