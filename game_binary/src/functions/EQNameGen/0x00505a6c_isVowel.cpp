
// 0x00505a6c isVowel
// No source names it; the old label and file name were NameFailsOnBasicChecks2.
extern "C" char __cdecl isVowel(char character)   // 0x00505a6c
{
    if (character == 'a' ||
        character == 'e' ||
        character == 'i' ||
        character == 'o' ||
        character == 'u' ||
        character == 'y' ||
        character == 'A' ||
        character == 'E' ||
        character == 'I' ||
        character == 'O' ||
        character == 'U' ||
        character == 'Y')
    {
        return 1;
    }
    return 0;
}
