// =============================================================================
// EQMoneyList.h  —  SHARED class header
//
// One declaration per function, included by every file that defines or calls an
// EQMoneyList member: 
// Layout, field names and sizeof come from the binary-pinned header
//
// A money pile dropped in the world (gold/silver/copper/plat heaps). Intrusive
// linked list with static head EQMoneyList::top (Mac symbol) at 0x007f94a0.
// sizeof = 0x70 (112) — binary-pinned (operator new(0x70) at 0x004ecb39/0x005313df
//   + a 0x70-byte struct-copy at 0x004ecb6b). No vtable (non-polymorphic).
// =============================================================================

#ifndef EQMONEYLIST_H
#define EQMONEYLIST_H

struct T3D_tagACTORINSTANCE;    // T3D library type (C struct)

class EQMoneyList {
public:
    EQMoneyList* prev;          // +0x00  intrusive prev                       [HIGH]
    EQMoneyList* next;          // +0x04  intrusive next                       [HIGH]
    int   platinum;            // +0x08  coin amount ("PLAT_ACTORDEF")         [HIGH]
    int   gold;                // +0x0C  coin amount                           [HIGH]
    int   silver;              // +0x10  coin amount                           [HIGH]
    int   copper;              // +0x14  coin amount                           [HIGH]
    int   moneyID;             // +0x18  get_money() lookup key                [MEDIUM]
    int   reserved1c, reserved20, reserved24, reserved28, reserved2c; // +0x1C..+0x2C no caller reads/writes [reserved]
    int   totalCoins;          // +0x30  platinum+gold+silver+copper           [HIGH]
    int   actorInstance;       // +0x34  T3D actor created from name+position   [HIGH]
    float posX;                // +0x38  world position X                      [HIGH]
    float posY;                // +0x3C  world position Y                      [HIGH]
    float posZ;                // +0x40  world position Z                      [HIGH]
    float heading;             // +0x44  facing (feeds actor-create)           [HIGH]
    float pitch;               // +0x48  orientation (respawn placement)       [MEDIUM]
    float roll;                // +0x4C  orientation (no caller reads)         [LOW]
    char  actorDefName[0x20];  // +0x50..+0x6F  actor-def tag                  [HIGH]

    EQMoneyList();                                              // 0x0050394e (120B)
    ~EQMoneyList();                                             // 0x005039c6  (97B)
    EQMoneyList* get_money(long moneyID);                       // 0x00503a27  (28B) list lookup by ID
    EQMoneyList* is_money_actor(T3D_tagACTORINSTANCE* actor);   // 0x00503a43  (28B) list lookup by actor

    static EQMoneyList* top;                                    // 0x007f94a0  list head
};

#endif // EQMONEYLIST_H
