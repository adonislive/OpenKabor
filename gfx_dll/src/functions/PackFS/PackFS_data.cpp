// The pack-file group's data. The section name gives each zero-filled one its address; data_names.csv has the first of the others.
// _initCS, _packfsCS, _pfsMap, _pfsList and _fourCC are the names of the Mac client's packfs.cpp, code compared;
// _Nil and _Nilrefs are the names in the library's map (xtree), and _FileMap is the DLL's own name for the map of
// the files in a pack ("new _FileMap", 0x100f9a7c).
#include "PackFSTree.h"

char _initCS = 1;                                                     // 0x100f99d8  1 until PackFS::PackFS has run; in the Mac client a static
                                                                      // variable in it
extern const int g_0x100c77ec = 0x20000;                              // 0x100c77ec  no code of the DLL uses it, and the Mac client has no symbol for it;
                                                                      // addFileSystem compares a pack's version with the same number
#pragma bss_seg(".datz$10a4fa88")
extern "C" { char _packfsCS[24]; }                                    // 0x10a4fa88  the critical section
#pragma bss_seg(".datz$10a4faa0")
extern "C" { PackFSMap _pfsMap; }                                     // 0x10a4faa0  the map of open pack files
#pragma bss_seg(".datz$10a4fab0")
int _fourCC;                                                          // 0x10a4fab0  "PFS "
#pragma bss_seg(".datz$10a4fab4")
extern "C" { void* _pfsList; }                                        // 0x10a4fab4  the first of the open pack files
#pragma bss_seg(".datz$10a4fab8")
extern "C" { PackFSMapNode* _pfsMap_Nil; }                            // 0x10a4fab8  the nil node of the map of pack files
#pragma bss_seg(".datz$10a4fabc")
int _pfsMap_Nilrefs;                                                  // 0x10a4fabc  maps that use it

/* unused: nothing in the DLL reads or writes the variable below; it fills the room between its neighbours */
#pragma bss_seg(".datz$10a4fa84")
int g_0x10a4fa84;            /* 0x10a4fa84 */
#pragma bss_seg()

// From 0x10a4fac0 on the variables stand in the plain zero-filled section, which the linker starts on a multiple of 32; the libraries'
// zero-filled data follows ours there without a gap. "= 0" keeps them in this order.
int _FileMap_Nilrefs = 0;                                             // 0x10a4fac0  maps that use the next one
extern "C" { FileMapNode* _FileMap_Nil = 0; }                         // 0x10a4fac4  the nil node of the map of files in a pack
