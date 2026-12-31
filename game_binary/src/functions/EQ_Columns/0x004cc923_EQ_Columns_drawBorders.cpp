#include "EQ_Button.h"
#include "EQMisc.h"   // g_FontArial14
extern int g_0x0063d3b0; // FontArial14 pointer
// 0x004cc923 EQ_Columns_drawBorders

#include "EQ_TextO.h"



#include "EQ_Columns.h"
void EQ_Columns::drawBorders()   // 0x004cc923
{
    if (ShowBorders != 0) {
        EQ_Button* node = Buttons;
        if (node) {
            do {
                drawFrame((tagRECT*)ButtonRects[node->Id]); // 0x004cc77e
                switch (node->Id) {
                case 1:
                    g_pTextO->WriteTextHD((char*)((int)"Done"),ButtonRects[1][0] + 5, ButtonRects[1][1] + 5, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x005fe588
                    break;
                case 2:
                    if (GameState == 0) {
                        g_pTextO->WriteTextHD((char*)((int)"Start"), ButtonRects[2][0] + 5, ButtonRects[2][1] + 5, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x00607478
                    } else {
                        g_pTextO->WriteTextHD((char*)((int)"Restart"), ButtonRects[2][0] + 5, ButtonRects[2][1] + 5, 0xa, g_FontArial14, 1); // 0x0063d3b0; 0x0049bf8c; 0x00607470
                    }
                    break;
                }
                node = node->Next;
            } while (node);
        }
    }
}
