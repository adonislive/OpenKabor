#include "EQ_ItemData.h"
#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "EQMisc.h"

// 0x00556919 initializeObjectWithParams

struct ResetBit3_stub { void resetBitArray(); };   // 0x0055645b
struct SetBitEl3_stub { void setBitArrayElement(int, int); };   // 0x005564bf
struct InitObjParams_t { void initializeObjectWithParams(int, int); };
struct stub_0x0055645b { void resetBitArray(); };   // definer's declaration (?resetBitArray@stub_0x0055645b@@QAEXXZ)
struct BitArray { void setBitArrayElement(unsigned index, int value); };   // definer's declaration (?setBitArrayElement@BitArray@@QAEXIH@Z)
void InitObjParams_t::initializeObjectWithParams(int flag, int param) {
    ((stub_0x0055645b*)(((ResetBit3_stub*)this)))->resetBitArray();   // 0x0055645b
    ((BitArray*)(((SetBitEl3_stub*)this)))->setBitArrayElement(0, flag); // 0x005564bf
    ((BitArray*)(((SetBitEl3_stub*)this)))->setBitArrayElement(1, param); // 0x005564bf
}
