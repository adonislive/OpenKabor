// The same code as eqgame 0x00567620 (functions/SharedPointer/0x00567620_TreeManagerremoveTreeNode.cpp).
// 0x10084b50 _FileMap::erase: std::_Tree::erase, of one node (the VC6 library; removeTreeNode here before), for _FileMap, the map of
// the files in a pack.
// Gives back the node behind it.
// z is the node to take out. With two children, y, the next one behind it, takes its place; x is the child that moves up, and w its
// sibling. In the end y is the node to free, z.
#include "FileMap.h"

void __fastcall _FileMap_Inc(FileMapNode** nodeIterator);   // 0x10083d50

namespace std {
template<class T> inline void swap(T& a, T& b) { T old = a; a = b; b = old; }   // the library's
}

static inline FileMapNode* _Min(FileMapNode* node)   // the library's: the first node of those from this one down
{
    std::_Lockit lock;
    while (_Left(node) != _FileMap_Nil)   // 0x10a4fac4
        node = _Left(node);
    return node;
}

static inline FileMapNode* _Max(FileMapNode* node)   // the library's: the last node of those from this one down
{
    std::_Lockit lock;
    while (_Right(node) != _FileMap_Nil)   // 0x10a4fac4
        node = _Right(node);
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

FileMapNode** _FileMap::erase(FileMapNode** result, FileMapNode* nodeToRemove)   // 0x10084b50
{
    FileMapNode* x;
    FileMapNode* z = nodeToRemove;
    _FileMap_Inc(&nodeToRemove);   // 0x10083d50
    FileMapNode* y = z;
    std::_Lockit lock;

    if (_Left(y) == _FileMap_Nil)
        x = _Right(y);
    else if (_Right(y) == _FileMap_Nil)
        x = _Left(y);
    else
        y = _Min(_Right(y)), x = _Right(y);
    if (y != z) {
        _Parent(_Left(z)) = y;
        _Left(y) = _Left(z);
        if (y == _Right(z))
            _Parent(x) = y;
        else {
            _Parent(x) = _Parent(y);
            _Left(_Parent(y)) = x;
            _Right(y) = _Right(z);
            _Parent(_Right(z)) = y;
        }
        if (_Parent(header) == z)
            _Parent(header) = y;
        else if (_Left(_Parent(z)) == z)
            _Left(_Parent(z)) = y;
        else
            _Right(_Parent(z)) = y;
        _Parent(y) = _Parent(z);
        std::swap(_Color(y), _Color(z));
        y = z;
    } else {
        _Parent(x) = _Parent(y);
        if (_Parent(header) == z)
            _Parent(header) = x;
        else if (_Left(_Parent(z)) == z)
            _Left(_Parent(z)) = x;
        else
            _Right(_Parent(z)) = x;
        if (_Left(header) != z)
            ;
        else if (_Right(z) == _FileMap_Nil)
            _Left(header) = _Parent(z);
        else
            _Left(header) = _Min(x);
        if (_Right(header) != z)
            ;
        else if (_Left(z) == _FileMap_Nil)
            _Right(header) = _Parent(z);
        else
            _Right(header) = _Max(x);
    }
    if (_Color(y) == 1) {
        while (x != _Parent(header) && _Color(x) == 1)
            if (x == _Left(_Parent(x))) {
                FileMapNode* w = _Right(_Parent(x));
                if (_Color(w) == 0) {
                    _Color(w) = 1;
                    _Color(_Parent(x)) = 0;
                    _Lrotate(_Parent(x));
                    w = _Right(_Parent(x));
                }
                if (_Color(_Left(w)) == 1 && _Color(_Right(w)) == 1) {
                    _Color(w) = 0;
                    x = _Parent(x);
                } else {
                    if (_Color(_Right(w)) == 1) {
                        _Color(_Left(w)) = 1;
                        _Color(w) = 0;
                        _Rrotate(w);
                        w = _Right(_Parent(x));
                    }
                    _Color(w) = _Color(_Parent(x));
                    _Color(_Parent(x)) = 1;
                    _Color(_Right(w)) = 1;
                    _Lrotate(_Parent(x));
                    break;
                }
            } else {
                FileMapNode* w = _Left(_Parent(x));
                if (_Color(w) == 0) {
                    _Color(w) = 1;
                    _Color(_Parent(x)) = 0;
                    _Rrotate(_Parent(x));
                    w = _Left(_Parent(x));
                }
                if (_Color(_Right(w)) == 1 && _Color(_Left(w)) == 1) {
                    _Color(w) = 0;
                    x = _Parent(x);
                } else {
                    if (_Color(_Left(w)) == 1) {
                        _Color(_Right(w)) = 1;
                        _Color(w) = 0;
                        _Lrotate(w);
                        w = _Left(_Parent(x));
                    }
                    _Color(w) = _Color(_Parent(x));
                    _Color(_Parent(x)) = 1;
                    _Color(_Left(w)) = 1;
                    _Rrotate(_Parent(x));
                    break;
                }
            }
        _Color(x) = 1;
    }
    ::operator delete(y);  // 0x100b975d
    --count;
    *result = nodeToRemove;
    return result;
}
