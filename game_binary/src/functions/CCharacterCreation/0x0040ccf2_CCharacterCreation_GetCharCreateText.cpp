#include <string.h>  // strcat, strcpy, strstr (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names
#include <stdio.h>  // sprintf (the real C runtime header)
// 0x0040ccf2 CCharacterCreation_GetCharCreateText
// __stdcall free function, RET 20 (5 stack args), returns outputBuffer (uint*)
// Giant race/class/deity/city -> StringTable text builder.



#include "StringTable.h"



#define GET(id) (g_pStringTable->getString((id), (bool*)(zero))) // 0x007f9490; 0x00550efe
#define CPY(id) strcpy(textBuffer, GET(id))  // 0x005c63c0
#define CAT(id) strcat(textBuffer, GET(id))  // 0x005c63d0

#include "CCharacterCreation.h"
int* CCharacterCreation::GetCharCreateText(char* outputBuffer, int raceIndex, int classIndex, int deityIndex, int cityIndex)   // 0x0040ccf2
{
    char textBuffer[4096];
    char* atSign;
    int classId;
    int zero = 0;

    *textBuffer = 0;
    raceIndex = raceIndex + 1;
    *outputBuffer = 0;

      switch (raceIndex) {
      case RACE_HUMAN:
        switch (classIndex) {
        case CLASS_WARRIOR - 1:
            switch (deityIndex) {
            case 1: CPY(0x7a3); CAT(0x7a4); goto caseD_c;
            case 4: CPY(0x7a7); CAT(0x7fe); goto caseD_c;
            }
            switch (cityIndex) {
            case 1: CPY(0x7a3); CAT(0x7a5); CAT(0x7a6); goto caseD_c;
            case 4: CPY(0x7a7); CAT(0x7a5); CAT(0x7a8); goto caseD_c;
            }
            goto caseD_c;
        case CLASS_CLERIC - 1:
            switch (deityIndex) {
            case 1: CPY(0x7a3); CAT(0x7ad); goto caseD_c;
            case 4: CPY(0x7a7); CAT(0x7ae); goto caseD_c;
            case 5: CPY(0x7a3); CAT(0x7ab); goto caseD_c;
            case 6: CPY(0x7a7); CAT(0x7aa); goto caseD_c;
            case 7: CPY(0x7a7); CAT(0x7a9); goto caseD_c;
            case 8: CPY(0x7a3); CAT(0x7ac); goto caseD_c;
            }
            goto caseD_c;
        case CLASS_PALADIN - 1:
            switch (deityIndex) {
            case 5: CPY(0x7a3); CAT(0x7b1); goto caseD_c;
            case 6: CPY(0x7a7); CAT(0x7b0); goto caseD_c;
            case 7: CPY(0x7a7); CAT(0x7af); goto caseD_c;
            case 8: CPY(0x7a3); CAT(0x7b2); goto caseD_c;
            }
            goto caseD_c;
        case CLASS_RANGER - 1:    CPY(0x7b3); CAT(0x7b4); goto caseD_c;
        case CLASS_SHADOWKNIGHT - 1:
            switch (cityIndex) {
            case 1: CPY(0x7a3); CAT(0x7b6); goto caseD_c;
            case 4: CPY(0x7a7); CAT(0x7b5); goto caseD_c;
            }
            goto caseD_c;
        case CLASS_DRUID - 1:
            switch (deityIndex) {
            case 5:   CPY(0x7b3); CAT(0x7b8); CAT(0x7b7); CAT(0x7ba); goto caseD_c;
            case 0xe: CPY(0x7b3); CAT(0x7b8); CAT(0x7b9); CAT(0x7ba); goto caseD_c;
            }
            goto caseD_c;
        case CLASS_MONK - 1:
            switch (cityIndex) {
            case 1: CPY(0x7a3); CAT(0x7bb); goto caseD_c;
            case 4: CPY(0x7a7); CAT(0x7bc); goto caseD_c;
            }
            goto caseD_c;
        case CLASS_BARD - 1:
            switch (cityIndex) {
            case 1: CPY(0x7a3); CAT(0x7be); CAT(0x7bd); goto caseD_c;
            case 4: CPY(0x7a7); CAT(0x7be); CAT(0x7bf); goto caseD_c;
            }
            goto caseD_c;
        case CLASS_ROGUE - 1:
            switch (cityIndex) {
            case 1:
                switch (deityIndex) {
                case 1: CPY(0x7a3); CAT(0x7c0); CAT(0x7c1); goto caseD_c;
                }
                CPY(0x7a3); CAT(0x7c0); CAT(0x7c2); goto caseD_c;
            case 4:
                if (deityIndex != 4) { CPY(0x7a7); CAT(0x7c3); CAT(0x7c5); goto caseD_c; }
                else                 { CPY(0x7a7); CAT(0x7c3); CAT(0x7c4); goto caseD_c; }
            }
            goto caseD_c;
        case CLASS_NECROMANCER - 1:
            switch (cityIndex) {
            case 1: CPY(0x7a3); CAT(0x836); CAT(0x7f1); CAT(0x838); goto caseD_c;
            case 4: CPY(0x7a7); CAT(0x839); CAT(0x838); goto caseD_c;
            }
            goto caseD_c;
        case CLASS_WIZARD - 1:
            switch (cityIndex) {
            case 1:
                switch (deityIndex) {
                case 1: CPY(0x7a3); CAT(0x83a); CAT(0x7f1); CAT(0x841); CAT(0x83d); goto caseD_c;
                }
                CPY(0x7a3); CAT(0x83e); CAT(0x841); CAT(0x83f); goto caseD_c;
            case 4:
                if (deityIndex != 4) { CPY(0x7a7); CAT(0x843); CAT(0x841); CAT(0x83f); goto caseD_c; }
                else                 { CPY(0x7a7); CAT(0x840); CAT(0x841); CAT(0x842); goto caseD_c; }
            }
            goto caseD_c;
        case CLASS_MAGICIAN - 1:
            switch (cityIndex) {
            case 1:
                switch (deityIndex) {
                case 1: CPY(0x7a3); CAT(0x844); CAT(0x7f1); CAT(0x846); CAT(0x83d); goto caseD_c;
                }
                CPY(0x7a3); CAT(0x847); CAT(0x846); CAT(0x83f); goto caseD_c;
            case 4:
                if (deityIndex != 4) { CPY(0x7a7); CAT(0x849); CAT(0x846); CAT(0x83f); goto caseD_c; }
                else                 { CPY(0x7a7); CAT(0x848); CAT(0x846); CAT(0x842); goto caseD_c; }
            }
            goto caseD_c;
        case CLASS_ENCHANTER - 1:
            switch (cityIndex) {
            case 1:
                switch (deityIndex) {
                case 1: CPY(0x7a3); CAT(0x84a); CAT(0x7f1); CAT(0x84b); CAT(0x83d); goto caseD_c;
                }
                CPY(0x7a3); CAT(0x84c); CAT(0x84b); CAT(0x84f); goto caseD_c;
            case 4:
                if (deityIndex != 4) { CPY(0x7a7); CAT(0x84e); CAT(0x84b); CAT(0x84f); goto caseD_c; }
                else                 { CPY(0x7a7); CAT(0x84d); CAT(0x84b); CAT(0x842); goto caseD_c; }
            }
            goto caseD_c;
        }
        goto caseD_c;
      case RACE_DARK_ELF:
        classId = classIndex + 1;
        switch (classId) {
        case CLASS_WARRIOR:    CPY(0x82e); CAT(0x82f); goto caseD_c;
        case CLASS_CLERIC:    CPY(0x82e); CAT(0x833); goto caseD_c;
        case CLASS_SHADOWKNIGHT:    CPY(0x82e); CAT(0x830); CAT(0x831); goto caseD_c;
        case CLASS_ROGUE:    CPY(0x82e); CAT(0x832); goto caseD_c;
        case CLASS_NECROMANCER:  CPY(0x82e); CAT(0x834); CAT(0x831); goto caseD_c;
        case CLASS_WIZARD: case CLASS_MAGICIAN: case CLASS_ENCHANTER: CPY(0x82e); CAT(0x835); goto caseD_c;
        }
        goto caseD_c;
      case RACE_DWARF:
        switch (classIndex + 1) {
        case CLASS_WARRIOR:    CPY(0x829); CAT(0x82d); goto caseD_c;
        case CLASS_CLERIC:    CPY(0x829); CAT(0x82a); goto caseD_c;
        case CLASS_PALADIN:    CPY(0x829); CAT(0x82b); goto caseD_c;
        case CLASS_ROGUE:    CPY(0x829); CAT(0x82c); goto caseD_c;
        }
        goto caseD_c;
      case RACE_ERUDITE:
        switch (classIndex + 1) {
        case CLASS_CLERIC:
            if (deityIndex != 3) {
                if (deityIndex != 9) { CPY(0x816); CAT(0x81c); CAT(0x819); goto caseD_c; }
                CPY(0x816); CAT(0x817); CAT(0x81e); CAT(0x81a); goto caseD_c;
            }
            CPY(0x81b); goto caseD_c;
        case CLASS_PALADIN:
            if (deityIndex != 9) { CPY(0x816); CAT(0x81f); CAT(0x967); goto caseD_c; }
            CPY(0x816); CAT(0x81d); CAT(0x81e); CAT(0x81a); goto caseD_c;
        case CLASS_SHADOWKNIGHT:    CPY(0x814); CAT(0x815); goto caseD_c;
        case CLASS_NECROMANCER:  CPY(0x821); CAT(0x815); goto caseD_c;
        case CLASS_WIZARD:  CPY(0x816); CAT(0x822); CAT(0x823); CAT(0x824); CAT(0x967); goto caseD_c;
        case CLASS_MAGICIAN:  CPY(0x816); CAT(0x825); CAT(0x823); CAT(0x826); CAT(0x967); goto caseD_c;
        case CLASS_ENCHANTER:  CPY(0x816); CAT(0x827); CAT(0x823); CAT(0x828); CAT(0x967); goto caseD_c;
        }
        goto caseD_c;
      case RACE_GNOME:
        switch (classIndex + 1) {
        case CLASS_WARRIOR:
            switch (deityIndex) {
            case 1: CPY(0x7ff); CAT(0x806); CAT(0x803); CAT(0x807); CAT(0x805); goto caseD_c;
            }
            CPY(0x7ff); CAT(0x808); CAT(0x801); goto caseD_c;
        case CLASS_CLERIC:
            switch (deityIndex) {
            case 1: CPY(0x7ff); CAT(0x806); CAT(0x803); CAT(0x809); CAT(0x805); goto caseD_c;
            }
            CPY(0x7ff); CAT(0x80a); CAT(0x801); goto caseD_c;
        case CLASS_PALADIN:
            CPY(0x7ff); CAT(0x800); CAT(0x801); goto caseD_c;
        case CLASS_SHADOWKNIGHT:
            CPY(0x7ff); CAT(0x802); CAT(0x803); CAT(0x804); CAT(0x805); goto caseD_c;
        case CLASS_ROGUE:
            switch (deityIndex) {
            case 1: CPY(0x7ff); CAT(0x806); CAT(0x803); CAT(0x80b); CAT(0x805); goto caseD_c;
            }
            CPY(0x7ff); CAT(0x80c); goto caseD_c;
        case CLASS_NECROMANCER:
            CPY(0x7ff); CAT(0x802); CAT(0x803); CAT(0x811); CAT(0x805); goto caseD_c;
        case CLASS_WIZARD:
            switch (deityIndex) {
            case 1: CPY(0x7ff); CAT(0x802); CAT(0x803); CAT(0x812); CAT(0x805); goto caseD_c;
            }
            CPY(0x7ff); CAT(0x80e); CAT(0x812); CAT(0x810); goto caseD_c;
        case CLASS_MAGICIAN:
            switch (deityIndex) {
            case 1: CPY(0x7ff); CAT(0x802); CAT(0x803); CAT(0x813); CAT(0x7f5); goto caseD_c;
            }
            CPY(0x7ff); CAT(0x80e); CAT(0x813); CAT(0x810); goto caseD_c;
        case CLASS_ENCHANTER:
            switch (deityIndex) {
            case 1: CPY(0x7ff); CAT(0x802); CAT(0x803); CAT(0x80f); CAT(0x805); goto caseD_c;
            }
            CPY(0x7ff); CAT(0x80e); CAT(0x80f); CAT(0x810); goto caseD_c;
        }
        goto caseD_c;
      case RACE_HALF_ELF:
        switch (classIndex + 1) {
        case CLASS_WARRIOR:
            switch (cityIndex) {
            case 1:
                if (deityIndex == 1) {
                    CPY(0x7a3); CAT(0x7a4);
                    goto r6_common7a7;
                }
                CPY(0x7a3); CAT(0x7a5); CAT(0x7a6);
            case 4:
                if (deityIndex == 4) { CPY(0x7a7); CAT(0x7fe); break; }
r6_common7a7:
                CPY(0x7a7); CAT(0x7a5);
                break;
            }
            CPY(0x7de); CAT(0x7dd);
            goto caseD_c;
        case CLASS_PALADIN:
            switch (deityIndex) {
            case 5:   CPY(0x7a3); CAT(0x7b1); goto caseD_c;
            case 6:   CPY(0x7a7); CAT(0x7b0); goto caseD_c;
            case 7:   CPY(0x7a7); CAT(0x7af); goto caseD_c;
            case 8:   CPY(0x7a3); CAT(0x7b2); goto caseD_c;
            case 0xe: CPY(0x7f3); CAT(0x7fc); CAT(0x7fd); goto caseD_c;
            }
            goto caseD_c;
        case CLASS_RANGER:
            if (cityIndex == 1) { CPY(0x7b3); CAT(0x7b4); goto caseD_c; }
            CPY(0x7de); CAT(0x7e0); goto caseD_c;
        case CLASS_DRUID:
            if (cityIndex == 1) {
                if (deityIndex != 0xe) { CPY(0x7b3); CAT(0x7b8); CAT(0x7b7); CAT(0x7ba); goto caseD_c; }
                CPY(0x7b3); CAT(0x7b8); CAT(0x7b9); CAT(0x7ba); goto caseD_c;
            }
            CPY(0x7de); CAT(0x7e1); goto caseD_c;
        case CLASS_BARD:
            switch (cityIndex) {
            case 1: CPY(0x7a3); CAT(0x7be); CAT(0x7bf); goto caseD_c;
            case 4: CPY(0x7a7); CAT(0x7be); CAT(0x7bf); goto caseD_c;
            }
            CPY(0x7de); CAT(0x7df); goto caseD_c;
        case CLASS_ROGUE:
            switch (cityIndex) {
            case 1:
                if (deityIndex == 1) { CPY(0x7a3); CAT(0x7c0); CAT(0x7c1); goto caseD_c; }
                CPY(0x7a3); CAT(0x7c0); CAT(0x7c2); goto caseD_c;
            case 4: CPY(0x7a7); CAT(0x7c3); CAT(0x7c5); goto caseD_c;
            }
            CPY(0x7de); CAT(0x7e2); goto caseD_c;
        }
        goto caseD_c;
      case RACE_HIGH_ELF:
        switch (classIndex + 1) {
        case CLASS_CLERIC:    CPY(0x7f3); CAT(0x7fa); CAT(0x7fd); goto caseD_c;
        case CLASS_PALADIN:    CPY(0x7f3); CAT(0x7fc); CAT(0x7fd); goto caseD_c;
        case CLASS_WIZARD:  CPY(0x7f3); CAT(0x7f7); CAT(0x7f8); CAT(0x7f9); goto caseD_c;
        case CLASS_MAGICIAN:  CPY(0x7f3); CAT(0x7f0); CAT(0x7f8); CAT(0x7f2); goto caseD_c;
        case CLASS_ENCHANTER:  CPY(0x7f3); CAT(0x7f4); CAT(0x7f8); CAT(0x7f6); goto caseD_c;
        }
        goto caseD_c;
      case RACE_BARBARIAN:
        switch (classIndex + 1) {
        case CLASS_WARRIOR:    CPY(0x7ec); CAT(0x7eb); goto caseD_c;
        case CLASS_ROGUE:    CPY(0x7ec); CAT(0x7ee); goto caseD_c;
        case CLASS_SHAMAN:  CPY(0x7ec); CAT(0x7ed); goto caseD_c;
        case CLASS_BEASTLORD:  CPY(0x7ef); goto caseD_c;
        }
        goto caseD_c;
      case RACE_HALFLING:
        switch (classIndex + 1) {
        case CLASS_WARRIOR:    CPY(0x7e4); CAT(0x7e3); goto caseD_c;
        case CLASS_CLERIC:    CPY(0x7e4); CAT(0x7e7); goto caseD_c;
        case CLASS_PALADIN:    CPY(0x7e4); CAT(0x7e9); CAT(0x7ea); goto caseD_c;
        case CLASS_RANGER:    CPY(0x7e4); CAT(0x7e9); CAT(0x7e8); goto caseD_c;
        case CLASS_DRUID:    CPY(0x7e4); CAT(0x7e6); goto caseD_c;
        case CLASS_ROGUE:    CPY(0x7e4); CAT(0x7e5); goto caseD_c;
        }
        goto caseD_c;
      case RACE_WOOD_ELF:
        switch (classIndex + 1) {
        case CLASS_WARRIOR:    CPY(0x7de); CAT(0x7dd); goto caseD_c;
        case CLASS_RANGER:    CPY(0x7de); CAT(0x7e0); goto caseD_c;
        case CLASS_DRUID:    CPY(0x7de); CAT(0x7e1); goto caseD_c;
        case CLASS_BARD:    CPY(0x7de); CAT(0x7df); goto caseD_c;
        case CLASS_ROGUE:    CPY(0x7de); CAT(0x7e2); goto caseD_c;
        }
        goto caseD_c;
      case RACE_OGRE:
        switch (classIndex + 1) {
        case CLASS_WARRIOR:    CPY(0x7d9); CAT(0x7d8); goto caseD_c;
        case CLASS_SHADOWKNIGHT:    CPY(0x7d9); CAT(0x7db); goto caseD_c;
        case CLASS_SHAMAN:    CPY(0x7d9); CAT(0x7da); goto caseD_c;
        case CLASS_BEASTLORD:  CPY(0x7d9); CAT(0x7dc); goto caseD_c;
        }
        goto caseD_c;
      case RACE_TROLL:
        switch (classIndex + 1) {
        case CLASS_WARRIOR:    CPY(0x7d4); CAT(0x7d3); goto caseD_c;
        case CLASS_SHADOWKNIGHT:    CPY(0x7d4); CAT(0x7d6); goto caseD_c;
        case CLASS_SHAMAN:    CPY(0x7d4); CAT(0x7d5); goto caseD_c;
        case CLASS_BEASTLORD:  CPY(0x7d4); CAT(0x7d7); goto caseD_c;
        }
        goto caseD_c;
      case RACE_IKSAR:
        switch (classIndex + 1) {
        case CLASS_WARRIOR:    CPY(0x7cc); CAT(0x7cb); goto caseD_c;
        case CLASS_SHADOWKNIGHT:    CPY(0x7cc); CAT(0x7cd); goto caseD_c;
        case CLASS_MONK:    CPY(0x7ce); CAT(0x7d1); goto caseD_c;
        case CLASS_SHAMAN:    CPY(0x7ce); CAT(0x7cf); goto caseD_c;
        case CLASS_NECROMANCER:   CPY(0x7ce); CAT(0x7d0); goto caseD_c;
        case CLASS_BEASTLORD:  CPY(0x7ce); CAT(0x7d2); goto caseD_c;
        }
        goto caseD_c;
      case 0x14a:
        switch (classIndex + 1) {
        case CLASS_WARRIOR:    CPY(0x7c6); goto caseD_c;
        case CLASS_ROGUE:    CPY(0x7c8); goto caseD_c;
        case CLASS_SHAMAN:   CPY(0x7c7); goto caseD_c;
        }
        goto caseD_c;
      case RACE_VAH_SHIR:
        switch (classIndex + 1) {
        case CLASS_WARRIOR:    CPY(0x7c6); goto caseD_c;
        case CLASS_BARD:    CPY(0x7c9); goto caseD_c;
        case CLASS_ROGUE:    CPY(0x7c8); goto caseD_c;
        case CLASS_SHAMAN:   CPY(0x7c7); goto caseD_c;
        case CLASS_BEASTLORD:  CPY(0x7ca); goto caseD_c;
        }
        goto caseD_c;
      }
      goto caseD_c;

caseD_c:
    strcpy(outputBuffer, textBuffer);  // 0x005c63c0
    atSign = strstr(outputBuffer, "@");  // 0x005c7100; 0x005fc4e8
    if (atSign != 0) {
        sprintf(atSign, "<BR><BR>%s",textBuffer + (atSign - outputBuffer) + 1);  // 0x005c5f6c; 0x005fc4dc
    }
    return (int*)outputBuffer;
}
