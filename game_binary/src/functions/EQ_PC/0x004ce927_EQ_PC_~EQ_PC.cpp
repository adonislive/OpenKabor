// 0x004ce927 EQ_PC::~EQ_PC

void __cdecl operator delete(void* p);

#include "EQ_PC.h"
#include "EQ_Container.h"

EQ_PC::~EQ_PC()
{
    int i = 0;
    int count = 30;
    do {
        EQ_Container* c = (EQ_Container*)Inventory[i];
        if (c != 0) {
            switch (c->Type) {
            case 1:
                if (Inventory[i] != 0) {
                    c->~EQ_Container();
                    ::operator delete(c);
                }
                Inventory[i] = 0;
                break;
            default:
                ::operator delete(c);
                Inventory[i] = 0;
                break;
            }
        }
        i++;
        count--;
    } while (count != 0);

    this->EmptyPossessionSlots();   // 0x004cfef0

    i = 0;
    count = 8;
    do {
        EQ_Container* c = (EQ_Container*)InventoryBankItem[i];
        if (c != 0) {
            switch (c->Type) {
            case 1:
                if (InventoryBankItem[i] != 0) {
                    c->~EQ_Container();
                    ::operator delete(c);
                }
                InventoryBankItem[i] = 0;
                break;
            default:
                ::operator delete(c);
                InventoryBankItem[i] = 0;
                break;
            }
        }
        i++;
        count--;
    } while (count != 0);
}
