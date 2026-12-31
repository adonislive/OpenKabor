// FileMap.h -- the map of the files in a pack, a std::map of the compiler's library (its <xtree>); the same class as eqgame's HashMap.h.
// The name is the DLL's own ("new _FileMap", 0x100f9a7c). eqgame's source calls the class HashMap, but nothing in it hashes. PackFSTree.h has
// its node, and the other map of the same library class, PackFSMap.
#ifndef FILEMAP_H
#define FILEMAP_H

#include "PackFSTree.h"

struct FileMapPair {    // what goes into the map, the library's std::pair<const unsigned long, _PackFileKey>; our name
    unsigned int key;
    _PackFileKey value;
    FileMapPair(const unsigned int& k, const _PackFileKey& v) : key(k), value(v) {}
};

// The other insert and _Insert get a pointer to the key; the value that goes in with it stands right behind it.
class _FileMap {        // the names of the fields are ours
public:
    _FileMap(char* keyCompare, char* allocator);                                                        // 0x10083430
    ResultPair insert(const FileMapPair& pair);                                                         // 0x10083cd0
    iterator find(unsigned int* keyPtr);                                                                // 0x10083d00
    ResultPair insert(unsigned int* keyPtr);                                                            // 0x100841a0
    FileMapNode** _Insert(FileMapNode** outNodePtr, FileMapNode* endOfSearch, FileMapNode* parentNode,
        unsigned int* keyValue);                                                                        // 0x100843e0
    FileMapNode* _Lbound(unsigned int* keyPtr);                                                         // 0x100846e0
    FileMapNode** erase(FileMapNode** result, FileMapNode* startNode, FileMapNode* endNode);            // 0x10084a20
    FileMapNode** erase(FileMapNode** result, FileMapNode* nodeToRemove);                               // 0x10084b50
    void _Erase(FileMapNode* rootNode);                                                                 // 0x10085070
    void _Lrotate(FileMapNode* node);           // inline, in the files that use them
    void _Rrotate(FileMapNode* node);
    FileMapNode* begin() { return _Left(header); }   // the library's begin and end give an iterator, not the node itself
    FileMapNode* end() { return header; }

    char allocator;         // +0x00  the library's allocator
    char keyCompare;        // +0x01  key_compare
    FileMapNode* header;    // +0x04  _Head, the end node: its parent is the topmost node, left and right are the first and the last one
    char multi;             // +0x08  _Multi: 1 for a multimap, in which a key can stand more than once
    int count;              // +0x0C  _Size
};

#endif
