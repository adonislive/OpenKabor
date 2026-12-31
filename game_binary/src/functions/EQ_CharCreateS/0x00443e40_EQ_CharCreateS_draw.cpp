#include "EQ_CreateBS6.h"
#include "EQ_CreateBS5.h"
#include "EQ_CreateBS4.h"
#include "EQ_CreateBS3.h"
#include "EQ_CreateBS2.h"
#include "EQ_CreateBS.h"
#include <string.h>  // strlen, strcpy (the real C runtime header)
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x00443e40 EQ_CharCreateS_draw  -- monster, from-scratch reconstruction
// v3: if/else split + page switch + 0x444250 text tail + block-18 inner switch (cases 0,1)
//     decisive test: do sequential WriteTextHD(getString) runs flip regs to
//     ESI=0x118 / EBX=0 / EBP=1 / this=EDI / no-frame ?

extern "C" float g_0x005e76dc;
extern "C" __declspec(dllimport) int __stdcall SetRect(int* lprc, int l, int t, int r, int b);  // 0x005e32b0 SetRect
#include "EQMisc.h"   // g_FontArial20, g_FontArial16
extern int g_0x0063d3b8;   // font ARIAL16
extern int g_0x0063d3bc;   // font ARIAL20


#include "CEverQuest.h"
#include "EQ_TextO.h"
#include "CDisplay.h"
#include "EQ_Character.h"

#include "EQ_Overlay.h"
#include <stdio.h>  // sprintf (the real C runtime header)

struct EQ_Image_s {   // on purpose: EQ_Image's fields have no names yet (EQ_Image.h: Unknown000); this function sets
    int tex;          // g_0x00795584's overlay handle (+0x00) and rect (+0x04) directly
    int rect[4];
};
extern "C" EQ_Image_s* g_0x00795584;
extern "C" EQ_Image* g_0x00795534;
extern "C" EQ_Image* g_0x00795538;
extern "C" EQ_Image* g_0x0079553c;
extern "C" EQ_Image* g_0x00795540;
extern "C" EQ_Image* g_0x00795544;
extern "C" EQ_Image* g_0x00795548;
extern "C" EQ_Image* g_0x0079554c;
extern "C" EQ_Image* g_0x00795550;
extern "C" EQ_Image* g_0x00795554;
extern "C" EQ_Image* g_0x00795558;
extern "C" EQ_Image* g_0x0079555c;
extern "C" EQ_Image* g_0x00795560;
extern "C" EQ_Image* g_0x00795564;
extern "C" EQ_Image* g_0x00795568;
extern "C" EQ_Image* g_0x0079556c;
extern "C" EQ_Image* g_0x007954c8;
extern "C" EQ_Image* g_0x007954cc;
extern "C" EQ_Image* g_0x007954d0;
extern "C" EQ_Image* g_0x007954d4;
extern "C" EQ_Image* g_0x007954d8;
extern "C" EQ_Image* g_0x007954dc;
extern "C" EQ_Image* g_0x007954e0;
extern "C" EQ_Image* g_0x007954e4;
extern "C" EQ_Image* g_0x007954e8;
extern "C" EQ_Image* g_0x007954ec;
extern "C" EQ_Image* g_0x007954f0;
extern "C" EQ_Image* g_0x007954f4;
extern "C" EQ_Image* g_0x007954f8;
extern "C" EQ_Image* g_0x007954c4;
extern "C" EQ_Image* g_0x007954fc;
extern "C" EQ_Image* g_0x0079550c;
extern "C" EQ_Image* g_0x00795510;
extern "C" EQ_Image* g_0x00795494;
extern "C" EQ_Image* g_0x00795498;
extern "C" EQ_Image* g_0x0079549c;
extern "C" EQ_Image* g_0x007954a0;
extern "C" EQ_Image* g_0x007954a4;
extern "C" EQ_Image* g_0x007954a8;
extern "C" EQ_Image* g_0x007954ac;
extern "C" EQ_Image* g_0x007954b0;
extern "C" EQ_Image* g_0x007954b4;
extern "C" EQ_Image* g_0x007954b8;
extern "C" EQ_Image* g_0x007954bc;
extern "C" EQ_Image* g_0x007954c0;
extern "C" EQ_Image* g_0x0079552c;
extern "C" EQ_Image* g_0x00795530;
extern "C" EQ_Image* g_0x00795504;
extern "C" EQ_Image* g_0x00795508;


#include "StringTable.h"


extern "C" EQ_Image* g_0x00795578;

#include "EQ_CharCreateS.h"
void EQ_CharCreateS::draw()   // 0x00443e40
{
    char buf[0x800];
    int rc[4];
    int xoff = 0;
    int nm;
    int i;

    if (!IsActive()) // 0x0049cdab
        return;

    g_pDisplay->SetYon( // 0x004aca7f
        (Page == 0) ? g_0x005e76dc : 50.0f);   // 0x005e76d8

    short mode = Page;
    if (mode == 0) {
        EQ_Overlay::draw(1); // 0x0046a0cc

        short page = PressedButton;
        if (page != -1) {
            switch (page) {
            case 0x00: g_0x007954c8->draw((tagRECT*)(ButtonRects[0]), 1); break;
            case 0x01: g_0x007954cc->draw((tagRECT*)(ButtonRects[1]), 1); break;
            case 0x02: g_0x007954d0->draw((tagRECT*)(ButtonRects[2]), 1); break;
            case 0x03: g_0x007954d4->draw((tagRECT*)(ButtonRects[3]), 1); break;
            case 0x04: g_0x007954d8->draw((tagRECT*)(ButtonRects[4]), 1); break;
            case 0x05: g_0x007954dc->draw((tagRECT*)(ButtonRects[5]), 1); break;
            case 0x06: g_0x007954e0->draw((tagRECT*)(ButtonRects[6]), 1); break;
            case 0x07: g_0x007954e4->draw((tagRECT*)(ButtonRects[7]), 1); break;
            case 0x08: g_0x007954e8->draw((tagRECT*)(ButtonRects[8]), 1); break;
            case 0x09: g_0x007954ec->draw((tagRECT*)(ButtonRects[9]), 1); break;
            case 0x0a: g_0x007954f0->draw((tagRECT*)(ButtonRects[10]), 1); break;
            case 0x0b: g_0x007954f4->draw((tagRECT*)(ButtonRects[11]), 1); break;
            case 0x0c: g_0x007954f8->draw((tagRECT*)(ButtonRects[12]), 1); break;
            case 0x0d: g_0x007954c4->draw((tagRECT*)(ButtonRects[13]), 1); break;
            case 0x0e: g_0x007954fc->draw((tagRECT*)(ButtonRects[14]), 1); break;
            case 0x0f: g_0x007954fc->draw((tagRECT*)(ButtonRects[15]), 1); break;
            case 0x10: g_0x007954fc->draw((tagRECT*)(ButtonRects[16]), 1); break;
            case 0x11: g_0x007954fc->draw((tagRECT*)(ButtonRects[17]), 1); break;
            case 0x12: g_0x007954fc->draw((tagRECT*)(ButtonRects[18]), 1); break;
            case 0x13: g_0x007954fc->draw((tagRECT*)(ButtonRects[19]), 1); break;
            case 0x14: g_0x007954fc->draw((tagRECT*)(ButtonRects[20]), 1); break;
            case 0x15: g_0x007954fc->draw((tagRECT*)(ButtonRects[21]), 1); break;
            case 0x16: g_0x007954fc->draw((tagRECT*)(ButtonRects[22]), 1); break;
            case 0x17: g_0x007954fc->draw((tagRECT*)(ButtonRects[23]), 1); break;
            case 0x18: g_0x007954fc->draw((tagRECT*)(ButtonRects[24]), 1); break;
            case 0x19: g_0x007954fc->draw((tagRECT*)(ButtonRects[25]), 1); break;
            case 0x1a: g_0x007954fc->draw((tagRECT*)(ButtonRects[26]), 1); break;
            case 0x1b: g_0x007954fc->draw((tagRECT*)(ButtonRects[27]), 1); break;
            case 0x1c: g_0x0079550c->draw((tagRECT*)(ButtonRects[28]), 1); break;
            case 0x1d: g_0x00795510->draw((tagRECT*)(ButtonRects[29]), 1); break;
            case 0x1e:
                if (g_pDisplay->BmpWad[5] != 0)
                    SetRect(rc, 1, 0x1b3, 0x66, 0x1c5); // 0x005e32b0
                else
                    SetRect(rc, 1, 0x196, 0x66, 0x1a8); // 0x005e32b0
                drawPartial(g_pCreateBS->OverlayHandle, (int)(rc), (int)(// 0x0046a173
                             ButtonRects[PressedButton]), 1);
                break;
            case 0x1f: g_0x00795494->draw((tagRECT*)(ButtonRects[31]), 1); break;
            case 0x20: g_0x00795498->draw((tagRECT*)(ButtonRects[32]), 1); break;
            case 0x21: g_0x0079549c->draw((tagRECT*)(ButtonRects[33]), 1); break;
            case 0x22: g_0x007954a0->draw((tagRECT*)(ButtonRects[34]), 1); break;
            case 0x23: g_0x007954a4->draw((tagRECT*)(ButtonRects[35]), 1); break;
            case 0x24: g_0x007954a8->draw((tagRECT*)(ButtonRects[36]), 1); break;
            case 0x25: g_0x007954ac->draw((tagRECT*)(ButtonRects[37]), 1); break;
            case 0x26: g_0x007954b0->draw((tagRECT*)(ButtonRects[38]), 1); break;
            case 0x27: g_0x007954b4->draw((tagRECT*)(ButtonRects[39]), 1); break;
            case 0x28: g_0x007954b8->draw((tagRECT*)(ButtonRects[40]), 1); break;
            case 0x29: g_0x007954bc->draw((tagRECT*)(ButtonRects[41]), 1); break;
            case 0x2a: g_0x007954c0->draw((tagRECT*)(ButtonRects[42]), 1); break;
            case 0x2b: g_0x007954fc->draw((tagRECT*)(ButtonRects[43]), 1); break;
            case 0x2c: g_0x007954fc->draw((tagRECT*)(ButtonRects[44]), 1); break;
            case 0x2d: g_0x0079552c->draw((tagRECT*)(ButtonRects[45]), 1); break;
            case 0x2e: g_0x00795530->draw((tagRECT*)(ButtonRects[46]), 1); break;
            case 0x2f: break;
            case 0x30:
                if (g_pDisplay->BmpWad[5] != 0)
                    g_0x00795504->draw((tagRECT*)(ButtonRects[48]), 1);
                break;
            case 0x31:
                if (g_pDisplay->BmpWad[5] != 0)
                    g_0x00795508->draw((tagRECT*)(ButtonRects[49]), 1);
                break;
            }
        }

        // 0x444250 -- common text-draw tail
        {
            if ((char)Gender != GENDER_MALE)
                g_0x007954fc->draw((tagRECT*)(ButtonRects[44]), 1);
            else
                g_0x007954fc->draw((tagRECT*)(ButtonRects[43]), 1);

            short len = (short)strlen(g_pCharCreateS->Character->Name);  // 0x005c69d0
            ((int)strcpy((char*)((int)buf), g_pCharCreateS->Character->Name));  // 0x005c63c0
            buf[len] = 0x5f;
            buf[len + 1] = 0;
            short w = (short)((strlen((const char*)((int)buf)) * 9) >> 1);  // 0x005c69d0
            g_pTextO->WriteTextHD((char*)((int)buf), 0xfa - w, 0x1ae, 0xa, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c

            // 0x4442e5 -- race image switch
            switch ((unsigned short)RaceIndex + 1) {
            case RACE_BARBARIAN:  g_0x00795494->draw((tagRECT*)(ButtonRects[31]), 1); break;
            case RACE_DARK_ELF:  g_0x00795498->draw((tagRECT*)(ButtonRects[32]), 1); break;
            case RACE_DWARF:  g_0x0079549c->draw((tagRECT*)(ButtonRects[33]), 1); break;
            case RACE_ERUDITE:  g_0x007954a0->draw((tagRECT*)(ButtonRects[34]), 1); break;
            case RACE_GNOME:  g_0x007954a4->draw((tagRECT*)(ButtonRects[35]), 1); break;
            case RACE_HALF_ELF:  g_0x007954a8->draw((tagRECT*)(ButtonRects[36]), 1); break;
            case RACE_HALFLING:  g_0x007954ac->draw((tagRECT*)(ButtonRects[37]), 1); break;
            case RACE_HIGH_ELF:  g_0x007954b0->draw((tagRECT*)(ButtonRects[38]), 1); break;
            case RACE_HUMAN:  g_0x007954b4->draw((tagRECT*)(ButtonRects[39]), 1); break;
            case RACE_OGRE:  g_0x007954b8->draw((tagRECT*)(ButtonRects[40]), 1); break;
            case RACE_TROLL:  g_0x007954bc->draw((tagRECT*)(ButtonRects[41]), 1); break;
            case RACE_WOOD_ELF:  g_0x007954c0->draw((tagRECT*)(ButtonRects[42]), 1); break;
            case RACE_IKSAR: g_0x00795530->draw((tagRECT*)(ButtonRects[46]), 1); break;
            case RACE_VAH_SHIR:
                if (g_pDisplay->BmpWad[5] != 0)
                    g_0x00795504->draw((tagRECT*)(ButtonRects[48]), 1);
                break;
            }

            // 0x44441d -- class availability loop
            int cls = 0;
            do {
                if (!Character->CheckClass( // 0x004bc730
                        (unsigned char)(unsigned char)RaceIndex, cls)) {
                    switch (cls) {
                    case CLASS_BARD - 1: g_0x00795534->draw((tagRECT*)(ButtonRects[0]), 1); break;
                    case CLASS_CLERIC - 1: g_0x00795538->draw((tagRECT*)(ButtonRects[1]), 1); break;
                    case CLASS_DRUID - 1: g_0x0079553c->draw((tagRECT*)(ButtonRects[2]), 1); break;
                    case CLASS_ENCHANTER - 1: g_0x00795540->draw((tagRECT*)(ButtonRects[3]), 1); break;
                    case CLASS_MAGICIAN - 1: g_0x00795544->draw((tagRECT*)(ButtonRects[4]), 1); break;
                    case CLASS_MONK - 1: g_0x00795548->draw((tagRECT*)(ButtonRects[5]), 1); break;
                    case CLASS_NECROMANCER - 1: g_0x0079554c->draw((tagRECT*)(ButtonRects[6]), 1); break;
                    case CLASS_PALADIN - 1: g_0x00795550->draw((tagRECT*)(ButtonRects[7]), 1); break;
                    case CLASS_RANGER - 1: g_0x00795554->draw((tagRECT*)(ButtonRects[8]), 1); break;
                    case CLASS_ROGUE - 1: g_0x00795558->draw((tagRECT*)(ButtonRects[9]), 1); break;
                    case CLASS_SHADOWKNIGHT - 1: g_0x0079555c->draw((tagRECT*)(ButtonRects[10]), 1); break;
                    case CLASS_SHAMAN - 1: g_0x00795560->draw((tagRECT*)(ButtonRects[11]), 1); break;
                    case CLASS_WARRIOR - 1: g_0x00795564->draw((tagRECT*)(ButtonRects[12]), 1); break;
                    case CLASS_WIZARD - 1: g_0x00795568->draw((tagRECT*)(ButtonRects[13]), 1); break;
                    case CLASS_BEASTLORD - 1:
                        if (g_pDisplay->BmpWad[5] != 0)
                            g_0x0079556c->draw((tagRECT*)(ButtonRects[49]), 1);
                        break;
                    }
                }
                cls++;
            } while (cls < 0xf);

            // 0x44456b -- selected-class image switch
            switch (ClassIndex) {
            case CLASS_BARD - 1: g_0x007954c8->draw((tagRECT*)(ButtonRects[0]), 1); break;
            case CLASS_CLERIC - 1: g_0x007954cc->draw((tagRECT*)(ButtonRects[1]), 1); break;
            case CLASS_DRUID - 1: g_0x007954d0->draw((tagRECT*)(ButtonRects[2]), 1); break;
            case CLASS_ENCHANTER - 1: g_0x007954d4->draw((tagRECT*)(ButtonRects[3]), 1); break;
            case CLASS_MAGICIAN - 1: g_0x007954d8->draw((tagRECT*)(ButtonRects[4]), 1); break;
            case CLASS_MONK - 1: g_0x007954dc->draw((tagRECT*)(ButtonRects[5]), 1); break;
            case CLASS_NECROMANCER - 1: g_0x007954e0->draw((tagRECT*)(ButtonRects[6]), 1); break;
            case CLASS_PALADIN - 1: g_0x007954e4->draw((tagRECT*)(ButtonRects[7]), 1); break;
            case CLASS_RANGER - 1: g_0x007954e8->draw((tagRECT*)(ButtonRects[8]), 1); break;
            case CLASS_ROGUE - 1: g_0x007954ec->draw((tagRECT*)(ButtonRects[9]), 1); break;
            case CLASS_SHADOWKNIGHT - 1: g_0x007954f0->draw((tagRECT*)(ButtonRects[10]), 1); break;
            case CLASS_SHAMAN - 1: g_0x007954f4->draw((tagRECT*)(ButtonRects[11]), 1); break;
            case CLASS_WARRIOR - 1: g_0x007954f8->draw((tagRECT*)(ButtonRects[12]), 1); break;
            case CLASS_WIZARD - 1: g_0x007954c4->draw((tagRECT*)(ButtonRects[13]), 1); break;
            case CLASS_BEASTLORD - 1:
                if (g_pDisplay->BmpWad[5] != 0)
                    g_0x00795508->draw((tagRECT*)(ButtonRects[49]), 1);
                break;
            }

            // 0x444697 -- stat readout
            sprintf((char*)(int)buf, (const char*)(int)"%d", PointsLeft);  // 0x005c5f6c; 0x005fb348
            xoff = (strlen((const char*)((int)buf)) * 9) >> 1;  // 0x005c69d0
            g_pTextO->WriteTextHD((char*)((int)buf), 0x24b - (short)xoff, // 0x0049bf8c
                0x23, 0, g_FontArial20, 1);   // 0x0063d3bc

            sprintf((char*)(int)buf, (const char*)(int)"%d",  // 0x005c5f6c; 0x005fb348
                Character->BaseSTR);
            nm = 0x24c - (short)((strlen((const char*)((int)buf)) * 9) >> 1);  // 0x005c69d0
            g_pTextO->WriteTextHD((char*)((int)buf), nm, 0x53, 7, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
            int w1;
            if (Character->PrimReq( // 0x004bc715
                    ClassIndex, 0) > 0) {
                g_pTextO->WriteTextHD((char*)((int)buf), nm, 0x53, 0xe, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
            sprintf((char*)(int)buf, (const char*)(int)"%d",  // 0x005c5f6c; 0x005fb348
                Character->BaseSTA);
            w1 = (strlen((const char*)((int)buf)) * 9) >> 1;  // 0x005c69d0
            } else {
                g_pTextO->WriteTextHD((char*)((int)buf), nm, 0x53, 0xa, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
            sprintf((char*)(int)buf, (const char*)(int)"%d",  // 0x005c5f6c; 0x005fb348
                Character->BaseSTA);
            w1 = (strlen((const char*)((int)buf)) * 9) >> 1;  // 0x005c69d0
            }

            if (Character->PrimReq( // 0x004bc715
                    ClassIndex, 3) > 0)
                g_pTextO->WriteTextHD((char*)((int)buf), 0x24c - (short)w1, 0x7b, 0xe, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
            else
                g_pTextO->WriteTextHD((char*)((int)buf), 0x24c - (short)w1, 0x7b, 0xa, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c

            sprintf((char*)(int)buf, (const char*)(int)"%d",  // 0x005c5f6c; 0x005fb348
                Character->BaseAGI);
            xoff = (strlen((const char*)((int)buf)) * 9) >> 1;  // 0x005c69d0
            if (Character->PrimReq( // 0x004bc715
                    ClassIndex, 2) > 0)
                g_pTextO->WriteTextHD((char*)((int)buf), 0x24c - (short)xoff, 0xa4, 0xe, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
            else
                g_pTextO->WriteTextHD((char*)((int)buf), 0x24c - (short)xoff, 0xa4, 0xa, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c

            sprintf((char*)(int)buf, (const char*)(int)"%d",  // 0x005c5f6c; 0x005fb348
                Character->BaseDEX);
            xoff = (strlen((const char*)((int)buf)) * 9) >> 1;  // 0x005c69d0
            if (Character->PrimReq( // 0x004bc715
                    ClassIndex, 1) > 0)
                g_pTextO->WriteTextHD((char*)((int)buf), 0x24c - (short)xoff, 0xcd, 0xe, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
            else
                g_pTextO->WriteTextHD((char*)((int)buf), 0x24c - (short)xoff, 0xcd, 0xa, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c

            sprintf((char*)(int)buf, (const char*)(int)"%d",  // 0x005c5f6c; 0x005fb348
                Character->BaseWIS);
            xoff = (strlen((const char*)((int)buf)) * 9) >> 1;  // 0x005c69d0
            if (Character->PrimReq( // 0x004bc715
                    ClassIndex, 5) > 0)
                g_pTextO->WriteTextHD((char*)((int)buf), 0x24c - (short)xoff, 0xf6, 0xe, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
            else
                g_pTextO->WriteTextHD((char*)((int)buf), 0x24c - (short)xoff, 0xf6, 0xa, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c

            sprintf((char*)(int)buf, (const char*)(int)"%d",  // 0x005c5f6c; 0x005fb348
                Character->BaseINT);
            xoff = (strlen((const char*)((int)buf)) * 9) >> 1;  // 0x005c69d0
            if (Character->PrimReq( // 0x004bc715
                    ClassIndex, 4) > 0)
                g_pTextO->WriteTextHD((char*)((int)buf), 0x24c - (short)xoff, 0x11e, 0xe, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
            else
                g_pTextO->WriteTextHD((char*)((int)buf), 0x24c - (short)xoff, 0x11e, 0xa, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c

            sprintf((char*)(int)buf, (const char*)(int)"%d",  // 0x005c5f6c; 0x005fb348
                Character->BaseCHA);
            int w6 = (strlen((const char*)((int)buf)) * 9) >> 1;  // 0x005c69d0
            if (Character->PrimReq( // 0x004bc715
                    ClassIndex, 6) > 0)
                g_pTextO->WriteTextHD((char*)((int)buf), 0x24c - (short)w6, 0x147, 0xe, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
            else
                g_pTextO->WriteTextHD((char*)((int)buf), 0x24c - (short)w6, 0x147, 0xa, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
        }
    } else if (mode == 1) {
        // 0x444a24 -- block 18
        SetRect(rc, 0, 0, 0x280, 0x1e0); // 0x005e32b0
        g_pDisplay->DrawOverlay(g_pCreateBS2->OverlayHandle, (tagRECT*)(rc), (tagPOINT*)(rc), 1); // 0x004a9b9b

        short pg = PressedButton;
        if (pg >= 0) {
            switch (pg) {
            case 0x1c: g_0x0079550c->draw((tagRECT*)(ButtonRects[28]), 1); break;
            case 0x1d: g_0x00795510->draw((tagRECT*)(ButtonRects[29]), 1); break;
            }
        }

        short sel = Deity;
        if (sel >= 0) {
        switch (sel) {
        case 0x0:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AGNOSTIC_CHARCREATE, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AGNOSTICS_WILL_NOT_COMMIT_TO_A, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THE_EXISTENCE_OR_NON_EXISTENCE_OF, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0x1:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_BERTOXXULOUS_THE_PLAGUEBRINGER, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_BERTOXXULOUS_BELIEVE_THE_ONLY, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_TRUTH_ON_NORRATH_IS_THAT_EVERYTHING, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THEY_VIEW_THE_DECAY_OF_FLESH, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ULTIMATE_BEAUTY_THE_SUBTLE_PURPLES_OF, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FRESH_BRUISE_THE_ALMOST_IRIDESCENT_YELLOW, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_GREEN_OF_AN_INFESTED_PUSTULE_ARE, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_OF_THE_THINGS_THAT_HIS_FOLLOWERS, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_IS_NOT_SURPRISING_THAT_MANY_OF, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_PURSUE_THE_DARK_ART_OF_NECROMANCY, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THEM_NOTHING_IS_MORE_DESIRABLE_THAN, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_SURROUNDED_BY_BEINGS_WHO_EVEN_IN, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_CONTINUE_TO_ROT_AND_DECAY_DO, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_TO_MEAN_THAT_HIS_FOLLOWERS_ARE, 0)), 0x118, 0x104, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_SEEK_A_QUICK_DEATH_TO_THE, 0)), 0x118, 0x113, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WISH_TO_LIVE_LONG_PAINFUL_LIVES, 0)), 0x118, 0x122, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THEIR_DARK_DISEASED_STAIN_ACROSS_ALL, 0)), 0x118, 0x131, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0x2:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_BRISTLEBANE_KING_OF_THIEVES, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_BRISTLEBANE_BELIEVE_IN_HAVING, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FUN_AT_THE_EXPENSE_OF_NEARLY, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ROGUES_JESTERS_GAMBLERS_AND_GYPSIES_ARE, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ALL_TYPICAL_FOLLOWERS_THEY_ARE_ALMOST, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ALWAYS_VERY_CHARMING_CLEVER_AND_WITTY, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_TRAITS_ALL_HIS_FOLLOWERS_SHOULD_STRIVE, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_POSSESS_MISCHIEF_IN_ALL_ITS_FORMS, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ENCOURAGED_PRACTICAL_JOKES_ARE_PERFORMED, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AS_IF_THEY_WERE_THE_HIGHEST, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FEW_OF_HIS_FOLLOWERS_ARE_OUTRIGHT, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THEIR_DESIRES_BUT_IT_IS_BEST, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_LEAST_ONE_EYE_ON_YOUR_PURSE, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ABOUT_AND_NEVER_LET_ONE_DEAL, 0)), 0x118, 0x104, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_KINGS_COURT, 0)), 0x118, 0x114, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0x3:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_CAZIC_THULE_THE_FACELESS, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_CAZIC_THULE_FEAR_THEIR, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_BELIEVE_THAT_ONLY_BY_CAUSING_TERROR, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_OTHERS_WILL_THEY_BE_SPARED_HIS, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WRATH_THEY_STRIVE_TO_BEAT_DOWN, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_SUPPRESS_ALL_HOPE_FEAR_RULES_THEIR, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AND_THROUGH_FEAR_THEY_RULE_THE, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_OTHERS_PAIN_MISERY_VIOLENCE_TORTURE, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AND_LIVING_SACRIFICE_ARE_THE_TOOLS, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_CAZICITE_MANY_LIZARDMAN_TRIBES_ARE_DEVOUT, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_BUT_HIS_NUMBER_OF_HUMANOID, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_PATRONS_GROWS_DAILY_A_COLD_SHADOW, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ENGULFING_THE_BRIGHT_SPOTS_OF_NORRATH, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_TWISTED_NIGHTMARE_OF_HORROR_AND_PAIN, 0)), 0x118, 0x104, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0x4:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_INNORUUK_THE_PRINCE_OF_HATE, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_INNORUUK_INCLUDE_NEARLY_THE, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ENTIRE_DARK_ELVEN_RACE_WHO_REGARD, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THEIR_FATHER_THEY_BELIEVE_THAT_HATE, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_CREATIVE_FORCE_OR_RATHER_THE_CREATIVE, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FORCE_IN_THE_UNIVERSE_CREATIVITY_IS, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_OF_DESTRUCTION_LOVE_AND_KINDNESS_ARE, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOR_THOSE_TOO_IGNORANT_TO_KNOW, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WANT_OR_TOO_COWARDLY_TO_DO, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_TO_OBTAIN_THEIR_ENDS_IT_IS, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THE_TOTAL_DISDAIN_OF_ONES_ENEMIES, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_CAN_GAIN_TRUE_POWER_OVER_THEM, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_MERCY_HAVE_NO_POWER_WHEN_CONFRONTED, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_CONTEMPT_AND_VICIOUSNESS_IT_IS_THE, 0)), 0x118, 0x104, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_BELIEF_OF_HIS_FOLLOWERS_THAT_IF, 0)), 0x118, 0x113, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_HATE_STRONG_ENOUGH_THEY_COULD_DESTROY, 0)), 0x118, 0x122, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_OF_NORRATH, 0)), 0x118, 0x131, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0x5:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_KARANA_THE_RAINKEEPER, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_KARANA_BELIEVE_IN_THE, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_POWER_OF_STORMS_THEY_WORSHIP_THE, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_GIVING_POWER_OF_THE_RAIN_AND, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_DESTRUCTIVE_FORCE_OF_A_SANDSTORM_OR, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_HURRICANE_THE_FOLLOWERS_OF_KARANA_ARE, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_RURAL_HUMANOIDS_FARMERS_RANCHERS_HUNTERS, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AND_THE_LIKE_THEY_WILL_OFTEN, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FROM_THE_ELEMENTS_TO_STRANGERS_MANY, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_LIVE_A_NOMADIC_LIFESTYLE, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_TRAVELING_WHERE_THE_WINDS_TAKE_THEM, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ARE_HUMBLE_GENEROUS_PEOPLE_WHO_VALUE, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_STRENGTH_AND_HONESTY_AND_BROOK_NO, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_OF_KARANA_AND_HIS_WORK_FOR, 0)), 0x118, 0x104, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ONLY_THROUGH_HIS_WISDOM_AND_KINDNESS, 0)), 0x118, 0x113, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ALL_OF_NORRATH_IS_NOT_CONSUMED, 0)), 0x118, 0x122, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_TEMPEST, 0)), 0x118, 0x131, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0x6:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_EROLLISI_MARR_THE_QUEEN_OF_LOVE, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_EROLLISI_MARR_CLING_TO, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_BELIEF_THAT_LOVE_CONQUERS_ALL_IT, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_POINTED_OUT_THAT_WHILE_LOVE_IS, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_PEACEFUL_CONCEPT_EROLLISIS_WORSHIPPERS_ARE, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_NOT_PACIFISTS_THEY_WOULD_LIKE_TO, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WORLD_WHERE_EVERYONE_LOVES_EVERYONE_ELSE, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_VIOLENCE_DOES_NOT_EXIST_BUT_THEY, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_NAIVE_ENOUGH_TO_THINK_THAT_NORRATH, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WORLD_THEY_HAVE_PASSIONATE_LOVES_OF, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_PLACES_AND_IDEALS_AND_ARE_MORE, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WILLING_TO_FIGHT_AND_DIE_TO, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THINGS_THE_DREAM_OF_EVERY_FOLLOWER, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_EROLLISI_IS_TO_DIE_IN_SELFLESS, 0)), 0x118, 0x104, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_SOMEONE_OR_SOMETHING_THEY_LOVE_MANY, 0)), 0x118, 0x113, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_PALADINS_HEAR_THE_TRUE_CALLING_OF, 0)), 0x118, 0x122, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_HEARTS_AND_FOLLOW_EROLLISI_MARR, 0)), 0x118, 0x131, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0x7:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_MITHANIEL_MARR_THE_LIGHTBEARER, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_MITHANIEL_MARR_BELIEVE_THAT, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_VALOR_IS_WHAT_SEPARATES_CIVILIZED_BEINGS, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FROM_BEASTS_HIS_FOLLOWERS_LIVE_BY, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_MORAL_CODE_THAT_PRIZES_TRUTH_HONOR, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_CHARITY_THEY_ARE_CHAMPIONS_OF_THE, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_DOWNTRODDEN_AND_THE_MOST_NOBLE_OF, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_HIS_FOLLOWERS_STRIVE_TO_RID_NORRATH, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THINGS_DARK_AND_EVIL_OFTEN_SACRIFICING, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THEMSELVES_IN_THIS_NEVER_ENDING_QUEST, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WILL_NOT_REST_UNTIL_THE_DAY, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_NORRATH_IS_CLEANSED_IN_MITHANIELS_LIGHT, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THEY_TAKE_THEMSELVES_AND_THEIR_DUTY, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_SERIOUSLY_AND_HAVE_LITTLE_PATIENCE_FOR, 0)), 0x118, 0x104, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_MISCHIEF_OR_MAYHEM_MANY_PALADINS_ARE, 0)), 0x118, 0x113, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_DEVOUT_SERVANTS_OF_MITHANIEL_MARR, 0)), 0x118, 0x122, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0x8:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_RODCET_NIFE_THE_PRIME_HEALER, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_RODCET_NIFE_TAKE_AN, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_TO_FIGHT_DISEASE_AND_DEATH_UNTIL, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_OTHER_FINALLY_CLAIMS_THEM_THEY_ARE, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_GENEROUS_AND_HUMBLE_ASKING_LITTLE_MORE, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THEIR_BENEFICIARIES_THAN_THAT_THEY_PASS, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ON_THE_KINDNESS_TO_OTHERS_THEY, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_CONTENT_TO_DEAL_WITH_THE_EFFECTS, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AND_DEATH_AFTER_THEY_OCCUR_AND, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_SEEK_TO_DESTROY_THE_SOURCES_OF, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_HEALERS_AND_MYSTICS_ARE_TYPICAL_FOLLOWERS, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_BUT_MANY_NOBLE_RANGERS_AND_PALADINS, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_HAVE_TAKEN_THE_NIFE_OATH_THEY, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THROUGH_FAITH_IN_THE_PRIME_HEALER, 0)), 0x118, 0x104, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WOUNDED_HEART_OF_THE_UNIVERSE_SHALL, 0)), 0x118, 0x113, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_BE_MENDED_AND_DEATHS_DARK_SHADOW, 0)), 0x118, 0x122, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_NEVER_BE_SEEN_AGAIN, 0)), 0x118, 0x131, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0x9:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_PREXUS_THE_OCEANLORD, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_THE_OCEANLORD_BELIEVE_TRUE, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_POWER_LIES_IN_THE_VAST_DEPTHS, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_OCEANS_THEY_BELIEVE_THAT_EONS_AGO, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FIRST_FORMED_IN_THE_MURKY_DEPTHS, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ONE_DAY_THE_OCEANS_SHALL_RISE, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_EMBRACE_THE_FAITHFUL_AND_CONSUME_THOSE, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ARE_UNWORTHY_THE_OCEANLORDS_SERVANTS_TEND, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_TO_LIVE_AND_WORK_NEAR_ON, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_BODIES_OF_WATER_THEY_SEEK_TO, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WORD_OF_PREXUS_TO_ALL_WHO, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_DEFEND_THE_OCEANS_AND_SEAS_OF, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AGAINST_ANY_WHO_WOULD_CAUSE_THEM, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_MANY_SAILORS_AND_FISHERMAN_ARE_FOLLOWERS, 0)), 0x118, 0x104, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_PREXUS_CHARCREATE, 0)), 0x118, 0x113, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0xa:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_QUELLIOUS_THE_TRANQUIL, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_THE_TRANQUIL_SEEK_PEACE, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ARE_NOT_STRICT_PACIFISTS_HOWEVER_AND, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FIGHT_TO_DEFEND_THEMSELVES_AND_THOSE, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_CARE_ABOUT_THE_PEACE_THEY_SEEK, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ONE_THEY_WISH_TO_KNOW_ALL, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ABOUT_THEMSELVES_AND_THE_WORLD_AROUND, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THEY_THIRST_FOR_THE_KNOWLEDGE_OF, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_SELVES_AND_STRIVE_TO_HELP_OTHERS, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ENLIGHTENMENT_IT_IS_THROUGH_THE_SHARING, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THIS_KNOWLEDGE_THAT_THEY_BELIEVE_UNIVERSAL, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_PEACE_CAN_BE_OBTAINED_IF_EVERY, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FULLY_UNDERSTOOD_ITSELF_AND_ITS_NEIGHBORS, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THERE_WOULD_BE_NO_NEED_FOR, 0)), 0x118, 0x104, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_QUELLIOUS_TYPICALLY_FOLLOW_A, 0)), 0x118, 0x113, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_NOMADIC_LIFESTYLE_CONSTANTLY_QUESTING_FOR, 0)), 0x118, 0x122, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_KNOWLEDGE_AND_HOPING_TO_FIND_THEMSELVES, 0)), 0x118, 0x131, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ALONG_THE_WAY, 0)), 0x118, 0x140, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0xb:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_SOLUSEK_RO_THE_BURNING_PRINCE, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_SOLUSEK_RO_BELIEVE_IN, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AND_UNBRIDLED_POWER_OF_FIRE_FIRE, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THE_WORLD_AND_IN_FIRE_SHALL, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_TRUE_AGGRESSIVE_ACTION_IS_THE_ONLY, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ONE_TO_OBTAIN_WHAT_IS_DESIRED, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_GAINED_BY_SUPERIOR_FORCE_FOLLOWERS_OF, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_HAVE_LITTLE_FEAR_THEY_ARE_BOLD, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AND_SAY_WHAT_THEY_MEAN_AND, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_SOCIAL_GRACES_ARE_SOMETHING_THEY_NEITHER, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_POSSESS_NOR_DESIRE_THEY_DEMAND_THE, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_OF_THEIR_PEERS_AND_MORE_OFTEN, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_IT_AS_WELL_THOSE_WHO_SEEK, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_POWER_FOLLOW_SOLUSEK_RO_AND_THUS, 0)), 0x118, 0x104, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WIZARDS_TURN_TO_HIS_BURNING_EMBRACE, 0)), 0x118, 0x113, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0xc:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_BRELL_SERILIS_THE_DUKE_OF_BELOW, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_BRELL_SERILIS_BELIEVE_THAT, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_SURFACE_WORLD_IS_A_WASTE_OF, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FIND_TRUE_HAPPINESS_IN_THE_CAVES, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AND_TUNNELS_THAT_PERFORATE_THE_BELLY, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_NORRATH_BUT_THIS_IS_ONE_OF, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THAT_ALL_THE_FOLLOWERS_OF_BRELL, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AGREE_UPON_THERE_ARE_MANY_DIFFERENT, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FACTIONS_WHO_ALL_WORSHIP_BRELL_THE, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_RUNNY_EYE_GOBLIN_CLAN_CLAIMS_THAT, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THEIR_FATHER_MUCH_TO_THE_DISGUST, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_DWARVES_OF_KALADIM_WHO_KNOW_THAT, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_DWARVES_ARE_THE_TRUE_CHILDREN_OF, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THE_VICIOUS_GNOLLS_OF_PAW_DISAGREE, 0)), 0x118, 0x104, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ENTIRELY_FOR_WAS_IT_NOT_BRELL, 0)), 0x118, 0x113, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THEM_OUT_OF_THE_SACRED_CLAY, 0)), 0x118, 0x122, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_BRELL_SERILIS_CAN_BE, 0)), 0x118, 0x131, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_IN_ONE_FORM_OR_ANOTHER_NEARLY, 0)), 0x118, 0x140, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ENTER_THE_UNDERFOOT_OF_NORRATH, 0)), 0x118, 0x14f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0xd:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THE_TRIBUNAL_THE_SIX_HAMMERS, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_THE_TRIBUNAL_SEEK_ONE, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ABOVE_ALL_ELSE_JUSTICE_WHILE_SOME, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_TO_EXPRESS_THIS_DESIRE_BY_PURSUING, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AS_GUARDS_OR_MAGISTRATES_TRUE_BELIEVERS, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THE_TRIBUNAL_DO_NOT_RECOGNIZE_THE, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ANY_COURT_ON_NORRATH_AND_ENFORCE, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_TRIBUNALS_SENSE_OF_ULTIMATE_JUSTICE_ON, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_REST_OF_THE_POPULATION_RETRIBUTION, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_VENGEANCE_AND_PUNISHMENT_ARE_SACRED_DUTIES, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_THE_TRIBUNAL_ARE_METHODICAL, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_PATIENT_AND_JUST_THEY_MUST_BE, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_IS_THEIR_BELIEF_THAT_IF_THEY, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_INNOCENT_THE_TRIBUNAL_WILL_PASS_JUDGMENT, 0)), 0x118, 0x104, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AGAINST_THEM_AND_DOOM_THEM_TO, 0)), 0x118, 0x113, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_OF_ENDLESS_TORMENT, 0)), 0x118, 0x122, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0xe:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_TUNARE_THE_MOTHER_OF_ALL, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_TUNARE_BELIEVE_THAT_WE, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_TUNARES_CHILDREN_THE_CHILDREN_OF_TUNARE, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_SEEK_TO_HELP_NORRATH_WHICH_THEY, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_BE_A_LIVING_AND_BREATHING_BEING, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AND_GROW_FOLLOWERS_BELIEVE_THAT_THE, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_OF_NORRATH_GAVE_BIRTH_TO_TUNARE, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ALL_LIFE_HAS_SPRUNG_FORTH_THUS, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WORSHIPPING_AND_PROTECTING_THE_LAND, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_ARE_PAYING_HOMAGE_AND_RESPECT, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THE_MOTHER_OF_THEIR_MOTHER_WHO, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_PROTECTS_AND_PROVIDES_FOR_THEM_FOLLOWERS, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_OF_TUNARE_WILL_FIGHT_TO_THE, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_NATURE_IN_ALL_ITS_FORMS_MANY, 0)), 0x118, 0x104, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_RANGERS_AND_A_GREAT_MANY_ELVES, 0)), 0x118, 0x113, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WAYS_OF_TUNARE, 0)), 0x118, 0x122, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0xf:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_VEESHAN_THE_WURMQUEEN, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_NON_DRAGON_FOLLOWERS_OF_VEESHAN_BELIEVE, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_DRAGONKIND_IS_SUPERIOR_TO_ALL_OTHER, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_LIFE_THEY_SWEAR_ALLEGIANCE_TO_THE, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_OF_DRAGONS_AND_OFTEN_SACRIFICE_THEMSELVES, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THEIR_LOVED_ONES_TO_ONE_OF, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_RETURN_FOR_THIS_UNDYING_DEVOTION_VEESHAN, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_VERY_PROTECTIVE_AND_GENEROUS_TO_HER, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_MANY_HUMANOIDS_HAVE_GAINED_GREAT, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_RICHES_AND_ANCIENT_KNOWLEDGE_THROUGH, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_SERVITUDE_TO_THE_WURMS_BUT_THESE, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WITH_A_HIGH_PRICE_KNOWING_THAT, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THAN_CATTLE_TO_THE_DRAGONS_AND, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_CAN_TAKE_YOUR_MESSY_LIFE_WHENEVER, 0)), 0x118, 0x104, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THEM_TO_MOST_FOLLOWERS_OF_VEESHAN, 0)), 0x118, 0x113, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_SERVING_A_DEITY_IS_ITS_OWN, 0)), 0x118, 0x122, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        case 0x10:
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_RALLOS_ZEK_THE_WARLORD, 0)), 0x118, 0x3c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FOLLOWERS_OF_RALLOS_ZEK_BELIEVE_IN, 0)), 0x118, 0x50, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_SURVIVAL_OF_THE_STRONG_AND_EXTINCTION, 0)), 0x118, 0x5f, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WEAK_THE_HEAT_OF_BATTLE_IS, 0)), 0x118, 0x6e, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ENLIGHTENMENT_CAN_BE_GAINED_THE_UNIVERSE, 0)), 0x118, 0x7d, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WAS_FORMED_BY_CONFLICT_AND_IN, 0)), 0x118, 0x8c, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WILL_END_THE_VICTORS_WILL_FEAST, 0)), 0x118, 0x9b, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_REMAINS_OF_THE_FALLEN_NO_RESPECT, 0)), 0x118, 0xaa, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_IS_GIVEN_TO_THE_DEAD_FOR, 0)), 0x118, 0xb9, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_WORTHY_THEIR_HEARTS_WOULD_STILL_PUMP, 0)), 0x118, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_THROUGH_THEIR_VEINS_AND_NOT_UPON, 0)), 0x118, 0xd7, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_NORRATH_FOLLOWERS_OF_RALLOS_ZEK_ARE, 0)), 0x118, 0xe6, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_EXCLUSIVELY_WARRIORS, 0)), 0x118, 0xf5, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
            break;
        }
        }

        // 0x4475d7 -- deity list loop
        {
            int* rr;
            i = (rr = (int*)&ButtonRects[50][1], 0x32);
            nm = (int)DeityNames[0];   // on purpose: nm is the one int local the original reuses (an x position elsewhere); here it walks DeityNames, a row (0x1E) per button
            do {
                switch (i) {
                case 0x32: xoff = 0x3c; break;
                case 0x33: case 0x34: xoff = 0xa; break;
                case 0x36: xoff = 0xd; break;
                case 0x37: xoff = 0x1e; break;
                case 0x39: case 0x3a: xoff = 0x12; break;
                case 0x3b: xoff = 0x1c; break;
                case 0x35: case 0x3c: xoff = 0x28; break;
                case 0x3d: xoff = 0x9; break;
                case 0x3e: xoff = 0xe; break;
                case 0x38: case 0x40: xoff = 0xf; break;
                case 0x3f: case 0x41: xoff = 0x19; break;
                case 0x42: xoff = 0x2b; break;
                }
                int race = (unsigned short)RaceIndex + 1;
                if (race == RACE_HUMAN)           { if (!Character->HumanCanWorship((char)ClassIndex, (char)(i - 0x32))) goto notok; } // 0x004bc8ee
                else if (race == RACE_HIGH_ELF)           { if (!Character->HighElfCanWorship((char)ClassIndex, (char)(i - 0x32))) goto notok; } // 0x004bc9de
                else if (race == RACE_DARK_ELF)           { if (!Character->DarkElfCanWorship((char)ClassIndex, (char)(i - 0x32))) goto notok; } // 0x004bca0a
                else if (race == RACE_HALF_ELF)           { if (!Character->HalfElfCanWorship((char)ClassIndex, (char)(i - 0x32))) goto notok; } // 0x004bca36
                else if (race == RACE_DWARF)           { if (!Character->DwarfCanWorship((char)ClassIndex, (char)(i - 0x32))) goto notok; } // 0x004bca71
                else if (race == RACE_OGRE)         { if (!Character->OgreCanWorship((char)ClassIndex, (char)(i - 0x32))) goto notok; } // 0x004bcac9
                else if (race == RACE_TROLL)           { if (!Character->TrollCanWorship((char)ClassIndex, (char)(i - 0x32))) goto notok; } // 0x004bca9d
                else if (race == RACE_ERUDITE)           { if (!Character->EruditeCanWorship((char)ClassIndex, (char)(i - 0x32))) goto notok; } // 0x004bc96c
                else if (race == RACE_GNOME)         { if (!Character->GnomeCanWorship((char)ClassIndex, (char)(i - 0x32))) goto notok; } // 0x004bcb27
                else if (race == RACE_HALFLING)         { if (!Character->HalflingCanWorship((char)ClassIndex, (char)(i - 0x32))) goto notok; } // 0x004bcaf5
                else if (race == RACE_WOOD_ELF)           { if (!Character->ElfCanWorship((char)ClassIndex, (char)(i - 0x32))) goto notok; } // 0x004bc9ac
                else if (race == RACE_BARBARIAN)           { if (!Character->BarbarianCanWorship((char)ClassIndex, (char)(i - 0x32))) goto notok; } // 0x004bc92a
                else if (race == RACE_IKSAR)        { if (!Character->IksarCanWorship((char)ClassIndex, (char)(i - 0x32))) goto notok; } // 0x004bcb53
                else if (race == RACE_VAH_SHIR)        { if (!Character->VahShirCanWorship((char)ClassIndex, (char)(i - 0x32))) goto notok; } // 0x004bcb7f
                else {
                    g_0x00795584->tex = g_pCreateBS2->OverlayHandle;
                    SetRect(g_0x00795584->rect, 0x20, 0x36, 0xe7, 0x4c); // 0x005e32b0
                ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)((int*)((char*)rr + (i - 0x32) * 0x10 - 4)), 1);
                ((int)strcpy((char*)((int)buf), (const char*)(nm)));  // 0x005c63c0
                xoff += 0x20;
                g_pTextO->WriteTextHD((char*)((int)buf), (short)xoff, *(int*)((char*)rr + (i - 0x32) * 0x10) + 2, 0, g_FontArial20, 1);                    goto after; // 0x0063d3bc; 0x0049bf8c
                }

                if (Deity == i - 0x32
                    || PressedButton == i) {
                        g_0x00795584->tex = g_pCreateBS2->OverlayHandle;
                        SetRect(g_0x00795584->rect, 0x20, 0x1d, 0xe7, 0x33); // 0x005e32b0
                ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)((int*)((char*)rr + (i - 0x32) * 0x10 - 4)), 1);
                ((int)strcpy((char*)((int)buf), (const char*)(nm)));  // 0x005c63c0
                xoff += 0x20;
                g_pTextO->WriteTextHD((char*)((int)buf), (short)xoff, *(int*)((char*)rr + (i - 0x32) * 0x10) + 2, 0, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
                    } else {
                        g_0x00795584->tex = g_pCreateBS2->OverlayHandle;
                        SetRect(g_0x00795584->rect, 0x20, 0x4f, 0xe7, 0x65); // 0x005e32b0
                ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)((int*)((char*)rr + (i - 0x32) * 0x10 - 4)), 1);
                ((int)strcpy((char*)((int)buf), (const char*)(nm)));  // 0x005c63c0
                xoff += 0x20;
                g_pTextO->WriteTextHD((char*)((int)buf), (short)xoff, *(int*)((char*)rr + (i - 0x32) * 0x10) + 2, 0, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
                }
                goto after;
notok:
                    g_0x00795584->tex = g_pCreateBS2->OverlayHandle;
                    SetRect(g_0x00795584->rect, 0x20, 0x36, 0xe7, 0x4c); // 0x005e32b0
                ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)((int*)((char*)rr + (i - 0x32) * 0x10 - 4)), 1);
                ((int)strcpy((char*)((int)buf), (const char*)(nm)));  // 0x005c63c0
                xoff += 0x20;
                g_pTextO->WriteTextHD((char*)((int)buf), (short)xoff, *(int*)((char*)rr + (i - 0x32) * 0x10) + 2, 0, g_FontArial20, 1); // 0x0063d3bc; 0x0049bf8c
after:
                i++;
                nm += 0x1e;

            } while (i < 0x43);
        }
    } else if (mode == 2) {
        // 0x44791f
        int (__stdcall *SR)(int* lprc, int l, int t, int r, int b) = SetRect; // 0x005e32b0
        SR(rc, 0, 0, 0x280, 0x1e0);
        g_pDisplay->DrawOverlay(g_pCreateBS5->OverlayHandle, (tagRECT*)(rc), (tagPOINT*)(rc), 1); // 0x004a9b9b

        short v = (short)(0x1ae - (StartCity * 0x2e) / 0xc);
        SR(rc, 0x1c8, v, 0x1d2, v + 0xb);
        g_0x00795578->draw((tagRECT*)(rc), 1);

        if (PressedButton == 0x1c)
            SR(rc, 0xd3, 0x140, 0x10f, 0x15c);
        else
            SR(rc, 0x231, 0x1b6, 0x26d, 0x1d2);
        drawPartial(g_pCharCreateS->OverlayHandle, (int)(rc), (int)(ButtonRects[28]), 1); // 0x0046a173

        if (PressedButton == 0x1d) {
            SR(rc, 0xd3, 0x123, 0x10f, 0x13f);
            drawPartial(g_pCharCreateS->OverlayHandle, (int)(rc), (int)(ButtonRects[29]), 1); // 0x0046a173
        }

        int* rp = ButtonRects[74];
        i = 0x4a;
        do {
            if (i - 0x4a == StartCity)
                drawPartial(g_pCreateBS4->OverlayHandle, (int)(rp), (int)(rp), 1); // 0x0046a173
            else if (Character->CityCanStart((short)(i - 0x4a), // 0x004bcbe9
                        RaceIndex, Deity,
                        ClassIndex))
                drawPartial(g_pCreateBS3->OverlayHandle, (int)(rp), (int)(rp), 1); // 0x0046a173
            i++;
            rp += 4;
        } while (i <= 0x52);

        if (g_pDisplay->BmpWad[2] != 0) {
            if (StartCity == 0xc)
                drawPartial(g_pCreateBS4->OverlayHandle, (int)(ButtonRects[47]), (int)(// 0x0046a173
                             ButtonRects[47]), 1);
            else if (Character->CityCanStart(0xc, // 0x004bcbe9
                        RaceIndex, Deity,
                        ClassIndex))
                drawPartial(g_pCreateBS3->OverlayHandle, (int)(ButtonRects[47]), (int)(// 0x0046a173
                             ButtonRects[47]), 1);
        }

        int color = 0xa;
        if (StartCity == 0xa)
            drawPartial(g_pCreateBS4->OverlayHandle, (int)(ButtonRects[84]), (int)(// 0x0046a173
                         ButtonRects[84]), 1);
        else if (Character->CityCanStart(0xa, // 0x004bcbe9
                    RaceIndex, Deity,
                    ClassIndex))
            drawPartial(g_pCreateBS3->OverlayHandle, (int)(ButtonRects[84]), (int)(// 0x0046a173
                         ButtonRects[84]), 1);
        else
            drawPartial(g_pCreateBS5->OverlayHandle, (int)(ButtonRects[84]), (int)(// 0x0046a173
                         ButtonRects[84]), 1);

        if (StartCity == 0x9)
            drawPartial(g_pCreateBS4->OverlayHandle, (int)(ButtonRects[83]), (int)(// 0x0046a173
                         ButtonRects[83]), 1);
        else if (Character->CityCanStart(0x9, // 0x004bcbe9
                    RaceIndex, Deity,
                    ClassIndex))
            drawPartial(g_pCreateBS3->OverlayHandle, (int)(ButtonRects[83]), (int)(// 0x0046a173
                         ButtonRects[83]), 1);
        else
            drawPartial(g_pCreateBS5->OverlayHandle, (int)(ButtonRects[83]), (int)(// 0x0046a173
                         ButtonRects[83]), 1);

        if (StartCity == 0xb)
            drawPartial(g_pCreateBS4->OverlayHandle, (int)(ButtonRects[85]), (int)(// 0x0046a173
                         ButtonRects[85]), 1);
        else if (Character->CityCanStart(0xb, // 0x004bcbe9
                    RaceIndex, Deity,
                    ClassIndex))
            drawPartial(g_pCreateBS3->OverlayHandle, (int)(ButtonRects[85]), (int)(// 0x0046a173
                         ButtonRects[85]), 1);

        if (Character->CityCanStart( // 0x004bcbe9
                StartCity,
                RaceIndex, Deity,
                ClassIndex)) {
            ((int)strcpy((char*)((int)buf), (const char*)((int)g_pStringTable->getString(STR_YOU_MAY_BEGIN_HERE, 0))));  // 0x007f9490; 0x005c63c0; 0x00550efe
        } else {
            ((int)strcpy((char*)((int)buf), (const char*)((int)g_pStringTable->getString(STR_YOU_MAY_NOT_BEGIN_HERE, 0))));  // 0x007f9490; 0x005c63c0; 0x00550efe
            color = 0xd;
        }

        switch (StartCity) {
        case 0x0: g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_ERUDIN_CITY_OF_THE_ERUDITES, 0)), 0x1e, 0x17c, color, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
                  g_pTextO->WriteTextHD((char*)((int)buf), 0x1e, 0x18b, color, g_FontArial16, 1); break; // 0x0063d3b8; 0x0049bf8c
        case 0x1: g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_QEYNOS_CITY_OF_MEN, 0)), 0x1e, 0x17c, color, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
                  g_pTextO->WriteTextHD((char*)((int)buf), 0x1e, 0x18b, color, g_FontArial16, 1); break; // 0x0063d3b8; 0x0049bf8c
        case 0x2: g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_HALAS_CITY_OF_THE_BARBARIANS, 0)), 0x1e, 0x17c, color, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
                  g_pTextO->WriteTextHD((char*)((int)buf), 0x1e, 0x18b, color, g_FontArial16, 1); break; // 0x0063d3b8; 0x0049bf8c
        case 0x3: g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_RIVERVALE_CITY_OF_THE_HALFLINGS, 0)), 0x1e, 0x17c, color, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
                  g_pTextO->WriteTextHD((char*)((int)buf), 0x1e, 0x18b, color, g_FontArial16, 1); break; // 0x0063d3b8; 0x0049bf8c
        case 0x4: g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FREEPORT_CITY_OF_MEN, 0)), 0x1e, 0x17c, color, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
                  g_pTextO->WriteTextHD((char*)((int)buf), 0x1e, 0x18b, color, g_FontArial16, 1); break; // 0x0063d3b8; 0x0049bf8c
        case 0x5: g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_NERIAK_CITY_OF_THE_DARK_ELVES, 0)), 0x1e, 0x17c, color, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
                  g_pTextO->WriteTextHD((char*)((int)buf), 0x1e, 0x18b, color, g_FontArial16, 1); break; // 0x0063d3b8; 0x0049bf8c
        case 0x6: g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_GROBB_CITY_OF_THE_TROLLS, 0)), 0x1e, 0x17c, color, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
                  g_pTextO->WriteTextHD((char*)((int)buf), 0x1e, 0x18b, color, g_FontArial16, 1); break; // 0x0063d3b8; 0x0049bf8c
        case 0x7: g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_OGGOK_CITY_OF_THE_OGRES, 0)), 0x1e, 0x17c, color, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
                  g_pTextO->WriteTextHD((char*)((int)buf), 0x1e, 0x18b, color, g_FontArial16, 1); break; // 0x0063d3b8; 0x0049bf8c
        case 0x8: g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_KALADIM_CITY_OF_THE_DWARVES, 0)), 0x1e, 0x17c, color, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
                  g_pTextO->WriteTextHD((char*)((int)buf), 0x1e, 0x18b, color, g_FontArial16, 1); break; // 0x0063d3b8; 0x0049bf8c
        case 0x9: g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_KELETHIN_CITY_OF_THE_ELVES, 0)), 0x1e, 0x17c, color, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
                  g_pTextO->WriteTextHD((char*)((int)buf), 0x1e, 0x18b, color, g_FontArial16, 1); break; // 0x0063d3b8; 0x0049bf8c
        case 0xa: g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_FELWITHE_CITY_OF_THE_HIGH_ELVES, 0)), 0x1e, 0x17c, color, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
                  g_pTextO->WriteTextHD((char*)((int)buf), 0x1e, 0x18b, color, g_FontArial16, 1); break; // 0x0063d3b8; 0x0049bf8c
        case 0xb: g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_AKANON_CITY_OF_THE_GNOMES, 0)), 0x1e, 0x17c, color, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
                  g_pTextO->WriteTextHD((char*)((int)buf), 0x1e, 0x18b, color, g_FontArial16, 1); break; // 0x0063d3b8; 0x0049bf8c
        case 0xc: g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_CABILIS_CITY_OF_THE_IKSAR, 0)), 0x1e, 0x17c, color, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
                  g_pTextO->WriteTextHD((char*)((int)buf), 0x1e, 0x18b, color, g_FontArial16, 1); break; // 0x0063d3b8; 0x0049bf8c
        case 0xd: g_pTextO->WriteTextHD((char*)((int)g_pStringTable->getString(STR_SHAR_VAHL_CITY_OF_THE_VAH, 0)), 0x1e, 0x17c, color, g_FontArial16, 1); // 0x0063d3b8; 0x007f9490; 0x00550efe ; 0x0049bf8c
                  g_pTextO->WriteTextHD((char*)((int)buf), 0x1e, 0x18b, color, g_FontArial16, 1); break; // 0x0063d3b8; 0x0049bf8c
        }
    } else if (mode == 3) {
        // 0x447e42
        SetRect(rc, 0, 0, 0x280, 0x1e0); // 0x005e32b0
        g_pDisplay->DrawOverlay(g_pCreateBS6->OverlayHandle, (tagRECT*)(rc), (tagPOINT*)(rc), 1); // 0x004a9b9b
        drawPartial(g_pCharCreateS->OverlayHandle, (int)(ButtonRects[86]), (int)(// 0x0046a173
                     ButtonRects[86]), 1);
        drawPartial(g_pCharCreateS->OverlayHandle, (int)(ButtonRects[87]), (int)(// 0x0046a173
                     ButtonRects[87]), 1);

        short p = PressedButton;
        if (p >= 0) {
            switch (p) {
            case 0x56:
                SetRect(rc, 0xd3, 0x123, 0x10f, 0x13f); // 0x005e32b0
                drawPartial(g_pCharCreateS->OverlayHandle, (int)(rc), (int)(ButtonRects[86]), 1); // 0x0046a173
                break;
            case 0x57:
                SetRect(rc, 0xd3, 0x140, 0x10f, 0x15c); // 0x005e32b0
                drawPartial(g_pCharCreateS->OverlayHandle, (int)(rc), (int)(ButtonRects[87]), 1); // 0x0046a173
                break;
            }
        }

        if (SourceText[0] != 0) {
            if (RecordCount > 0) {
                nm = 0x32;
                char* tp = TextRecords;
                int k = 0;
                do {
                    g_pTextO->WriteTextHD((char*)((int)tp), 0x23, nm, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x0049bf8c
                    nm += 0x14;
                    k++;
                    tp += 0x6e;
                } while (k < RecordCount);
            }
            g_pTextO->WriteTextHD((char*)((int)(DescriptionText)), 0x23, // 0x0049bf8c
                RecordCount * 20 + 0x46, 0xa, g_FontArial16, 1);   // 0x0063d3b8
        } else {
            ((int)strcpy((char*)((int)buf), (const char*)((int)g_pStringTable->getString(STR_RACE, 0))));  // 0x007f9490; 0x005c63c0; 0x00550efe
            strcat((char*)(int)buf, (const char*)(int)g_pEverQuest->GetRaceDesc( // 0x005c63d0; 0x0052db3a
                (short)(RaceIndex + 1)));
            g_pTextO->WriteTextHD((char*)((int)buf), 0x23, 0x32, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x0049bf8c

            ((int)strcpy((char*)((int)buf), (const char*)((int)g_pStringTable->getString(STR_CLASS, 0))));  // 0x007f9490; 0x005c63c0; 0x00550efe
            strcat((char*)(int)buf, (const char*)(int)g_pEverQuest->GetClassDesc( // 0x005c63d0; 0x0052d5f1
                (short)(ClassIndex + 1)));
            g_pTextO->WriteTextHD((char*)((int)buf), 0x23, 0x64, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x0049bf8c

            if (IsEvilRace() && !IsClassNecromancerOrShadowKnight()) // 0x00440da3 ; 0x00440dc8
                ((int)strcpy((char*)((int)buf), (const char*)((int)g_pStringTable->getString(STR_DUE_TO_THE_RACE_OF_THIS, 0))));  // 0x007f9490; 0x005c63c0; 0x00550efe
            else if (!IsEvilRace() && IsClassNecromancerOrShadowKnight()) // 0x00440da3 ; 0x00440dc8
                ((int)strcpy((char*)((int)buf), (const char*)((int)g_pStringTable->getString(STR_DUE_TO_THE_CLASS_OF_THIS, 0))));  // 0x007f9490; 0x005c63c0; 0x00550efe
            else if (IsEvilRace() && IsClassNecromancerOrShadowKnight()) // 0x00440da3 ; 0x00440dc8
                ((int)strcpy((char*)((int)buf), (const char*)((int)g_pStringTable->getString(STR_DUE_TO_THE_RACE_AND_CLASS, 0))));  // 0x007f9490; 0x005c63c0; 0x00550efe
            else return;

            g_pTextO->WriteTextHD((char*)((int)buf), 0x23, 0xc8, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x0049bf8c
            ((int)strcpy((char*)((int)buf), (const char*)((int)g_pStringTable->getString(STR_IF_YOU_ARE_CERTAIN_YOU_WISH, 0))));  // 0x007f9490; 0x005c63c0; 0x00550efe
            g_pTextO->WriteTextHD((char*)((int)buf), 0x23, 0xdc, 0xa, g_FontArial16, 1); // 0x0063d3b8; 0x0049bf8c
        }
    }
}
