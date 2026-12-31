// The same code as eqgame 0x00566eb0 (functions/HashMap/0x00566eb0_HashMap_insertNodeIntoRedBlackTree.cpp).
// 0x100843e0 _FileMap::_Insert: std::_Tree::_Insert (the VC6 library; insertNodeIntoRedBlackTree here before), for _FileMap, the map
// of the files in a pack.
// Makes the node for a pair below the one given, puts the tree right again (red-black) and gives the node back.
// endOfSearch is the library's _X, the node where the search ended: any but the nil node puts the new one on the left side.
#include "FileMap.h"

extern "C" void _FileMap_Construct(void* dest, void* src);   // 0x100852b0

static inline FileMapNode* _Buynode(FileMapNode* parent, int color)   // the library's: a new node
{
    FileMapNode* node = (FileMapNode*)::operator new(sizeof(FileMapNode));   // 0x100b9768
    _Parent(node) = parent;
    _Color(node) = color;
    return node;
}

inline void _FileMap::_Lrotate(FileMapNode* node)   // its right child comes up into its place
{
    std::_Lockit lock;
    FileMapNode* child = _Right(node);
    _Right(node) = _Left(child);
    if (_Left(child) != _FileMap_Nil)   // 0x10a4fac4
        _Parent(_Left(child)) = node;
    _Parent(child) = _Parent(node);
    if (node == _Parent(header))
        _Parent(header) = child;
    else if (node == _Left(_Parent(node)))
        _Left(_Parent(node)) = child;
    else
        _Right(_Parent(node)) = child;
    _Left(child) = node;
    _Parent(node) = child;
}

inline void _FileMap::_Rrotate(FileMapNode* node)   // its left child comes up into its place
{
    std::_Lockit lock;
    FileMapNode* child = _Left(node);
    _Left(node) = _Right(child);
    if (_Right(child) != _FileMap_Nil)   // 0x10a4fac4
        _Parent(_Right(child)) = node;
    _Parent(child) = _Parent(node);
    if (node == _Parent(header))
        _Parent(header) = child;
    else if (node == _Right(_Parent(node)))
        _Right(_Parent(node)) = child;
    else
        _Left(_Parent(node)) = child;
    _Right(child) = node;
    _Parent(node) = child;
}

FileMapNode** _FileMap::_Insert(FileMapNode** outNodePtr, FileMapNode* endOfSearch, FileMapNode* parentNode,
    unsigned int* keyValue)   // 0x100843e0
{
    std::_Lockit lock;
    FileMapNode* newNode = _Buynode(parentNode, 0);
    _Left(newNode) = _FileMap_Nil;   // 0x10a4fac4
    _Right(newNode) = _FileMap_Nil;
    _FileMap_Construct(&newNode->key, keyValue);   // 0x100852b0
    ++count;
    if (parentNode == header || endOfSearch != _FileMap_Nil || *keyValue < parentNode->key) {
        _Left(parentNode) = newNode;
        if (parentNode == header) {
            _Parent(header) = newNode;
            _Right(header) = newNode;
        } else if (parentNode == _Left(header))
            _Left(header) = newNode;
    } else {
        _Right(parentNode) = newNode;
        if (parentNode == _Right(header))
            _Right(header) = newNode;
    }

    FileMapNode* node = newNode;
    while (node != _Parent(header) && _Color(_Parent(node)) == 0) {
        if (_Parent(node) == _Left(_Parent(_Parent(node)))) {
            FileMapNode* uncle = _Right(_Parent(_Parent(node)));
            if (_Color(uncle) == 0) {
                _Color(_Parent(node)) = 1;
                _Color(uncle) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                node = _Parent(_Parent(node));
            } else {
                if (node == _Right(_Parent(node))) {
                    node = _Parent(node);
                    _Lrotate(node);
                }
                _Color(_Parent(node)) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                _Rrotate(_Parent(_Parent(node)));
            }
        } else {
            FileMapNode* uncle = _Left(_Parent(_Parent(node)));
            if (_Color(uncle) == 0) {
                _Color(_Parent(node)) = 1;
                _Color(uncle) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                node = _Parent(_Parent(node));
            } else {
                if (node == _Left(_Parent(node))) {
                    node = _Parent(node);
                    _Rrotate(node);
                }
                _Color(_Parent(node)) = 1;
                _Color(_Parent(_Parent(node))) = 0;
                _Lrotate(_Parent(_Parent(node)));
            }
        }
    }
    _Color(_Parent(header)) = 1;
    *outNodePtr = newNode;
    return outNodePtr;
}
