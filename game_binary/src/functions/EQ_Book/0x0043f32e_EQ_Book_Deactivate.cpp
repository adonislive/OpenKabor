#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"

// 0x0043f32e EQ_Book_Deactivate
#include <string.h>  // strcpy (the real C runtime header)
#include "EQ_Main.h"
extern "C" char g_0x0062ffe0;

#include "EQ_Overlay.h"

#include "EQ_Book.h"
void EQ_Book::Deactivate()   // 0x0043f32e
{
    EQ_Note* actor = Item;
    Unknown088 = 0; Unknown08C = 0;
    if (actor) actor->IsOpen &= 0;
    strcpy(BookText, (const char*)&g_0x0062ffe0);  // 0x005c63c0
    Unknown098 = 0;
    g_pEQMain->NeedsRedraw = 1;
    EQ_Overlay::Deactivate(); // 0x0046a4f9
}
