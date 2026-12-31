// 0x004eec13 EQHSprite::~EQHSprite
// Twin: EQItemList::~EQItemList (0x004eee66) — identical unlink pattern
// Layout: prev @ 0x00, next @ 0x04, sprites[0x4f] @ 0x30

extern "C" int g_0x007f94a8;          // pinstEQHSprite (linked list head)

struct EQHSprite {
    EQHSprite* prev;   // 0x00
    EQHSprite* next;   // 0x04
    char pad08[0x28];  // 0x08..0x30
    int sprites[0x4f]; // 0x30..0x16c

    ~EQHSprite();
};

EQHSprite::~EQHSprite()
{
    EQHSprite* p = prev;
    if (p != 0) {
        if (next != 0) {
            p->next = next;
            next->prev = prev;
            goto cleanup;
        }
    }
    if (prev == 0) {
        if (next != 0) {
            next->prev = 0;
            g_0x007f94a8 = (int)next;
            goto cleanup;
        }
    }
    if (next == 0 && p != 0) {
        p->next = 0;
    } else {
        next = 0;
        prev = 0;
        g_0x007f94a8 = 0;
    }
cleanup:
    int* s = sprites;
    int count = 0x4f;
    do {
        if (*s != 0)
            ::operator delete((void*)*s);  // 0x005c63b3
        *s = 0;
        s++;
    } while (--count);
}
