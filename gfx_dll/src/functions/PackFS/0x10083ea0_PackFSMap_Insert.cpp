// The same code as eqgame 0x00566970 (functions/HashMap/0x00566970_RedBlackTree_insertNodeIntoRedBlackTree.cpp).
// 0x10083ea0 PackFSMap::_Insert: std::_Tree::_Insert (the VC6 library; insertNode here before), for _pfsMap, the map of open pack files.
// Makes the node for a pair below the one given, puts the tree right again (red-black) and gives the node back.
// endOfSearch is the library's _X, the node where the search ended: any but the nil node puts the new one on the left side.
#include "PackFSTree.h"

extern "C" void PackFSMap_Construct(void* dest, void* src);   // 0x10085290

static inline PackFSMapNode* _Buynode(PackFSMapNode* parent, int color)   // the library's: a new node
{
    PackFSMapNode* node = (PackFSMapNode*)::operator new(sizeof(PackFSMapNode));   // 0x100b9768
    _Parent(node) = parent;
    _Color(node) = color;
    return node;
}

inline void PackFSMap::_Lrotate(PackFSMapNode* node)   // its right child comes up into its place
{
    std::_Lockit lock;
    PackFSMapNode* child = _Right(node);
    _Right(node) = _Left(child);
    if (_Left(child) != _pfsMap_Nil)   // 0x10a4fab8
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

inline void PackFSMap::_Rrotate(PackFSMapNode* node)   // its left child comes up into its place
{
    std::_Lockit lock;
    PackFSMapNode* child = _Left(node);
    _Left(node) = _Right(child);
    if (_Right(child) != _pfsMap_Nil)   // 0x10a4fab8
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

PackFSMapNode** PackFSMap::_Insert(PackFSMapNode** outNodePtr, PackFSMapNode* endOfSearch, PackFSMapNode* parentNode,
    unsigned int* keyValue)   // 0x10083ea0
{
    std::_Lockit lock;
    PackFSMapNode* newNode = _Buynode(parentNode, 0);
    _Left(newNode) = _pfsMap_Nil;   // 0x10a4fab8
    _Right(newNode) = _pfsMap_Nil;
    PackFSMap_Construct(&newNode->key, keyValue);   // 0x10085290
    ++count;
    if (parentNode == header || endOfSearch != _pfsMap_Nil || *keyValue < parentNode->key) {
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

    PackFSMapNode* node = newNode;
    while (node != _Parent(header) && _Color(_Parent(node)) == 0) {
        if (_Parent(node) == _Left(_Parent(_Parent(node)))) {
            PackFSMapNode* uncle = _Right(_Parent(_Parent(node)));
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
            PackFSMapNode* uncle = _Left(_Parent(_Parent(node)));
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
