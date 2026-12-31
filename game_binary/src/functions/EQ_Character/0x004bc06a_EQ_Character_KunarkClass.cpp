#include <string.h>  // strcpy (the real C runtime header)
extern char g_0x0063d728[]; // class-name buffer
// 0x004bc06a EQ_Character_KunarkClass


#include "StringTable.h"


#define CALL(id) (int)g_pStringTable->getString((id), 0) // 0x007f9490; 0x00550efe
#define STRCPY(d,s) strcpy((d),(s))  // 0x005c63c0

#include "EQ_Character.h"
// Left on purpose (measured): 1 hard-coded address below stays a number -- written by name, each changes this function's code (staged compile, relocations resolved).

int EQ_Character::KunarkClass(unsigned short classId, unsigned short level, unsigned char unused, char useBasicNames)
{
    int result;

    if ((short)classId == -1) {
        level   = Level;
        classId = Class;
    }

    if ((short)level >= 0x33 && !useBasicNames) {
        switch ((int)(short)classId) {
        case CLASS_WARRIOR:
            if ((short)level < 0x37) { result = CALL(0x5df); goto do_strcpy; }
            else if ((short)level < 0x3c) { result = CALL(0x5e0); goto do_strcpy; }
            else if ((short)level < 0x41) { result = CALL(0x5e1); goto do_strcpy; }
            else { result = CALL(0x167b); goto do_strcpy; }
        case CLASS_CLERIC:
            if ((short)level < 0x37) { result = CALL(0x5e3); goto do_strcpy; }
            else if ((short)level < 0x3c) { result = CALL(0x5e4); goto do_strcpy; }
            else if ((short)level < 0x41) { result = CALL(0x5e5); goto do_strcpy; }
            else { result = CALL(0x167c); goto do_strcpy; }
        case CLASS_PALADIN:
            if ((short)level < 0x37) { result = CALL(0x5e7); goto do_strcpy; }
            else if ((short)level < 0x3c) { result = CALL(0x5e8); goto do_strcpy; }
            else if ((short)level < 0x41) { result = CALL(0x5e9); goto do_strcpy; }
            else { result = CALL(0x167d); goto do_strcpy; }
        case CLASS_SHADOWKNIGHT:
            if ((short)level < 0x37) { result = CALL(0x5eb); goto do_strcpy; }
            else if ((short)level < 0x3c) { result = CALL(0x5ec); goto do_strcpy; }
            else if ((short)level < 0x41) { result = CALL(0x5ed); goto do_strcpy; }
            else { result = CALL(0x167e); goto do_strcpy; }
        case CLASS_RANGER:
            if ((short)level < 0x37) { result = CALL(0x5ef); goto do_strcpy; }
            else if ((short)level < 0x3c) { result = CALL(0x5f0); goto do_strcpy; }
            else if ((short)level < 0x41) { result = CALL(0x5f1); goto do_strcpy; }
            else { result = CALL(0x167f); goto do_strcpy; }
        case CLASS_DRUID:
            if ((short)level < 0x37) { result = CALL(0x5f3); goto do_strcpy; }
            else if ((short)level < 0x3c) { result = CALL(0x5f4); goto do_strcpy; }
            else if ((short)level < 0x41) { result = CALL(0x5f5); goto do_strcpy; }
            else { result = CALL(0x1680); goto do_strcpy; }
        case CLASS_MONK:
            if ((short)level < 0x37) { result = CALL(0x5f7); goto do_strcpy; }
            else if ((short)level < 0x3c) { result = CALL(0x5f8); goto do_strcpy; }
            else if ((short)level < 0x41) { result = CALL(0x5f9); goto do_strcpy; }
            else { result = CALL(0x1681); goto do_strcpy; }
        case CLASS_BARD:
            if ((short)level < 0x37) { result = CALL(0x5fb); goto do_strcpy; }
            else if ((short)level < 0x3c) { result = CALL(0x5fc); goto do_strcpy; }
            else if ((short)level < 0x41) { result = CALL(0x5fd); goto do_strcpy; }
            else { result = CALL(0x1682); goto do_strcpy; }
        case CLASS_ROGUE:
            if ((short)level < 0x37) { result = CALL(0x5ff); goto do_strcpy; }
            else if ((short)level < 0x3c) { result = CALL(0x600); goto do_strcpy; }
            else if ((short)level < 0x41) { result = CALL(0x601); goto do_strcpy; }
            else { result = CALL(0x1683); goto do_strcpy; }
        case CLASS_SHAMAN:
            if ((short)level < 0x37) { result = CALL(0x603); goto do_strcpy; }
            else if ((short)level < 0x3c) { result = CALL(0x604); goto do_strcpy; }
            else if ((short)level < 0x41) { result = CALL(0x605); goto do_strcpy; }
            else { result = CALL(0x1684); goto do_strcpy; }
        case CLASS_NECROMANCER:
            if ((short)level < 0x37) { result = CALL(0x607); goto do_strcpy; }
            else if ((short)level < 0x3c) { result = CALL(0x608); goto do_strcpy; }
            else if ((short)level < 0x41) { result = CALL(0x609); goto do_strcpy; }
            else { result = CALL(0x1685); goto do_strcpy; }
        case CLASS_WIZARD:
            if ((short)level < 0x37) { result = CALL(0x60b); goto do_strcpy; }
            else if ((short)level < 0x3c) { result = CALL(0x60c); goto do_strcpy; }
            else if ((short)level < 0x41) { result = CALL(0x60d); goto do_strcpy; }
            else { result = CALL(0x1686); goto do_strcpy; }
        case CLASS_MAGICIAN:
            if ((short)level < 0x37) { result = CALL(0x60f); goto do_strcpy; }
            else if ((short)level < 0x3c) { result = CALL(0x610); goto do_strcpy; }
            else if ((short)level < 0x41) { result = CALL(0x611); goto do_strcpy; }
            else { result = CALL(0x1687); goto do_strcpy; }
        case CLASS_ENCHANTER:
            if ((short)level < 0x37) { result = CALL(0x613); goto do_strcpy; }
            else if ((short)level < 0x3c) { result = CALL(0x614); goto do_strcpy; }
            else if ((short)level < 0x41) { result = CALL(0x615); goto do_strcpy; }
            else { result = CALL(0x1688); goto do_strcpy; }
        case CLASS_BEASTLORD:
            if ((short)level < 0x37) { result = CALL(0x617); goto do_strcpy; }
            else if ((short)level < 0x3c) { result = CALL(0x618); goto do_strcpy; }
            else if ((short)level < 0x41) { result = CALL(0x619); goto do_strcpy; }
            else { result = CALL(0x1689); goto do_strcpy; }
        default:
            result = CALL(0x5cc); goto do_strcpy;
        }
    }

    switch ((int)(short)classId) {
    case CLASS_WARRIOR: result = CALL(0x5de); goto do_strcpy;
    case CLASS_CLERIC: result = CALL(0x5e2); goto do_strcpy;
    case CLASS_PALADIN: result = CALL(0x5e6); goto do_strcpy;
    case CLASS_SHADOWKNIGHT: result = CALL(0x5ea); goto do_strcpy;
    case CLASS_RANGER: result = CALL(0x5ee); goto do_strcpy;
    case CLASS_DRUID: result = CALL(0x5f2); goto do_strcpy;
    case CLASS_MONK: result = CALL(0x5f6); goto do_strcpy;
    case CLASS_BARD: result = CALL(0x5fa); goto do_strcpy;
    case CLASS_ROGUE: result = CALL(0x5fe); goto do_strcpy;
    case CLASS_SHAMAN: result = CALL(0x602); goto do_strcpy;
    case CLASS_NECROMANCER: result = CALL(0x606); goto do_strcpy;
    case CLASS_WIZARD: result = CALL(0x60a); goto do_strcpy;
    case CLASS_MAGICIAN: result = CALL(0x60e); goto do_strcpy;
    case CLASS_ENCHANTER: result = CALL(0x612); goto do_strcpy;
    case CLASS_BEASTLORD: result = CALL(0x616);
    do_strcpy:
        STRCPY(g_0x0063d728, (const char*)result);
        return 0x0063d728;
    case CLASS_MERCHANT: return CALL(0x5cd);
    case CLASS_BANKER: return CALL(0x5ce);
    case CLASS_WARRIOR_GM: return CALL(0x5cf);
    case CLASS_CLERIC_GM: return CALL(0x5d0);
    case CLASS_PALADIN_GM: return CALL(0x5d1);
    case CLASS_SHADOWKNIGHT_GM: return CALL(0x5d2);
    case CLASS_RANGER_GM: return CALL(0x5d3);
    case CLASS_DRUID_GM: return CALL(0x5d4);
    case CLASS_MONK_GM: return CALL(0x5d5);
    case CLASS_BARD_GM: return CALL(0x5d6);
    case CLASS_ROGUE_GM: return CALL(0x5d7);
    case CLASS_SHAMAN_GM: return CALL(0x5d8);
    case CLASS_NECROMANCER_GM: return CALL(0x5d9);
    case CLASS_WIZARD_GM: return CALL(0x5da);
    case CLASS_MAGICIAN_GM: return CALL(0x5db);
    case CLASS_ENCHANTER_GM: return CALL(0x5dc);
    case CLASS_BEASTLORD_GM: return CALL(0x5dd);
    default: result = CALL(0x5cc); goto do_strcpy;
    }
}
