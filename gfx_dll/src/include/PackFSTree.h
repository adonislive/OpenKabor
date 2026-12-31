// PackFSTree.h -- the two maps of the pack files are of one library class, std::map: _pfsMap, from the name of a pack to the pack, whose class
// PackFSMap is here, and _FileMap, from the name of a file in a pack to its place there, whose class is in FileMap.h. A name stands in them
// as its CRC-32. Here is also what both share. The functions are the compiler's own, out of its <xtree>, and so are the names _Nil, _Nilrefs,
// _Lockit, _Left, _Right, _Parent and _Color. The name of this file, those of the two nodes, PackFSMap and constructMap are ours;
// DestroyTree is the name in eqgame's source (0x00564df0).
#ifndef PACKFSTREE_H
#define PACKFSTREE_H

#include "Share.h"

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // the library's lock: 0x100c6060, 0x100c60fc

struct _PackFileKey {   // a file in the pack
    unsigned int tag;   // +0x00  the CRC-32 of its name with the end byte
    int offset;         // +0x04  its place in the pack
    int size;           // +0x08  its unpacked size
};

struct PackFSMapNode {      // 0x18 bytes
    PackFSMapNode* left;    // +0x00  the library's _Left
    PackFSMapNode* parent;  // +0x04  _Parent
    PackFSMapNode* right;   // +0x08  _Right
    unsigned int key;       // +0x0C  the CRC-32 of the pack's name with the end byte; key and value together are _Value
    Share<_PackFSData> value;   // +0x10  the pack
    int color;              // +0x14  _Color: 0 red, 1 black
};

struct FileMapNode {        // 0x20 bytes
    FileMapNode* left;      // +0x00  the library's _Left
    FileMapNode* parent;    // +0x04  _Parent
    FileMapNode* right;     // +0x08  _Right
    unsigned int key;       // +0x0C  the CRC-32 of the file's name with the end byte; key and value together are _Value
    _PackFileKey value;     // +0x10
    int color;              // +0x1C  _Color: 0 red, 1 black
};

// The nil node stands for "no node"; all maps of a kind share one, and the last map frees it. PackFS_data.cpp has them.
extern "C" PackFSMapNode* _pfsMap_Nil;      // 0x10a4fab8
extern int _pfsMap_Nilrefs;                 // 0x10a4fabc  maps that use it
extern "C" FileMapNode* _FileMap_Nil;       // 0x10a4fac4
extern int _FileMap_Nilrefs;                // 0x10a4fac0  maps that use it

// The library's way to a node's fields. erase, _Insert and _Dec give other code with node->left and so on in place of these.
template<class T> inline T*& _Left(T* node) { return node->left; }
template<class T> inline T*& _Right(T* node) { return node->right; }
template<class T> inline T*& _Parent(T* node) { return node->parent; }
template<class T> inline int& _Color(T* node) { return node->color; }

struct iterator;        // a place in the map: a pointer to its node
struct ResultPair;      // the library's pair of such a place and whether the pair put in is new

// insert and _Insert get a pointer to the key; the value that goes in with it stands right behind it.
struct PackFSMap {      // _pfsMap, the map of the open pack files; the names of the fields are ours
    PackFSMap* constructMap(char* keyCompare, char* allocator);                                         // 0x10083350
    void DestroyTree();                                                                                 // 0x10082480
    ResultPair insert(unsigned int* keyPtr);                                                            // 0x10083500
    PackFSMapNode** erase(PackFSMapNode** result, PackFSMapNode* nodeToRemove);                         // 0x10083630
    PackFSMapNode** erase(PackFSMapNode** result, PackFSMapNode* startNode, PackFSMapNode* endNode);    // 0x10083b40
    iterator find(unsigned int* key);                                                                   // 0x10083c80
    void _Erase(PackFSMapNode* rootNode);                                                               // 0x10083e00
    PackFSMapNode** _Insert(PackFSMapNode** outNodePtr, PackFSMapNode* endOfSearch, PackFSMapNode* parentNode,
        unsigned int* keyValue);                                                                        // 0x10083ea0
    PackFSMapNode* _Lbound(unsigned int* keyPtr);                                                       // 0x100842d0
    void _Lrotate(PackFSMapNode* node);         // inline, in the files that use them
    void _Rrotate(PackFSMapNode* node);
    PackFSMapNode* begin() { return _Left(header); }   // the library's begin and end give an iterator, not the node itself
    PackFSMapNode* end() { return header; }

    char allocator;         // +0x00  the library's allocator
    char keyCompare;        // +0x01  key_compare
    PackFSMapNode* header;  // +0x04  _Head, the end node: its parent is the topmost node, left and right are the first and the last one
    char multi;             // +0x08  _Multi: 1 for a multimap, in which a key can stand more than once
    int count;              // +0x0C  _Size
};
extern "C" PackFSMap _pfsMap;     // 0x10a4faa0

#endif
