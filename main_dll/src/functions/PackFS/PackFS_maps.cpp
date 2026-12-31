// The pack files' two maps: VC6's std::map with src\include\xtree. Map A holds the open packs by the CRC-32 of their path (_pfsMap, PackFS_data.cpp).
// Map B is a pack's list of files: each file's place, by the CRC-32 of its name.
// Both are instantiated whole here; these are the members that the DLL keeps:
#include "_PackFSData.h"

template class std::map<unsigned long, Share<_PackFSData> >;   // map A
template class std::map<unsigned long, _PackFileKey>;          // map B

// 0x10012590 map B's constructor
// 0x10012640 map A: _Tree::insert(const value_type&)
// 0x10012ca0 map A: map::find (its _Tree::find expanded in it)
// 0x10012d10 map B: map::insert(const value_type&) (its _Tree::insert expanded in it)
// 0x10012e00 map B: map::find (its _Tree::find expanded in it)
// 0x10012ec0 map A: _Tree::_Insert
// 0x10013130 map A: _Tree::_Lrotate
// 0x10013190 map A: _Tree::_Rrotate
// 0x100131f0 map A: _Tree::_Buynode
// 0x10013210 map A: const_iterator::_Dec
// 0x10013270 map B: _Tree::_Insert
// 0x100134e0 map A: const_iterator::_Inc
// 0x10013530 map B: const_iterator::_Dec
// 0x10013780 _Tree::begin() (A's and B's are the same code)
// 0x10013790 map B: _Tree::erase(iterator)
// 0x10013b90 map B: const_iterator::_Inc
// 0x10013be0 map B: _Tree::_Erase
// 0x10013dd0 std::_Construct of map A's pair
// 0x10013df0 std::_Construct of map B's pair
