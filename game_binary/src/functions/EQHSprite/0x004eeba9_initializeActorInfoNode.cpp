// 0x004eeba9 initializeActorInfoNode
// __thiscall, 3 stack args (name, arg2, arg3)
#include "EQMisc.h"   // strncpy_terminated 0x004ef43b

extern "C" int g_0x007f94a8;   // linked list head
#include "CDisplay.h"


struct ActorNode {
    ActorNode* next;        // 0x0
    ActorNode* prev;        // 0x4
    char name[0x28];         // 0x8 (29 bytes used, 40 byte slot)
    int fields[0x4f];        // 0x30: 79 ints = 316 bytes zeroed
    // total so far: 0x30 + 0x4f*4 = 0x30 + 0x13c = 0x16c
    char pad[0x3b0 - 0x16c];  // to reach 0x3b0
    char flag_3b0;
    // ...
    ActorNode(char* name, int arg2, int arg3);   // 0x004eeba9 the ctor
};

#include "EQHSprite.h"   // InitAnimationTracks 0x004d8cab's first argument
// 0x004eeba9
ActorNode::ActorNode(char* name, int arg2, int arg3)
{
    ActorNode* head = (ActorNode*)g_0x007f94a8;
    if (head == 0) {
        g_0x007f94a8 = (int)this;
        this->prev = 0;
        this->next = 0;
    } else {
        head->next = this;
        ActorNode* oldHead = (ActorNode*)g_0x007f94a8;
        this->next = 0;
        this->prev = oldHead;
        g_0x007f94a8 = (int)this;
    }
    strncpy_terminated((char*)this + 8, name, 0x1d);   // 0x004ef43b

    int* p = (int*)((char*)this + 0x30);
    for (int i = 0; i < 0x4f; i++) p[i] = 0;

    *((char*)this + 0x3b0) &= 0;

    g_pDisplay->InitAnimationTracks((EQHSprite*)(this), (T3D_tagACTORINSTANCE*)arg2, (EQPlayer*)arg3);   // 0x004d8cab
}
