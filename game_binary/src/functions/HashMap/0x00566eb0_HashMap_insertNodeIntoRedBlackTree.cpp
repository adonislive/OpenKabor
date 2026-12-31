// 0x00566eb0 HashMap_insertNodeIntoRedBlackTree
extern "C" int g_0x0080996c;  // NIL sentinel pointer

namespace std { class _Lockit { public: _Lockit(); ~_Lockit(); }; }   // 0x005d7f90 ??0_Lockit@std@@QAE@XZ / 0x005d802c ??1_Lockit@std@@QAE@XZ (libcpmt xlock.obj, as library_names.h)
typedef std::_Lockit HMLock;

extern "C" void copyKeyValue(void*, void*);  // 0x00567d80; copyKeyValue (__cdecl, 2 stack args)

struct HashMap_v {
    char compare;    // +0
    char hash;       // +1
    char pad1[2];    // +2-3
    int* node;       // +4  (root)
    char active;     // +8
    char pad2[3];    // +9-B
    int count;       // +C

};

#pragma optimize("t", on)
#include "HashMap.h"
int* HashMap::insertNodeIntoRedBlackTree(int* outNodePtr, int nullNodeIndicator, int* parentNode, unsigned int* keyValue)   // 0x00566eb0
{
    HMLock outerLock;

    int zero = 0;
    int* newNode = (int*)::operator new(0x20);  // 0x005c675d
    unsigned int* key = keyValue;
    int* currentNode = parentNode;
    newNode[1] = (int)parentNode;
    newNode[7] = zero;
    newNode[0] = *(int*)&g_0x0080996c;
    newNode[2] = *(int*)&g_0x0080996c;
    copyKeyValue(newNode + 3, key);   // 0x00567d80
    ((HashMap_v*)this)->count = ((HashMap_v*)this)->count + 1;

    if (currentNode == ((HashMap_v*)this)->node || nullNodeIndicator != *(int*)&g_0x0080996c || *key < (unsigned int)currentNode[3]) {
        *currentNode = (int)newNode;
        int* header = ((HashMap_v*)this)->node;
        if (currentNode == header) {
            header[1] = (int)newNode;
            ((HashMap_v*)this)->node[2] = (int)newNode;
        }
        else if (currentNode == (int*)*header) {
            *header = (int)newNode;
        }
    }
    else {
        currentNode[2] = (int)newNode;
        if (currentNode == (int*)((HashMap_v*)this)->node[2]) {
            ((HashMap_v*)this)->node[2] = (int)newNode;
        }
    }

    currentNode = newNode;
    {
        int* gp;
        while (currentNode != (int*)((HashMap_v*)this)->node[1]) {
            if (((int*)currentNode[1])[7] != zero) break;
            int* grandparent = (int*)((int*)currentNode[1])[1];
            if (currentNode[1] == *grandparent) {
                int* uncle = (int*)grandparent[2];
                if (uncle[7] == zero) {
                    ((int*)currentNode[1])[7] = 1;
                    uncle[7] = 1;
                    *(int*)(*(int*)(currentNode[1] + 4) + 0x1c) = zero;
                    currentNode = *(int**)(currentNode[1] + 4);
                }
                else {
                    if (currentNode == (int*)((int*)currentNode[1])[2]) {
                        currentNode = (int*)currentNode[1];
                        HMLock lock;
                        int* pivot = (int*)currentNode[2];
                        currentNode[2] = *pivot;
                        if (*pivot != *(int*)&g_0x0080996c) {
                            *(int**)(*pivot + 4) = currentNode;
                        }
                        pivot[1] = currentNode[1];
                        if (currentNode == (int*)((HashMap_v*)this)->node[1]) {
                            ((HashMap_v*)this)->node[1] = (int)pivot;
                        }
                        else {
                            int* cp = (int*)currentNode[1];
                            if (currentNode == (int*)*cp) {
                                *cp = (int)pivot;
                            }
                            else {
                                cp[2] = (int)pivot;
                            }
                        }
                        *pivot = (int)currentNode;
                        currentNode[1] = (int)pivot;
                        // lock dtor
                    }
                    *(int*)(currentNode[1] + 0x1c) = 1;
                    *(int*)(*(int*)(currentNode[1] + 4) + 0x1c) = zero;
                    gp = *(int**)(currentNode[1] + 4);
                    HMLock lock;
                    int* gpl = (int*)*gp;
                    *gp = gpl[2];
                    if (gpl[2] != *(int*)&g_0x0080996c) {
                        *(int**)(gpl[2] + 4) = gp;
                    }
                    gpl[1] = gp[1];
                    if (gp == (int*)((HashMap_v*)this)->node[1]) {
                        ((HashMap_v*)this)->node[1] = (int)gpl;
                        gpl[2] = (int)gp;
                        gp[1] = (int)gpl;
                    }
                    else {
                        int* gpp = (int*)gp[1];
                        if (gp == (int*)gpp[2]) {
                            gpp[2] = (int)gpl;
                        }
                        else {
                            *gpp = (int)gpl;
                        }
                        gpl[2] = (int)gp;
                        gp[1] = (int)gpl;
                    }
                    // lock dtor
                }
            }
            else {
                int* uncle = (int*)*(int*)((int*)currentNode[1])[1];
                if (uncle[7] == zero) {
                    ((int*)currentNode[1])[7] = 1;
                    uncle[7] = 1;
                    *(int*)(*(int*)(currentNode[1] + 4) + 0x1c) = zero;
                    currentNode = *(int**)(currentNode[1] + 4);
                }
                else {
                    if (currentNode == (int*)*(int*)currentNode[1]) {
                        currentNode = (int*)currentNode[1];
                        HMLock lock;
                        int* pivot = (int*)*currentNode;
                        *currentNode = pivot[2];
                        if (pivot[2] != *(int*)&g_0x0080996c) {
                            *(int**)(pivot[2] + 4) = currentNode;
                        }
                        pivot[1] = currentNode[1];
                        if (currentNode == (int*)((HashMap_v*)this)->node[1]) {
                            ((HashMap_v*)this)->node[1] = (int)pivot;
                        }
                        else {
                            int* cp = (int*)currentNode[1];
                            if (currentNode == (int*)cp[2]) {
                                cp[2] = (int)pivot;
                            }
                            else {
                                *cp = (int)pivot;
                            }
                        }
                        pivot[2] = (int)currentNode;
                        currentNode[1] = (int)pivot;
                        // lock dtor
                    }
                    *(int*)(currentNode[1] + 0x1c) = 1;
                    *(int*)(*(int*)(currentNode[1] + 4) + 0x1c) = zero;
                    gp = *(int**)(currentNode[1] + 4);
                    HMLock lock;
                    int* pivot = (int*)gp[2];
                    gp[2] = *pivot;
                    if (*pivot != *(int*)&g_0x0080996c) {
                        *(int**)(*pivot + 4) = gp;
                    }
                    pivot[1] = gp[1];
                    if (gp == (int*)((HashMap_v*)this)->node[1]) {
                        ((HashMap_v*)this)->node[1] = (int)pivot;
                    }
                    else {
                        int* gpp = (int*)gp[1];
                        if (gp == (int*)*gpp) {
                            *gpp = (int)pivot;
                        }
                        else {
                            gpp[2] = (int)pivot;
                        }
                    }
                    *pivot = (int)gp;
                    gp[1] = (int)pivot;
                    // lock dtor
                }
            }
        }
    }

    *(int*)(((HashMap_v*)this)->node[1] + 0x1c) = 1;
    *outNodePtr = (int)newNode;
    return outNodePtr;
}
#pragma optimize("", on)
