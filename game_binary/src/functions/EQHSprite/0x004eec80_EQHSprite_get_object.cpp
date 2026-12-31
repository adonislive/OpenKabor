
// 0x004eec80 EQHSprite_get_object (Mac's and PPC's EQHSprite::get_object(char*); ours was findActorInfoByName. It walks the sprite list from its head g_0x007f94a8, Mac's EQHSprite::top)
#include <string.h>  // strcmp (the real C runtime header)
extern "C" int g_0x007f94a8;

struct ActorNode {
    int pad_0;
    ActorNode* next;
    char name[1];
};

#include "EQHSprite.h"
int EQHSprite::get_object(char* actorDefName)   // 0x004eec80
{
    ActorNode* node = (ActorNode*)g_0x007f94a8;
    while (node) {
        if (strcmp(node->name, actorDefName) == 0) {  // 0x005c6940
            return (int)node;
        }
        node = node->next;
    }
    return 0;
}
