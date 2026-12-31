// CSidlScreenWnd_data.cpp -- CSidlScreenWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Strings a caller declared as int / char, fixed in the caller: the caller now declares
// extern char g[], so its name is ?g@@3PADA; the bytes are the binary's, up to and including the NUL.
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x00809dbc .data zero-fill, 4 bytes to the next named address; _g_0x00809dbc; reached at 1 address(es); from 0x00408d3a, 0x00416ae1, 0x00417785, 0x00418abb ...
#pragma bss_seg(".datz$00809dbc")
class CSidlManager;
extern "C" { CSidlManager* g_0x00809dbc; }   // 0x00809dbc zero-fill: placed by its section name (the SIDL manager pointer, as its callers declare it)
#pragma bss_seg()
// Stored C-name buffers / strings used by address: a C name carries no type; the datum runs to the next
// spelled address with the binary's bytes.
extern "C" { __declspec(selectany) char g_0x0062a78c[4] = {0x01,0x00,0x00,0x00}; }   // 0x0062a78c .data, 4 bytes to the next named address; _g_0x0062a78c; from 0x004a1465, 0x0056f5a0, 0x0056fe10; g_UseIniFile (EQMisc.h): kept char[4] while every declaration says char: this definition holds the 4 bytes up to the next named address, with the initial 1 in the first
