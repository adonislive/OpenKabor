
// 0x004d79ea IsValidSpellIndex
// Trying char result variable for XOR AL,AL
// It returns bool, as Zeal declares it (game_functions.cpp:2880, bool(__cdecl*)(int)); ours returned char.

extern "C" bool __cdecl IsValidSpellIndex(int spell)   // 0x004d79ea
{
    bool result = 1;
    if (spell < 1 || spell >= 0xFA0)
        result = 0;
    return result;
}
