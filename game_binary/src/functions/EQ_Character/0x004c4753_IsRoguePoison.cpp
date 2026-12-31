// 0x004c4753 IsRoguePoison
// Our code's name, a free function (?IsRoguePoison@@YAHF@Z); the file name and the label gave it a class it doesn't have
// (EQ_Character_IsRoguePoison).
// Key: __cdecl (RET not RET 4), switch statement generates binary search tree,
// range checks (0x728-0x75B, 0x2F8-0x300) AFTER switch as if/return

int __cdecl IsRoguePoison(short spellId) {   // 0x004c4753
    int id = (int)spellId;
    switch (id) {
    case 0x57: case 0x58:
    case 0x1dc:
    case 0x335: case 0x336: case 0x337:
    case 0x5b9: case 0x5ba: case 0x5bb:
    case 0x5bf:
    case 0x7ad: case 0x7ae:
    case 0xa96: case 0xa97:
    case 0xa9d: case 0xa9e:
    case 0xaa0: case 0xaa1: case 0xaa2: case 0xaa3: case 0xaa4: case 0xaa5: case 0xaa6:
    case 0xaa9:
    case 0xad6:
    case 0xae0:
    case 0xb12: case 0xb13:
    case 0xb3c:
    case 0xb49:
    case 0xb4b:
        return 1;
    }
    if (spellId >= 0x728 && spellId <= 0x75b) return 1;
    if (spellId >= 0x2f8 && spellId <= 0x300) return 1;
    return 0;
}
