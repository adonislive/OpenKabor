// 0x004c46d7 IsSpellCausingDeath
// Our code's name, a free function (?IsSpellCausingDeath@@YAHF@Z); the file name and the label gave it a class it doesn't
// have (EQ_Character_IsSpellCausingDeath).
int __cdecl IsSpellCausingDeath(short spellId)
{
    int id = (int)spellId;
    if (id == 0x158 || id == 0x163 || id == 0x1c4 || id == 0x1c5 ||
        id == 0xf2 || id == 0x200 || id == 0x27c || id == 0x653 ||
        id == 0xd48 || id == 0xced || id == 0x65f || id == 0x786 ||
        id == 0x792 || id == 0x6e7 || id == 0x2e2 || id == 0x6d7)
        return 1;
    return 0;
}
