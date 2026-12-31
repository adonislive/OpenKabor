// The pack files' data. _pfsMap, _pfsList and _fourCC are the names of the Mac client's packfs.cpp.
// The definitions with constructors make the start-up functions below; the numbers are the compiler's own, in the order it makes them, and
// change when another object with a constructor is defined here. <map> takes src\include\xtree (VC6's with the DLL's lock changes).
#include <map>
#include "Share.h"

struct _PackFSData;

// Each variable in a section named after its address (all three are zero in the image), so the link puts them in the DLL's order
#pragma bss_seg(".datz$1005e238")
int _fourCC = *(int*)"PFS ";                              // 0x1005e238 (the Mac client's name): the mark of a pack file, "PFS "; no code reads it
#pragma bss_seg(".datz$1005e23c")
static Share<_PackFSData> _pfsList;                               // 0x1005e23c (the Mac client's name): the pack opened last; it leads to the others
#pragma bss_seg(".datz$1005e228")
static std::map<unsigned long, Share<_PackFSData> > _pfsMap;     // 0x1005e228 (the Mac client's name): the open packs, by the CRC-32 of their paths
#pragma bss_seg()
// 0x100117e0 _$E2: calls the next one
// 0x100117f0 _$E1: _fourCC's value
// 0x10011800 _$E7: calls the next two in turn (_pfsList static)
// 0x10011810 _$E4: _pfsList's constructor
// 0x10011820 _$E6: registers _pfsList's destructor with atexit
// 0x10011830 _$E5: _pfsList's destructor
// 0x10011860 _$E14: calls the next two in turn
// 0x10011870 _$E11: _pfsMap's constructor
// 0x10011890 _$E13: registers _pfsMap's destructor with atexit
// 0x100118a0 _$E12: _pfsMap's destructor
// Made with them (std::map<unsigned long, Share<_PackFSData> >, from <map> / xtree):
// 0x100124d0 map::map
// 0x100118b0 map::~map
// 0x10012880 _Tree::erase(iterator)
// 0x10012e70 _Tree::_Erase
// 0x10013e20 pair<const unsigned long, Share<_PackFSData> >'s deleting destructor
// 0x10011ea0 pair<const unsigned long, Share<_PackFSData> >::~pair
