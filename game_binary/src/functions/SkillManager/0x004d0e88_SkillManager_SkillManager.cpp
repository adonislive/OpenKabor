// 0x004d0e88 SkillManager::SkillManager

#include "SkillManager.h"
#include "StringTable.h"   // the constants this file now names
#include "EQ_Character.h"   // the constants this file now names

// 0x004d0e88
SkillManager::SkillManager(short skill)
{

  unsigned short cap;



  

  for (int i = 0; i < 0x20; i++) {   // defaults: no cap above 50, cap 0xFF below it
    SkillCapsPost50[i] = -1;
    SkillCapsPre50[i] = 0xff;
  }

  

  AltTimer = 0;

  Unknown09 = 0;

  Accuracy = 0.0f;

  ImageIndex = 0x74;

  ImageIndex2 = 0x75;

  Unknown0B = 1;

  cap = 200;

  switch((int)skill) {
  case SKILL_ALCHEMY:

    nName = STR_ALCHEMY;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 0x19;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 4;

    Unknown2C[2] = 4;

    Unknown2C[3] = 4;

    Unknown2C[5] = 4;

    Unknown2C[4] = 4;

    Unknown2C[6] = 4;

    Unknown2C[7] = 4;

    Unknown2C[8] = 4;

    Unknown2C[9] = 4;

    Unknown2C[10] = 4;

    Unknown2C[11] = 4;

    Unknown2C[12] = 4;

    Unknown2C[13] = 4;

    Unknown2C[14] = 4;

    Unknown2C[15] = 4;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 200;


    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;


    SkillCapsPre50[15] = 0;

    break;

  case SKILL_RESEARCH:

    nName = STR_RESEARCH;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 0x10;

    MinLevel[12] = 0x10;

    MinLevel[13] = 0x10;

    MinLevel[14] = 0x10;

    MinLevel[15] = 1;

    Unknown2C[1] = 1;

    Unknown2C[2] = 1;

    Unknown2C[3] = 1;

    Unknown2C[5] = 1;

    Unknown2C[4] = 1;

    Unknown2C[6] = 1;

    Unknown2C[7] = 1;

    Unknown2C[8] = 1;

    Unknown2C[9] = 1;

    Unknown2C[10] = 1;

    Unknown2C[11] = 1;

    Unknown2C[12] = 1;

    Unknown2C[13] = 1;

    Unknown2C[14] = 1;

    Unknown2C[15] = 1;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;


    SkillCapsPre50[11] = 200;

    SkillCapsPre50[12] = 200;

    SkillCapsPre50[13] = 200;

    SkillCapsPre50[14] = 200;


    SkillCapsPre50[15] = 0;

    break;

  case SKILL_TINKERING:

    nName = STR_TINKERING;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 0x10;

    MinLevel[2] = 0x10;

    MinLevel[3] = 0x10;

    MinLevel[5] = 0x10;

    MinLevel[4] = 0x10;

    MinLevel[6] = 0x10;

    MinLevel[7] = 0x10;

    MinLevel[8] = 0x10;

    MinLevel[9] = 0x10;

    MinLevel[10] = 0x10;

    MinLevel[11] = 0x10;

    MinLevel[12] = 0x10;

    MinLevel[13] = 0x10;

    MinLevel[14] = 0x10;

    MinLevel[15] = 0x10;

    Unknown0B = 0;

    Unknown2C[1] = 2;

    Unknown2C[2] = 2;

    Unknown2C[3] = 2;

    Unknown2C[5] = 2;

    Unknown2C[4] = 2;

    Unknown2C[6] = 2;

    Unknown2C[7] = 2;

    Unknown2C[8] = 2;

    Unknown2C[9] = 2;

    Unknown2C[10] = 2;

    Unknown2C[11] = 2;

    Unknown2C[12] = 2;


    Unknown2C[13] = 2;

    Unknown2C[14] = 2;

    Unknown2C[15] = 2;

    SkillCapsPre50[1] = 0xfa;

    SkillCapsPre50[2] = 0xfa;

    SkillCapsPre50[3] = 0xfa;

    SkillCapsPre50[5] = 0xfa;

    SkillCapsPre50[4] = 200;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 200;

    SkillCapsPre50[9] = 0xfa;

    SkillCapsPre50[10] = 200;

    SkillCapsPre50[11] = 0xfa;

    SkillCapsPre50[12] = 0xfa;

    SkillCapsPre50[13] = 0xfa;

    SkillCapsPre50[14] = 0xfa;


    SkillCapsPre50[15] = 200;

    break;

  case SKILL_MAKE_POISON:

    nName = STR_MAKE_POISON;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 0x14;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 2;

    Unknown2C[2] = 2;

    Unknown2C[3] = 2;

    Unknown2C[5] = 2;

    Unknown2C[4] = 2;

    Unknown2C[6] = 2;

    Unknown2C[7] = 2;

    Unknown2C[8] = 2;

    Unknown2C[9] = 2;

    Unknown2C[10] = 2;

    Unknown2C[11] = 2;

    Unknown2C[12] = 2;

    Unknown2C[13] = 2;

    Unknown2C[14] = 2;

    Unknown2C[15] = 2;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    SkillCapsPost50[9] = 0xfa;

    break;

  case SKILL_FISHING:

    nName = STR_FISHING;

    ReuseTimer = 12000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown0B = 1;

    Unknown2C[1] = 8;

    Unknown2C[2] = 8;

    Unknown2C[3] = 8;

    Unknown2C[5] = 8;

    Unknown2C[4] = 8;

    Unknown2C[6] = 8;

    Unknown2C[7] = 8;

    Unknown2C[8] = 8;

    Unknown2C[9] = 8;

    Unknown2C[10] = 8;

    Unknown2C[11] = 8;

    Unknown2C[12] = 8;

    Unknown2C[13] = 8;

    Unknown2C[14] = 8;

    Unknown2C[15] = 8;

    SkillCapsPre50[1] = 200;

    SkillCapsPre50[2] = 200;

    SkillCapsPre50[3] = 200;

    SkillCapsPre50[5] = 200;

    SkillCapsPre50[4] = 200;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 200;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 200;

    SkillCapsPre50[11] = 200;

    SkillCapsPre50[12] = 200;

    SkillCapsPre50[13] = 200;

    SkillCapsPre50[14] = 200;

    SkillCapsPre50[15] = 200;

    Unknown09 = 1;


    ImageIndex = 0x68;

    ImageIndex2 = 0x69;

    break;

  case SKILL_1H_BLUNT:

    nName = STR_1H_BLUNT;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;







    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    SkillCapsPre50[1] = cap;

    SkillCapsPre50[11] = 0x6e;
    SkillCapsPre50[12] = 0x6e;
    SkillCapsPre50[13] = 0x6e;
    SkillCapsPre50[14] = 0x6e;

    SkillCapsPre50[2] = 0xaf;

    SkillCapsPre50[3] = cap;

    SkillCapsPre50[5] = cap;

    SkillCapsPre50[4] = cap;

    SkillCapsPre50[6] = 0xaf;

    SkillCapsPre50[7] = 0xf0;

    SkillCapsPre50[8] = cap;

    SkillCapsPre50[9] = cap;

    SkillCapsPre50[10] = cap;

    SkillCapsPre50[15] = cap;


    SkillCapsPost50[1] = 0xfa;

    SkillCapsPost50[9] = 0xfa;

    SkillCapsPost50[7] = 0xfc;

    SkillCapsPost50[5] = 0xe1;

    SkillCapsPost50[3] = 0xe1;

    SkillCapsPost50[15] = 0xe1;


    SkillCapsPost50[4] = 0xfa;

    SkillCapsPost50[8] = 0xfa;


    Accuracy = 0.1f;

    break;

  case SKILL_1H_SLASHING:

    nName = STR_1H_SLASHING;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    SkillCapsPre50[1] = 200;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 200;

    SkillCapsPre50[5] = 200;

    SkillCapsPre50[4] = 200;

    SkillCapsPre50[6] = 0xaf;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 200;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    SkillCapsPost50[1] = 0xfa;

    SkillCapsPost50[9] = 0xfa;

    SkillCapsPost50[5] = 0xe1;

    SkillCapsPost50[3] = 0xe1;

LAB_004d13bd:

    SkillCapsPost50[4] = 0xfa;

    SkillCapsPost50[8] = 0xfa;


    Accuracy = 0.1f;

    break;

  case SKILL_2H_BLUNT:

    nName = STR_2H_BLUNT;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;






    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    SkillCapsPre50[1] = cap;

    SkillCapsPre50[11] = 0x6e;
    SkillCapsPre50[12] = 0x6e;
    SkillCapsPre50[13] = 0x6e;
    SkillCapsPre50[14] = 0x6e;

    SkillCapsPre50[2] = 0xaf;

    SkillCapsPre50[3] = cap;

    SkillCapsPre50[5] = cap;

    SkillCapsPre50[4] = cap;

    SkillCapsPre50[6] = 0xaf;

    SkillCapsPre50[7] = 0xf0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = cap;

    SkillCapsPre50[10] = cap;

    SkillCapsPre50[15] = cap;


    SkillCapsPost50[1] = 0xfa;

    SkillCapsPost50[9] = 0xfa;

    SkillCapsPost50[7] = 0xfc;

    SkillCapsPost50[5] = 0xe1;

    SkillCapsPost50[3] = 0xe1;

    SkillCapsPost50[15] = 0xe1;


    SkillCapsPost50[4] = 0xfa;

    Accuracy = 0.2f;

    break;

  case SKILL_2H_SLASHING:

    nName = STR_2H_SLASHING;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    SkillCapsPre50[1] = 200;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 200;

    SkillCapsPre50[5] = 200;

    SkillCapsPre50[4] = 200;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    SkillCapsPost50[1] = 0xfa;

    SkillCapsPost50[5] = 0xe1;

    SkillCapsPost50[3] = 0xe1;

LAB_004d160f:

    SkillCapsPost50[4] = 0xfa;

    Accuracy = 0.2f;

    break;

  case SKILL_ABJURATION:

    nName = STR_ABJURATION;


    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 9;

    MinLevel[5] = 9;

    MinLevel[4] = 9;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 9;

    Unknown2C[1] = 8;

    Unknown2C[2] = 6;

    Unknown2C[3] = 2;

    Unknown2C[5] = 2;

    Unknown2C[4] = 2;

    Unknown2C[6] = 6;

    Unknown2C[7] = 8;

    Unknown2C[8] = 8;

    Unknown2C[9] = 8;

    Unknown2C[10] = 6;

    Unknown2C[11] = 6;

    Unknown2C[12] = 6;


    Unknown2C[13] = 6;

    Unknown2C[14] = 6;

    Unknown2C[15] = 6;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0xeb;

    SkillCapsPre50[3] = 0xeb;

    SkillCapsPre50[5] = 0xeb;

    SkillCapsPre50[4] = 0xeb;

    SkillCapsPre50[6] = 0xeb;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;


    SkillCapsPre50[10] = 0xeb;

    SkillCapsPre50[11] = 0xeb;

    SkillCapsPre50[12] = 0xeb;

    SkillCapsPre50[13] = 0xeb;

    SkillCapsPre50[14] = 0xeb;


    SkillCapsPre50[15] = 0xeb;

    break;

  case SKILL_ALCOHOL_TOLERANCE:

    nName = STR_ALCOHOL_TOLERANCE;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 1;

    Unknown2C[2] = 1;

    Unknown2C[3] = 1;

    Unknown2C[5] = 1;

    Unknown2C[4] = 1;

    Unknown2C[6] = 1;

    Unknown2C[7] = 1;

    Unknown2C[8] = 1;

    Unknown2C[9] = 1;

    Unknown2C[10] = 1;

    Unknown2C[11] = 1;

    Unknown2C[12] = 1;

    Unknown2C[13] = 1;

    Unknown2C[14] = 1;

    Unknown2C[15] = 1;

    SkillCapsPre50[1] = 200;

    SkillCapsPre50[2] = 200;

    SkillCapsPre50[3] = 200;

    SkillCapsPre50[5] = 200;

    SkillCapsPre50[4] = 200;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 200;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 200;

    SkillCapsPre50[11] = 200;

    SkillCapsPre50[12] = 200;

    SkillCapsPre50[13] = 200;

    SkillCapsPre50[14] = 200;

    SkillCapsPre50[15] = 200;


    ImageIndex = 0x68;

    ImageIndex2 = 0x69;

    break;

  case SKILL_ALTERATION:

    nName = STR_ALTERATION;


    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 9;

    MinLevel[5] = 9;

    MinLevel[4] = 9;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 9;

    Unknown2C[1] = 8;

    Unknown2C[2] = 6;

    Unknown2C[3] = 2;

    Unknown2C[5] = 2;

    Unknown2C[4] = 2;

    Unknown2C[6] = 6;

    Unknown2C[7] = 8;

    Unknown2C[8] = 8;

    Unknown2C[9] = 8;

    Unknown2C[10] = 6;

    Unknown2C[11] = 6;

    Unknown2C[12] = 6;


    Unknown2C[13] = 6;

    Unknown2C[14] = 6;

    Unknown2C[15] = 6;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0xeb;

    SkillCapsPre50[3] = 0xeb;

    SkillCapsPre50[5] = 0xeb;

    SkillCapsPre50[4] = 0xeb;

    SkillCapsPre50[6] = 0xeb;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;


    SkillCapsPre50[10] = 0xeb;

    SkillCapsPre50[11] = 0xeb;

    SkillCapsPre50[12] = 0xeb;

    SkillCapsPre50[13] = 0xeb;

    SkillCapsPre50[14] = 0xeb;


    SkillCapsPre50[15] = 0xeb;

    break;

  case SKILL_APPLY_POISON:

    nName = STR_APPLY_POISON;

    ReuseTimer = 60000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 0x12;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 0x14;

    Unknown2C[2] = 0x14;

    Unknown2C[3] = 0x14;

    Unknown2C[5] = 0x14;

    Unknown2C[4] = 0x14;

    Unknown2C[6] = 0x14;

    Unknown2C[7] = 2;

    Unknown2C[8] = 0x14;

    Unknown2C[9] = 2;

    Unknown2C[10] = 0x14;

    Unknown2C[11] = 0x14;

    Unknown2C[12] = 0x14;

    Unknown2C[13] = 0x14;

    Unknown2C[14] = 0x14;

    ImageIndex = 0x96;

    Unknown2C[15] = 0x14;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    ImageIndex2 = 0x97;

    break;

  case SKILL_ARCHERY:

    nName = STR_ARCHERY;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 4;

    Unknown2C[2] = 4;

    Unknown2C[3] = 4;

    Unknown2C[5] = 4;

    Unknown2C[4] = 4;

    Unknown2C[6] = 4;

    Unknown2C[7] = 4;

    Unknown2C[8] = 4;

    Unknown2C[9] = 4;

    Unknown2C[10] = 4;

    Unknown2C[11] = 4;

    Unknown2C[12] = 4;

    Unknown2C[13] = 4;

    Unknown2C[14] = 4;

    Unknown2C[15] = 4;

    SkillCapsPre50[1] = 200;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0x4b;

    SkillCapsPre50[5] = 0x4b;

    SkillCapsPre50[4] = 200;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    SkillCapsPost50[4] = 0xf0;

    SkillCapsPost50[9] = 0xf0;

    SkillCapsPost50[1] = 0xf0;

    Accuracy = 0.15f;

    break;

  case SKILL_BACKSTAB:

    nName = STR_BACKSTAB;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 1;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 10;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 0x12;

    Unknown2C[2] = 0x14;

    Unknown2C[3] = 0x12;

    Unknown2C[5] = 0x12;

    Unknown2C[4] = 0x12;

    Unknown2C[6] = 0x14;

    Unknown2C[7] = 0x12;

    Unknown2C[8] = 8;

    Unknown2C[9] = 7;

    Unknown2C[10] = 0x14;

    Unknown2C[11] = 0x18;

    Unknown2C[12] = 0x18;

    Unknown2C[13] = 0x18;

    Unknown2C[14] = 0x18;

    ImageIndex = 0x6e;

    ImageIndex2 = 0x6f;

    Accuracy = 0.3f;

    Unknown2C[15] = 0x18;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    Unknown09 = 1;

    SkillCapsPost50[9] = 0xe1;


    AltTimer = 2;

    break;

  case SKILL_BAKING:

    nName = STR_BAKING;


    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown0B = 0;

    Unknown2C[1] = 3;

    Unknown2C[2] = 3;

    Unknown2C[3] = 3;

    Unknown2C[5] = 3;

    Unknown2C[4] = 3;

    Unknown2C[6] = 3;

    Unknown2C[7] = 3;

    Unknown2C[8] = 3;

    Unknown2C[9] = 3;

    Unknown2C[10] = 3;

    Unknown2C[11] = 3;

    Unknown2C[12] = 3;

    Unknown2C[13] = 3;

    Unknown2C[14] = 3;

    Unknown2C[15] = 3;


    SkillCapsPre50[1] = 0xfa;

    SkillCapsPre50[2] = 0xfa;

    SkillCapsPre50[3] = 0xfa;

    SkillCapsPre50[5] = 0xfa;

    SkillCapsPre50[4] = 0xfa;

    SkillCapsPre50[6] = 0xfa;

    SkillCapsPre50[7] = 0xfa;

    SkillCapsPre50[8] = 0xfa;

    SkillCapsPre50[9] = 0xfa;

    SkillCapsPre50[10] = 0xfa;

    SkillCapsPre50[11] = 0xfa;

    SkillCapsPre50[12] = 0xfa;

    SkillCapsPre50[13] = 0xfa;

    SkillCapsPre50[14] = 0xfa;

    SkillCapsPre50[15] = 0xfa;


    ImageIndex = 0x68;

    ImageIndex2 = 0x69;

    break;

  case SKILL_BIND_WOUND:

    nName = STR_BIND_WOUND;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 2;

    Unknown2C[2] = 2;

    Unknown2C[3] = 2;

    Unknown2C[5] = 2;

    Unknown2C[4] = 2;

    Unknown2C[6] = 2;

    Unknown2C[7] = 2;

    Unknown2C[8] = 2;

    Unknown2C[9] = 2;

    Unknown2C[10] = 2;

    Unknown2C[11] = 2;

    Unknown2C[12] = 2;

    Unknown2C[13] = 2;

    Unknown2C[14] = 2;

    ImageIndex = 0x7e;

    Unknown2C[15] = 2;

    SkillCapsPre50[1] = 0xaf;

    SkillCapsPre50[2] = 200;

    SkillCapsPre50[3] = 200;

    SkillCapsPre50[5] = 0x96;

    SkillCapsPre50[4] = 0x96;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 0x96;

    SkillCapsPre50[9] = 0xaf;

    SkillCapsPre50[10] = 200;

    SkillCapsPre50[11] = 100;

    SkillCapsPre50[12] = 100;

    SkillCapsPre50[13] = 100;

    SkillCapsPre50[14] = 100;

    SkillCapsPre50[15] = 200;

    SkillCapsPost50[9] = 0xd2;

    SkillCapsPost50[7] = 0xd2;

    SkillCapsPost50[1] = 0xd2;

    SkillCapsPost50[3] = 0xd2;

    SkillCapsPost50[2] = 0xd2;

    SkillCapsPost50[6] = 0xd2;

    SkillCapsPost50[10] = 0xd2;

    SkillCapsPost50[4] = 200;

    SkillCapsPost50[5] = 200;

    SkillCapsPost50[8] = 200;

    SkillCapsPost50[15] = 0xd2;

    ImageIndex2 = 0x7f;


    Unknown09 = 1;

    AltTimer = 1;

    break;

  case SKILL_BASH:

    nName = STR_BASH;

    ReuseTimer = 8000;

    Unknown08 = 0;

    BaseDamage = 2;

    MinLevel[1] = 6;

    MinLevel[2] = 0x19;

    MinLevel[3] = 6;

    MinLevel[5] = 6;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 8;

    Unknown2C[2] = 8;

    Unknown2C[3] = 8;

    Unknown2C[5] = 8;

    Unknown2C[4] = 8;

    Unknown2C[6] = 8;

    Unknown2C[7] = 8;

    Unknown2C[8] = 8;

    Unknown2C[9] = 8;

    Unknown2C[10] = 8;

    Unknown2C[11] = 8;

    Unknown2C[12] = 8;

    Unknown2C[13] = 8;

    Unknown2C[14] = 8;



    Unknown2C[15] = 8;

    SkillCapsPre50[1] = 200;

    ImageIndex = 0x66;
    ImageIndex2 = 0x67;

    SkillCapsPre50[2] = 0x7d;

    SkillCapsPre50[3] = 0xaf;

    SkillCapsPre50[5] = 0xaf;

    SkillCapsPost50[1] = 0xf0;

    SkillCapsPost50[5] = 200;

    SkillCapsPost50[3] = 200;

    SkillCapsPost50[2] = 0xa5;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    Accuracy = 0.3f;


    Unknown09 = 1;


    AltTimer = 2;

    break;

  case SKILL_BEGGING:

    nName = STR_BEGGING;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 0x1c;

    Unknown2C[2] = 0x1c;

    Unknown2C[3] = 0x1c;

    Unknown2C[5] = 0x1c;

    Unknown2C[4] = 0x1c;

    Unknown2C[6] = 0x1c;

    Unknown2C[7] = 0x1c;

    Unknown2C[8] = 0x1c;

    Unknown2C[9] = 0x1c;

    Unknown2C[10] = 0x1c;

    Unknown2C[11] = 0x1c;

    Unknown2C[12] = 0x1c;

    Unknown2C[13] = 0x1c;

    Unknown2C[14] = 0x1c;



    Unknown2C[15] = 0x1c;

    SkillCapsPre50[1] = 200;

    Unknown09 = 1;
    ImageIndex = 0x7a;

    SkillCapsPre50[2] = 200;

    SkillCapsPre50[3] = 200;

    SkillCapsPre50[5] = 200;

    SkillCapsPre50[4] = 200;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 200;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 200;

    SkillCapsPre50[11] = 200;

    SkillCapsPre50[12] = 200;

    SkillCapsPre50[13] = 200;

    SkillCapsPre50[14] = 200;

    SkillCapsPre50[15] = 200;

    ImageIndex2 = 0x7b;

    break;

  case SKILL_BERSERKING:

    nName = STR_BERSERKING;

    ReuseTimer = 0x1d4c;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 0;

    MinLevel[2] = 0;

    MinLevel[3] = 0;

    MinLevel[5] = 0;

    MinLevel[4] = 0;

    MinLevel[6] = 0;

    MinLevel[7] = 0;

    MinLevel[8] = 0;

    MinLevel[9] = 0;

    MinLevel[10] = 0;

    MinLevel[11] = 0;

    MinLevel[12] = 0;

    MinLevel[13] = 0;

    MinLevel[14] = 0;

    MinLevel[15] = 0;

    Unknown2C[1] = 0xc;

    Unknown2C[2] = 0xc;

    Unknown2C[3] = 0xc;

    Unknown2C[5] = 0xc;

    Unknown2C[4] = 0xc;

    Unknown2C[6] = 0xc;

    Unknown2C[7] = 0xc;

    Unknown2C[8] = 0xc;

    Unknown2C[9] = 0xc;

    Unknown2C[10] = 0xc;

    Unknown2C[11] = 0xc;

    Unknown2C[12] = 0xc;

    Unknown2C[13] = 0xc;

    Unknown2C[14] = 0xc;

    ImageIndex = 0x9e;

    ImageIndex2 = 0x9f;

    Unknown2C[15] = 0xc;

    Accuracy = 0.0f;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

LAB_004d44de:

    Unknown09 = 1;

    AltTimer = 1;

    break;

  case SKILL_BLACKSMITHING:

    nName = STR_BLACKSMITHING;

LAB_004d4031:

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown0B = 0;

    Unknown2C[1] = 2;

    Unknown2C[2] = 2;

    Unknown2C[3] = 2;

    Unknown2C[5] = 2;

    Unknown2C[4] = 2;

    Unknown2C[6] = 2;

    Unknown2C[7] = 2;

    Unknown2C[8] = 2;

    Unknown2C[9] = 2;

    Unknown2C[10] = 2;

    Unknown2C[11] = 2;

    Unknown2C[12] = 2;

    Unknown2C[13] = 2;

    Unknown2C[14] = 2;

    Unknown2C[15] = 2;


    SkillCapsPre50[1] = 0xfa;

    SkillCapsPre50[2] = 0xfa;

    SkillCapsPre50[3] = 0xfa;

    SkillCapsPre50[5] = 0xfa;

    SkillCapsPre50[4] = 0xfa;

    SkillCapsPre50[6] = 0xfa;

    SkillCapsPre50[7] = 0xfa;

    SkillCapsPre50[8] = 0xfa;

    SkillCapsPre50[9] = 0xfa;

    SkillCapsPre50[10] = 0xfa;

    SkillCapsPre50[11] = 0xfa;

    SkillCapsPre50[12] = 0xfa;

    SkillCapsPre50[13] = 0xfa;

    SkillCapsPre50[14] = 0xfa;

    SkillCapsPre50[15] = 0xfa;


    ImageIndex = 0x68;

    ImageIndex2 = 0x69;

    break;

  case SKILL_BLOCK:

    nName = STR_BLOCK_SKILL;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 0xc;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 0x19;

    Unknown2C[1] = 0xc;

    Unknown2C[2] = 0xc;

    Unknown2C[3] = 0xc;

    Unknown2C[5] = 0xc;

    Unknown2C[4] = 0xc;

    Unknown2C[6] = 0xc;

    Unknown2C[7] = 0xc;

    Unknown2C[8] = 0xc;

    Unknown2C[9] = 0xc;

    Unknown2C[10] = 0xc;

    Unknown2C[11] = 0xc;

    Unknown2C[12] = 0xc;

    cap = 200;

    Unknown2C[13] = 0xc;

    Unknown2C[14] = 0xc;

    Unknown2C[15] = 0xc;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0x96;

    SkillCapsPost50[7] = 0xe1;

    goto LAB_004d335b;

  case SKILL_BRASS_INSTRUMENTS:

    nName = STR_BRASS_INSTRUMENTS;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 0xb;

    goto LAB_004d451e;

  case SKILL_BREWING:

    nName = STR_BREWING;

LAB_004d1a9e:

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown0B = 0;

    Unknown2C[1] = 3;

    Unknown2C[2] = 3;

    Unknown2C[3] = 3;

    Unknown2C[5] = 3;

    Unknown2C[4] = 3;

    Unknown2C[6] = 3;

    Unknown2C[7] = 3;

    Unknown2C[8] = 3;

    Unknown2C[9] = 3;

    Unknown2C[10] = 3;

    Unknown2C[11] = 3;

    Unknown2C[12] = 3;

    Unknown2C[13] = 3;

    Unknown2C[14] = 3;

    Unknown2C[15] = 3;


    SkillCapsPre50[1] = 0xfa;

    SkillCapsPre50[2] = 0xfa;

    SkillCapsPre50[3] = 0xfa;

    SkillCapsPre50[5] = 0xfa;

    SkillCapsPre50[4] = 0xfa;

    SkillCapsPre50[6] = 0xfa;

    SkillCapsPre50[7] = 0xfa;

    SkillCapsPre50[8] = 0xfa;

    SkillCapsPre50[9] = 0xfa;

    SkillCapsPre50[10] = 0xfa;

    SkillCapsPre50[11] = 0xfa;

    SkillCapsPre50[12] = 0xfa;

    SkillCapsPre50[13] = 0xfa;

    SkillCapsPre50[14] = 0xfa;

    SkillCapsPre50[15] = 0xfa;


    ImageIndex = 0x68;

    ImageIndex2 = 0x69;

    break;

  case SKILL_CHANNELING:

    nName = STR_CHANNELING;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 4;

    MinLevel[3] = 9;

    MinLevel[5] = 9;

    MinLevel[4] = 9;

    MinLevel[6] = 4;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 4;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 9;

    Unknown2C[1] = 7;

    Unknown2C[2] = 7;

    Unknown2C[3] = 7;

    Unknown2C[5] = 7;

    Unknown2C[4] = 7;

    Unknown2C[6] = 7;

    Unknown2C[7] = 7;

    Unknown2C[8] = 7;

    Unknown2C[9] = 7;

    Unknown2C[10] = 7;

    Unknown2C[11] = 7;

    Unknown2C[12] = 7;

    Unknown2C[13] = 7;

    Unknown2C[14] = 7;

    Unknown2C[15] = 7;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 200;

    SkillCapsPre50[3] = 200;

    SkillCapsPre50[5] = 200;

    SkillCapsPre50[4] = 200;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 200;

    SkillCapsPre50[11] = 200;

    SkillCapsPre50[12] = 200;

    SkillCapsPre50[13] = 200;

    SkillCapsPre50[14] = 200;

    SkillCapsPre50[15] = 200;

    SkillCapsPost50[5] = 0xd7;

    SkillCapsPost50[3] = 0xd7;

    SkillCapsPost50[4] = 0xd7;

    SkillCapsPost50[15] = 0xd7;

    SkillCapsPost50[2] = 0xdc;

    SkillCapsPost50[10] = 0xdc;

    SkillCapsPost50[6] = 0xdc;

    SkillCapsPost50[11] = 0xdc;

    SkillCapsPost50[13] = 0xdc;

    SkillCapsPost50[14] = 0xdc;

    SkillCapsPost50[12] = 0xdc;

    break;

  case SKILL_CONJURATION:

    nName = STR_CONJURATION;


    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 9;

    MinLevel[5] = 9;

    MinLevel[4] = 9;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 9;

    Unknown2C[1] = 8;

    Unknown2C[2] = 6;

    Unknown2C[3] = 2;

    Unknown2C[5] = 2;

    Unknown2C[4] = 2;

    Unknown2C[6] = 6;

    Unknown2C[7] = 8;

    Unknown2C[8] = 8;

    Unknown2C[9] = 8;

    Unknown2C[10] = 6;

    Unknown2C[11] = 6;

    Unknown2C[12] = 6;


    Unknown2C[13] = 6;

    Unknown2C[14] = 6;

    Unknown2C[15] = 6;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0xeb;

    SkillCapsPre50[3] = 0xeb;

    SkillCapsPre50[5] = 0xeb;

    SkillCapsPre50[4] = 0xeb;

    SkillCapsPre50[6] = 0xeb;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;


    SkillCapsPre50[10] = 0xeb;

    SkillCapsPre50[11] = 0xeb;

    SkillCapsPre50[12] = 0xeb;

    SkillCapsPre50[13] = 0xeb;

    SkillCapsPre50[14] = 0xeb;


    SkillCapsPre50[15] = 0xeb;

    break;

  case SKILL_DEFENSE:

    nName = STR_DEFENSE;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 0xf;

    Unknown2C[2] = 0x11;

    Unknown2C[3] = 0x11;

    Unknown2C[5] = 0x11;

    Unknown2C[4] = 0x11;

    Unknown2C[6] = 0x11;

    Unknown2C[7] = 0xf;

    Unknown2C[8] = 0x11;

    Unknown2C[9] = 0xf;

    Unknown2C[10] = 0x11;

    Unknown2C[11] = 0x11;

    SkillCapsPre50[2] = 200;

    SkillCapsPre50[4] = 200;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 200;

    Unknown2C[12] = 0x11;

    Unknown2C[13] = 0x11;

    Unknown2C[14] = 0x11;

    Unknown2C[15] = 0x11;

    SkillCapsPre50[1] = 0xd2;

    SkillCapsPre50[3] = 0xd2;

    SkillCapsPre50[5] = 0xd2;

    SkillCapsPre50[7] = 0xe6;

    SkillCapsPre50[8] = 0xd2;

    SkillCapsPre50[11] = 0x91;

    SkillCapsPre50[12] = 0x91;

    SkillCapsPre50[13] = 0x91;

    SkillCapsPre50[14] = 0x91;

    SkillCapsPre50[15] = 0xd2;

    SkillCapsPost50[9] = 0xfc;

    SkillCapsPost50[7] = 0xfc;

    SkillCapsPost50[1] = 0xfc;

    SkillCapsPost50[5] = 0xfc;

    SkillCapsPost50[3] = 0xfc;

    SkillCapsPost50[8] = 0xfc;

    SkillCapsPost50[15] = 0xf0;

    SkillCapsPost50[4] = 0xf0;

    break;

  case SKILL_DISARM:

    nName = STR_DISARM;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 0x23;

    MinLevel[2] = 1;

    MinLevel[3] = 0x28;

    MinLevel[5] = 0x28;

    MinLevel[4] = 0x23;

    MinLevel[6] = 1;

    MinLevel[7] = 0x1b;

    MinLevel[8] = 1;

    MinLevel[9] = 0x1b;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 2;

    Unknown2C[2] = 2;

    Unknown2C[3] = 2;

    Unknown2C[5] = 2;

    Unknown2C[4] = 2;

    Unknown2C[6] = 2;

    Unknown2C[7] = 2;

    Unknown2C[8] = 2;

    Unknown2C[9] = 2;

    Unknown2C[10] = 2;

    Unknown2C[11] = 2;

    Unknown2C[12] = 2;

    Unknown2C[13] = 2;

    Unknown2C[14] = 2;

    ImageIndex = 100;

    Unknown2C[15] = 2;

    SkillCapsPre50[1] = 200;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0x46;

    SkillCapsPre50[5] = 0x46;

    SkillCapsPre50[4] = 0x37;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    ImageIndex2 = 0x65;


    Unknown09 = 1;

    AltTimer = 1;

    break;

  case SKILL_DISARM_TRAPS:

    nName = STR_DISARM_TRAPS;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 0x1e;

    MinLevel[9] = 0x15;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 0x14;

    Unknown2C[2] = 0x14;

    Unknown2C[3] = 0x14;

    Unknown2C[5] = 0x14;

    Unknown2C[4] = 0x14;

    Unknown2C[6] = 0x14;

    Unknown2C[7] = 0x14;

    Unknown2C[8] = 0x14;

    Unknown2C[9] = 0x14;

    Unknown2C[10] = 0x14;

    Unknown2C[11] = 0x14;

    Unknown2C[12] = 0x14;

    Unknown2C[13] = 0x14;

    Unknown2C[14] = 0x14;

    Unknown09 = 1;

    ImageIndex = 0x74;

    Unknown2C[15] = 0x14;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 100;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    ImageIndex2 = 0x75;

    break;

  case SKILL_DIVINATION:

    nName = STR_DIVINATION;


    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 9;

    MinLevel[5] = 9;

    MinLevel[4] = 9;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 9;

    Unknown2C[1] = 8;

    Unknown2C[2] = 6;

    Unknown2C[3] = 2;

    Unknown2C[5] = 2;

    Unknown2C[4] = 2;

    Unknown2C[6] = 6;

    Unknown2C[7] = 8;

    Unknown2C[8] = 8;

    Unknown2C[9] = 8;

    Unknown2C[10] = 6;

    Unknown2C[11] = 6;

    Unknown2C[12] = 6;


    Unknown2C[13] = 6;

    Unknown2C[14] = 6;

    Unknown2C[15] = 6;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0xeb;

    SkillCapsPre50[3] = 0xeb;

    SkillCapsPre50[5] = 0xeb;

    SkillCapsPre50[4] = 0xeb;

    SkillCapsPre50[6] = 0xeb;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;


    SkillCapsPre50[10] = 0xeb;

    SkillCapsPre50[11] = 0xeb;

    SkillCapsPre50[12] = 0xeb;

    SkillCapsPre50[13] = 0xeb;

    SkillCapsPre50[14] = 0xeb;


    SkillCapsPre50[15] = 0xeb;

    break;

  case SKILL_DODGE:

    nName = STR_DODGE_SKILL;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 6;

    MinLevel[2] = 0xf;

    MinLevel[3] = 10;

    MinLevel[5] = 10;

    MinLevel[4] = 8;

    MinLevel[6] = 0xf;

    MinLevel[7] = 1;

    MinLevel[8] = 10;

    MinLevel[9] = 4;

    MinLevel[10] = 0xf;

    MinLevel[11] = 0x16;

    MinLevel[12] = 0x16;

    MinLevel[13] = 0x16;

    MinLevel[14] = 0x16;

    MinLevel[15] = 10;

    Unknown2C[1] = 0xc;

    Unknown2C[2] = 0xc;

    Unknown2C[3] = 0xc;

    Unknown2C[5] = 0xc;

    Unknown2C[4] = 0xc;

    Unknown2C[6] = 0xc;

    Unknown2C[7] = 0xc;

    Unknown2C[8] = 0xc;

    Unknown2C[9] = 0xc;

    Unknown2C[10] = 0xc;

    Unknown2C[11] = 0xc;

    Unknown2C[12] = 0xc;

    Unknown2C[13] = 0xc;

    Unknown2C[14] = 0xc;

    Unknown2C[15] = 0xc;

    SkillCapsPre50[1] = 0x8c;

    SkillCapsPre50[2] = 0x4b;

    SkillCapsPre50[3] = 0x7d;

    SkillCapsPre50[5] = 0x7d;

    SkillCapsPre50[4] = 0x89;

    SkillCapsPre50[6] = 0x4b;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 0x7d;

    SkillCapsPre50[9] = 0x96;

    SkillCapsPre50[10] = 0x4b;

    SkillCapsPre50[11] = 0x4b;

    SkillCapsPre50[12] = 0x4b;

    SkillCapsPre50[13] = 0x4b;

    SkillCapsPre50[14] = 0x4b;

    SkillCapsPre50[15] = 0x7d;

    SkillCapsPost50[7] = 0xe6;

    SkillCapsPost50[1] = 0xbe;

    SkillCapsPost50[3] = 0xaa;

    SkillCapsPost50[5] = 0xaa;

    SkillCapsPost50[8] = 0xaa;

    SkillCapsPost50[15] = 0xaa;

    SkillCapsPost50[4] = 0xaa;


    SkillCapsPost50[9] = 0xd2;

    break;

  case SKILL_DOUBLE_ATTACK:

    nName = STR_DOUBLE_ATTACK;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 0xf;

    MinLevel[2] = 1;

    MinLevel[3] = 0x14;

    MinLevel[5] = 0x14;

    MinLevel[4] = 0x14;

    MinLevel[6] = 1;

    MinLevel[7] = 0xf;

    MinLevel[8] = 1;

    MinLevel[9] = 0x10;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 0xe;

    Unknown2C[2] = 0x14;

    Unknown2C[3] = 0xe;

    Unknown2C[5] = 0xe;

    Unknown2C[4] = 0xe;

    Unknown2C[6] = 0x14;

    Unknown2C[7] = 0xe;

    Unknown2C[8] = 0xe;

    Unknown2C[9] = 0xe;

    Unknown2C[10] = 0x14;

    Unknown2C[11] = 0x18;

    SkillCapsPre50[3] = 200;

    SkillCapsPre50[5] = 200;

    SkillCapsPre50[4] = 200;

    SkillCapsPre50[9] = 200;

    Unknown2C[12] = 0x18;

    Unknown2C[13] = 0x18;

    Unknown2C[14] = 0x18;

    Unknown2C[15] = 0x18;

    SkillCapsPre50[1] = 0xcd;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0xd2;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    SkillCapsPost50[9] = 0xf5;

    SkillCapsPost50[1] = 0xf5;

    SkillCapsPost50[4] = 0xf5;

    SkillCapsPost50[7] = 0xfa;

    SkillCapsPost50[3] = 0xeb;

    SkillCapsPost50[5] = 0xeb;

    break;

  case SKILL_DRAGON_PUNCH:

    nName = STR_DRAGON_PUNCH;

    ReuseTimer = 0x1838;

    Unknown08 = 0;

    BaseDamage = 0xc;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 0x19;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 9;

    Unknown2C[2] = 9;

    Unknown2C[3] = 9;

    Unknown2C[5] = 9;

    Unknown2C[4] = 9;

    Unknown2C[6] = 9;

    Unknown2C[7] = 9;

    Unknown2C[8] = 9;

    Unknown2C[9] = 9;

    Unknown2C[10] = 9;

    Unknown2C[11] = 9;

    Unknown2C[12] = 9;

    Unknown2C[13] = 9;

    Unknown2C[14] = 9;

    ImageIndex = 0x8a;

    Unknown2C[15] = 9;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    SkillCapsPost50[7] = 0xe1;

    ImageIndex2 = 0x8b;


    Accuracy = 0.25f;


    Unknown09 = 1;


    AltTimer = 2;

    break;

  case SKILL_DUAL_WIELD:

    nName = STR_DUAL_WIELD;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 0xd;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 0x11;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 0x11;

    MinLevel[9] = 0xd;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 0x11;

    Unknown2C[1] = 0x12;

    Unknown2C[2] = 0x14;

    Unknown2C[3] = 0x12;

    Unknown2C[5] = 0x12;

    Unknown2C[4] = 0x12;

    Unknown2C[6] = 0x14;

    Unknown2C[7] = 0x10;

    Unknown2C[8] = 0x12;

    Unknown2C[9] = 0x12;

    Unknown2C[10] = 0x14;

    Unknown2C[11] = 0x18;

    Unknown2C[12] = 0x18;

    Unknown2C[13] = 0x18;

    Unknown2C[14] = 0x18;

    Unknown2C[15] = 0x12;

    SkillCapsPre50[1] = 0xd2;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0xd2;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0xfc;

    SkillCapsPre50[8] = 0xd2;

    SkillCapsPre50[9] = 0xd2;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0xd2;

    SkillCapsPost50[8] = 0xf5;

    SkillCapsPost50[9] = 0xf5;

    SkillCapsPost50[1] = 0xf5;

    SkillCapsPost50[7] = 0xfc;

    SkillCapsPost50[4] = 0xf5;

    SkillCapsPost50[15] = 0xf5;

    break;

  case SKILL_EAGLE_STRIKE:

    nName = STR_EAGLE_STRIKE;

    ReuseTimer = 6000;

    Unknown08 = 0;

    BaseDamage = 7;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 0x14;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 9;

    Unknown2C[2] = 9;

    Unknown2C[3] = 9;

    Unknown2C[5] = 9;

    Unknown2C[4] = 9;

    Unknown2C[6] = 9;

    Unknown2C[7] = 9;

    Unknown2C[8] = 9;

    Unknown2C[9] = 9;

    Unknown2C[10] = 9;

    Unknown2C[11] = 9;

    Unknown2C[12] = 9;

    Unknown2C[13] = 9;

    Unknown2C[14] = 9;

    ImageIndex = 0x86;

    Unknown2C[15] = 9;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    SkillCapsPost50[7] = 0xe1;

    ImageIndex2 = 0x87;


    Accuracy = 0.2f;


    Unknown09 = 1;


    AltTimer = 2;

    break;

  case SKILL_EVOCATION:

    nName = STR_EVOCATION;

LAB_004d162b:

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 9;

    MinLevel[5] = 9;

    MinLevel[4] = 9;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 9;

    Unknown2C[1] = 8;

    Unknown2C[2] = 6;

    Unknown2C[3] = 2;

    Unknown2C[5] = 2;

    Unknown2C[4] = 2;

    Unknown2C[6] = 6;

    Unknown2C[7] = 8;

    Unknown2C[8] = 8;

    Unknown2C[9] = 8;

    Unknown2C[10] = 6;

    Unknown2C[11] = 6;

    Unknown2C[12] = 6;


    Unknown2C[13] = 6;

    Unknown2C[14] = 6;

    Unknown2C[15] = 6;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0xeb;

    SkillCapsPre50[3] = 0xeb;

    SkillCapsPre50[5] = 0xeb;

    SkillCapsPre50[4] = 0xeb;

    SkillCapsPre50[6] = 0xeb;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

LAB_004d400e:

    SkillCapsPre50[10] = 0xeb;

    SkillCapsPre50[11] = 0xeb;

    SkillCapsPre50[12] = 0xeb;

    SkillCapsPre50[13] = 0xeb;

    SkillCapsPre50[14] = 0xeb;

LAB_004d4022:

    SkillCapsPre50[15] = 0xeb;

    break;

  case SKILL_FEIGN_DEATH:

    nName = STR_FEIGN_DEATH;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 0x11;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 8;

    Unknown2C[2] = 8;

    Unknown2C[3] = 8;

    Unknown2C[5] = 8;

    Unknown2C[4] = 8;

    Unknown2C[6] = 8;

    Unknown2C[7] = 8;

    Unknown2C[8] = 8;

    Unknown2C[9] = 8;

    Unknown2C[10] = 8;

    Unknown2C[11] = 8;

    Unknown2C[12] = 8;

    Unknown2C[13] = 8;

    Unknown2C[14] = 8;

    ImageIndex = 0x90;

    Unknown2C[15] = 8;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    ImageIndex2 = 0x91;


    Unknown09 = 1;

    AltTimer = 1;

    break;

  case SKILL_FLETCHING:

    nName = STR_FLETCHING;


    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown0B = 0;

    Unknown2C[1] = 4;

    Unknown2C[2] = 4;

    Unknown2C[3] = 4;

    Unknown2C[5] = 4;

    Unknown2C[4] = 4;

    Unknown2C[6] = 4;

    Unknown2C[7] = 4;

    Unknown2C[8] = 4;

    Unknown2C[9] = 4;

    Unknown2C[10] = 4;

    Unknown2C[11] = 4;

    Unknown2C[12] = 4;

    Unknown2C[13] = 4;

    Unknown2C[14] = 4;

    Unknown2C[15] = 4;


    SkillCapsPre50[1] = 0xfa;

    SkillCapsPre50[2] = 0xfa;

    SkillCapsPre50[3] = 0xfa;

    SkillCapsPre50[5] = 0xfa;

    SkillCapsPre50[4] = 0xfa;

    SkillCapsPre50[6] = 0xfa;

    SkillCapsPre50[7] = 0xfa;

    SkillCapsPre50[8] = 0xfa;

    SkillCapsPre50[9] = 0xfa;

    SkillCapsPre50[10] = 0xfa;

    SkillCapsPre50[11] = 0xfa;

    SkillCapsPre50[12] = 0xfa;

    SkillCapsPre50[13] = 0xfa;

    SkillCapsPre50[14] = 0xfa;

    SkillCapsPre50[15] = 0xfa;


    ImageIndex = 0x68;

    ImageIndex2 = 0x69;

    break;

  case SKILL_FLYING_KICK:

    nName = STR_FLYING_KICK;

    ReuseTimer = 0x2134;

    Unknown08 = 0;

    BaseDamage = 0x19;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 0x1e;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 8;

    Unknown2C[2] = 8;

    Unknown2C[3] = 8;

    Unknown2C[5] = 8;

    Unknown2C[4] = 8;

    Unknown2C[6] = 8;

    Unknown2C[7] = 8;

    Unknown2C[8] = 8;

    Unknown2C[9] = 8;

    Unknown2C[10] = 8;

    Unknown2C[11] = 8;

    Unknown2C[12] = 8;

    Unknown2C[13] = 8;

    Unknown2C[14] = 8;

    ImageIndex = 0x80;

    ImageIndex2 = 0x81;

    Unknown2C[15] = 8;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 200;

    SkillCapsPost50[7] = 0xe1;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    Accuracy = 0.4f;


    Unknown09 = 1;


    AltTimer = 2;

    break;

  case SKILL_FORAGE:

    nName = STR_FORAGE;

    ReuseTimer = 100000;

    Unknown08 = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 3;

    MinLevel[6] = 5;

    MinLevel[7] = 1;

    MinLevel[8] = 0xc;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 0x10;

    Unknown2C[2] = 0x10;

    Unknown2C[3] = 0x10;

    Unknown2C[5] = 0x10;

    Unknown2C[4] = 0x10;

    Unknown2C[6] = 0x10;

    Unknown2C[7] = 0x10;

    Unknown2C[8] = 0x10;

    Unknown2C[9] = 0x10;

    Unknown2C[10] = 0x10;

    Unknown2C[11] = 0x10;

    Unknown2C[12] = 0x10;

    Unknown2C[13] = 0x10;

    Unknown2C[14] = 0x10;

    ImageIndex = 0x76;

    Unknown2C[15] = 0x10;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 200;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0x37;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    ImageIndex2 = 0x77;


    Unknown09 = 1;

    break;

  case SKILL_HAND_TO_HAND:

    nName = STR_HAND_TO_HAND;

    ReuseTimer = 0xdac;

    Unknown08 = 0;

    BaseDamage = 2;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 0x19;

    Unknown2C[2] = 0x1d;

    Unknown2C[3] = 0x19;

    Unknown2C[5] = 0x19;

    Unknown2C[4] = 0x19;

    Unknown2C[6] = 0x1d;

    Unknown2C[7] = 0x12;

    Unknown2C[8] = 0x19;

    Unknown2C[9] = 0x19;

    Unknown2C[10] = 0x1b;

    Unknown2C[11] = 0x22;

    Unknown2C[12] = 0x22;

    Unknown2C[13] = 0x22;

    Unknown2C[14] = 0x22;

    Unknown2C[15] = 0x12;

    SkillCapsPre50[1] = 100;

    SkillCapsPre50[2] = 0x4b;

    SkillCapsPre50[3] = 100;

    SkillCapsPre50[5] = 100;

    SkillCapsPre50[4] = 100;

    SkillCapsPre50[6] = 0x4b;

    SkillCapsPre50[7] = 0xe1;

    SkillCapsPre50[8] = 100;

    SkillCapsPre50[9] = 100;

    SkillCapsPre50[10] = 0x4b;

    SkillCapsPre50[11] = 0x4b;

    SkillCapsPre50[12] = 0x4b;

    SkillCapsPre50[13] = 0x4b;

    SkillCapsPre50[14] = 0x4b;

    SkillCapsPre50[15] = 200;

    SkillCapsPost50[7] = 0xfc;

    SkillCapsPost50[15] = 0xfa;


    Accuracy = 0.1f;

    break;

  case SKILL_HIDE:

    nName = STR_HIDE;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 0x23;

    MinLevel[4] = 0x19;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 0x19;

    MinLevel[9] = 3;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 4;

    Unknown2C[2] = 4;

    Unknown2C[3] = 4;

    Unknown2C[5] = 4;

    Unknown2C[4] = 4;

    Unknown2C[6] = 4;

    Unknown2C[7] = 4;

    Unknown2C[8] = 4;

    Unknown2C[9] = 3;

    Unknown2C[10] = 4;

    Unknown2C[11] = 4;

    Unknown2C[12] = 4;

    Unknown2C[13] = 4;

    Unknown2C[14] = 4;

    ImageIndex = 0x7c;

    Unknown2C[15] = 4;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0x4b;

    SkillCapsPre50[4] = 0x4b;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0x28;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    ImageIndex2 = 0x7d;


    Unknown09 = 1;

    break;

  case SKILL_JEWELRY_MAKING:

    nName = STR_JEWELRY_MAKING;


    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown0B = 0;

    Unknown2C[1] = 4;

    Unknown2C[2] = 4;

    Unknown2C[3] = 4;

    Unknown2C[5] = 4;

    Unknown2C[4] = 4;

    Unknown2C[6] = 4;

    Unknown2C[7] = 4;

    Unknown2C[8] = 4;

    Unknown2C[9] = 4;

    Unknown2C[10] = 4;

    Unknown2C[11] = 4;

    Unknown2C[12] = 4;

    Unknown2C[13] = 4;

    Unknown2C[14] = 4;

    Unknown2C[15] = 4;


    SkillCapsPre50[1] = 0xfa;

    SkillCapsPre50[2] = 0xfa;

    SkillCapsPre50[3] = 0xfa;

    SkillCapsPre50[5] = 0xfa;

    SkillCapsPre50[4] = 0xfa;

    SkillCapsPre50[6] = 0xfa;

    SkillCapsPre50[7] = 0xfa;

    SkillCapsPre50[8] = 0xfa;

    SkillCapsPre50[9] = 0xfa;

    SkillCapsPre50[10] = 0xfa;

    SkillCapsPre50[11] = 0xfa;

    SkillCapsPre50[12] = 0xfa;

    SkillCapsPre50[13] = 0xfa;

    SkillCapsPre50[14] = 0xfa;

    SkillCapsPre50[15] = 0xfa;


    ImageIndex = 0x68;

    ImageIndex2 = 0x69;

    break;

  case SKILL_KICK:

    nName = STR_KICK;

    ReuseTimer = 8000;

    Unknown08 = 0;

    BaseDamage = 3;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 5;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 5;

    Unknown2C[1] = 8;

    Unknown2C[2] = 8;

    Unknown2C[3] = 8;

    Unknown2C[5] = 8;

    Unknown2C[4] = 8;

    Unknown2C[6] = 8;

    Unknown2C[7] = 8;

    Unknown2C[8] = 8;

    Unknown2C[9] = 8;

    Unknown2C[10] = 8;

    Unknown2C[11] = 8;

    Unknown2C[12] = 8;

    Unknown2C[13] = 8;

    Unknown2C[14] = 8;

    ImageIndex = 0x84;

    Unknown2C[15] = 8;

    SkillCapsPre50[1] = 0x95;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0x95;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0xb4;

    SkillCapsPost50[1] = 0xd2;

    SkillCapsPost50[7] = 0xfa;

    SkillCapsPost50[4] = 0xcd;

    SkillCapsPost50[15] = 0xe6;

    ImageIndex2 = 0x85;


    Accuracy = 0.2f;


    Unknown09 = 1;


    AltTimer = 2;

    break;

  case SKILL_MEDITATE:

    nName = STR_MEDITATE;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 8;

    MinLevel[3] = 0xc;

    MinLevel[5] = 0xc;

    MinLevel[4] = 0xc;

    MinLevel[6] = 8;

    MinLevel[7] = 1;

    MinLevel[8] = 10;

    MinLevel[9] = 1;

    MinLevel[10] = 8;

    MinLevel[11] = 4;

    MinLevel[12] = 4;

    MinLevel[13] = 4;

    MinLevel[14] = 4;

    MinLevel[15] = 0xc;

    Unknown2C[1] = 10;

    Unknown2C[2] = 10;

    Unknown2C[3] = 10;

    Unknown2C[5] = 10;

    Unknown2C[4] = 10;

    Unknown2C[6] = 10;

    Unknown2C[7] = 10;

    Unknown2C[8] = 10;

    Unknown2C[9] = 10;

    Unknown2C[10] = 10;

    Unknown2C[11] = 10;

    Unknown2C[12] = 10;

    Unknown2C[13] = 10;

    Unknown2C[14] = 10;

    Unknown2C[15] = 10;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0xf5;

    SkillCapsPre50[3] = 0xb9;

    SkillCapsPre50[5] = 0xb9;

    SkillCapsPre50[4] = 0xb9;

    SkillCapsPre50[6] = 0xf0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 1;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0xf5;

    SkillCapsPre50[11] = 0xf5;

    SkillCapsPre50[12] = 0xf5;

    SkillCapsPre50[13] = 0xf5;

    SkillCapsPre50[14] = 0xf5;

    SkillCapsPre50[15] = 0xb9;

    SkillCapsPost50[13] = 0xfc;

    SkillCapsPost50[14] = 0xfc;

    SkillCapsPost50[11] = 0xfc;

    SkillCapsPost50[12] = 0xfc;

    SkillCapsPost50[2] = 0xfc;

    SkillCapsPost50[6] = 0xfc;

    SkillCapsPost50[10] = 0xfc;

    SkillCapsPost50[5] = 0xe2;

    SkillCapsPost50[3] = 0xe2;

    SkillCapsPost50[4] = 0xe2;

    SkillCapsPost50[15] = 0xe2;

    break;

  case SKILL_MEND:

    nName = STR_MEND;

    ReuseTimer = 360000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 4;

    Unknown2C[2] = 4;

    Unknown2C[3] = 4;

    Unknown2C[5] = 4;

    Unknown2C[4] = 4;

    Unknown2C[6] = 4;

    Unknown2C[7] = 4;

    Unknown2C[8] = 4;

    Unknown2C[9] = 4;

    Unknown2C[10] = 4;

    Unknown2C[11] = 4;

    Unknown2C[12] = 4;

    Unknown2C[13] = 4;

    Unknown2C[14] = 4;

    ImageIndex = 0x98;

    Unknown2C[15] = 4;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    ImageIndex2 = 0x99;


    Unknown09 = 1;

    AltTimer = 1;

    break;

  case SKILL_OFFENSE:

    nName = STR_OFFENSE;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 0xf;

    Unknown2C[2] = 0x12;

    Unknown2C[3] = 0xf;

    Unknown2C[5] = 0xf;

    Unknown2C[4] = 0xf;

    Unknown2C[6] = 0x12;

    Unknown2C[7] = 0xf;

    Unknown2C[8] = 0xf;

    Unknown2C[9] = 0xf;

    Unknown2C[10] = 0x10;

    Unknown2C[11] = 0x12;

    SkillCapsPre50[2] = 200;

    SkillCapsPre50[3] = 200;

    SkillCapsPre50[5] = 200;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[8] = 200;

    SkillCapsPre50[10] = 200;

    SkillCapsPre50[15] = 200;

    Unknown2C[12] = 0x12;


    Unknown2C[13] = 0x12;

    Unknown2C[14] = 0x12;

    Unknown2C[15] = 0xf;

    SkillCapsPre50[1] = 0xd2;

    SkillCapsPre50[4] = 0xd2;

    SkillCapsPre50[7] = 0xe6;

    SkillCapsPre50[9] = 0xd2;

    SkillCapsPre50[11] = 0x8c;

    SkillCapsPre50[12] = 0x8c;

    SkillCapsPre50[13] = 0x8c;

    SkillCapsPre50[14] = 0x8c;

    SkillCapsPost50[9] = 0xfc;

    SkillCapsPost50[7] = 0xfc;

    SkillCapsPost50[1] = 0xfc;

    SkillCapsPost50[4] = 0xfc;

    SkillCapsPost50[5] = 0xe1;

    SkillCapsPost50[3] = 0xe1;

    SkillCapsPost50[8] = 0xfc;

    cap = 0xfc;

LAB_004d335b:

    SkillCapsPost50[15] = cap;

    break;

  case SKILL_PARRY:

    nName = STR_PARRY_SKILL;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 10;

    MinLevel[2] = 1;

    MinLevel[3] = 0x11;

    MinLevel[5] = 0x11;

    MinLevel[4] = 0x12;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 0x35;

    MinLevel[9] = 0xc;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 0xc;

    Unknown2C[2] = 0xc;

    Unknown2C[3] = 0xc;

    Unknown2C[5] = 0xc;

    Unknown2C[4] = 0xc;

    Unknown2C[6] = 0xc;

    Unknown2C[7] = 0xc;

    Unknown2C[8] = 0xc;

    Unknown2C[9] = 0xc;

    Unknown2C[10] = 0xc;

    Unknown2C[11] = 0xc;

    Unknown2C[12] = 0xc;

    Unknown2C[13] = 0xc;

    Unknown2C[14] = 0xc;

    Unknown2C[15] = 0xc;

    SkillCapsPre50[1] = 200;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0xaf;

    SkillCapsPre50[5] = 0xaf;

    SkillCapsPre50[4] = 0xb9;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0x4b;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    SkillCapsPost50[4] = 0xdc;

    SkillCapsPost50[9] = 0xe6;

    SkillCapsPost50[1] = 0xe6;

    SkillCapsPost50[5] = 0xcd;

    SkillCapsPost50[3] = 0xcd;

    SkillCapsPost50[8] = 0xb9;

    break;

  case SKILL_PERCUSSION_INSTRUMENTS:

    nName = STR_PERCUSSION_INSTRUMENTS;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 5;

LAB_004d451e:

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 0x14;

    Unknown2C[2] = 0x14;

    Unknown2C[3] = 0x14;

    Unknown2C[5] = 0x14;

    Unknown2C[4] = 0x14;

    Unknown2C[6] = 0x14;

    Unknown2C[7] = 0x14;

    Unknown2C[8] = 0x14;

    Unknown2C[9] = 0x14;

    Unknown2C[10] = 0x14;

    Unknown2C[11] = 0x14;

    Unknown2C[12] = 0x14;

    Unknown2C[13] = 0x14;

    Unknown2C[14] = 0x14;

    Unknown2C[15] = 0x14;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0xeb;

LAB_004d462a:

    SkillCapsPre50[9] = 0;

LAB_004d462e:

    SkillCapsPre50[10] = 0;

LAB_004d4632:

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

LAB_004d4642:

    SkillCapsPre50[15] = 0;

    break;

  case SKILL_PICK_LOCK:

    nName = STR_PICK_LOCK;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 0x28;

    MinLevel[9] = 6;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 0x10;

    Unknown2C[2] = 0x10;

    Unknown2C[3] = 0x10;

    Unknown2C[5] = 0x10;

    Unknown2C[4] = 0x10;

    Unknown2C[6] = 0x10;

    Unknown2C[7] = 0x10;

    Unknown2C[8] = 8;

    Unknown2C[9] = 4;

    Unknown2C[10] = 0x10;

    Unknown2C[11] = 0x10;

    Unknown2C[12] = 0x10;

    Unknown2C[13] = 0x10;

    Unknown2C[14] = 0x10;

    ImageIndex = 0x94;

    ImageIndex2 = 0x95;

    Unknown2C[15] = 0x10;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 100;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    Unknown09 = 1;

LAB_004d3593:

    SkillCapsPost50[9] = 0xd2;

    break;

  case SKILL_PIERCING:

    nName = STR_PIERCING;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;






    MinLevel[14] = 1;

    MinLevel[15] = 1;

    SkillCapsPre50[1] = cap;

    SkillCapsPre50[11] = 0x6e;
    SkillCapsPre50[12] = 0x6e;
    SkillCapsPre50[13] = 0x6e;
    SkillCapsPre50[14] = 0x6e;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = cap;

    SkillCapsPre50[5] = cap;

    SkillCapsPre50[4] = cap;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = cap;

    SkillCapsPre50[9] = 0xd2;

    SkillCapsPre50[10] = cap;

    SkillCapsPre50[15] = cap;

    SkillCapsPost50[1] = 0xf0;


    SkillCapsPost50[9] = 0xfa;

    SkillCapsPost50[8] = 0xfa;

    SkillCapsPost50[4] = 0xf0;

    SkillCapsPost50[5] = 0xe1;

    SkillCapsPost50[3] = 0xe1;

    SkillCapsPost50[15] = 0xe1;

    Accuracy = 0.05f;

    break;

  case SKILL_POTTERY:

    nName = STR_POTTERY;

LAB_004d2ac8:

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown0B = 0;

    Unknown2C[1] = 4;

    Unknown2C[2] = 4;

    Unknown2C[3] = 4;

    Unknown2C[5] = 4;

    Unknown2C[4] = 4;

    Unknown2C[6] = 4;

    Unknown2C[7] = 4;

    Unknown2C[8] = 4;

    Unknown2C[9] = 4;

    Unknown2C[10] = 4;

    Unknown2C[11] = 4;

    Unknown2C[12] = 4;

    Unknown2C[13] = 4;

    Unknown2C[14] = 4;

    Unknown2C[15] = 4;

LAB_004d40bd:

    SkillCapsPre50[1] = 0xfa;

    SkillCapsPre50[2] = 0xfa;

    SkillCapsPre50[3] = 0xfa;

    SkillCapsPre50[5] = 0xfa;

    SkillCapsPre50[4] = 0xfa;

    SkillCapsPre50[6] = 0xfa;

    SkillCapsPre50[7] = 0xfa;

    SkillCapsPre50[8] = 0xfa;

    SkillCapsPre50[9] = 0xfa;

    SkillCapsPre50[10] = 0xfa;

    SkillCapsPre50[11] = 0xfa;

    SkillCapsPre50[12] = 0xfa;

    SkillCapsPre50[13] = 0xfa;

    SkillCapsPre50[14] = 0xfa;

    SkillCapsPre50[15] = 0xfa;

LAB_004d40fe:

    ImageIndex = 0x68;

    ImageIndex2 = 0x69;

    break;

  case SKILL_TAUNT:

    nName = STR_TAUNT_SKILL;

    ReuseTimer = 6000;

    Unknown08 = 0;

    BaseDamage = 0;

    AltTimer = 1;

    Unknown09 = 1;

    ImageIndex = 0xa0;

    ImageIndex2 = 0xa1;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 4;

    Unknown2C[2] = 4;

    Unknown2C[3] = 4;

    Unknown2C[5] = 4;

    Unknown2C[4] = 4;

    Unknown2C[6] = 4;

    Unknown2C[7] = 4;

    Unknown2C[8] = 4;

    Unknown2C[9] = 4;

    Unknown2C[10] = 4;

    Unknown2C[11] = 4;

    Unknown2C[12] = 4;

    Unknown2C[13] = 4;

    Unknown2C[14] = 4;

    Unknown2C[15] = 4;

    SkillCapsPre50[1] = 200;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0xb4;

    SkillCapsPre50[5] = 0xb4;

    SkillCapsPre50[4] = 0x96;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 100;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 100;

    SkillCapsPost50[1] = 0xe6;

    SkillCapsPost50[5] = 0xdc;

    SkillCapsPost50[3] = 0xdc;

    break;

  case SKILL_RIPOSTE:

    nName = STR_RIPOSTE_SKILL;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 0x19;

    MinLevel[2] = 1;

    MinLevel[3] = 0x1e;

    MinLevel[5] = 0x1e;

    MinLevel[4] = 0x23;

    MinLevel[6] = 1;

    MinLevel[7] = 0x23;

    MinLevel[8] = 0x3a;

    MinLevel[9] = 0x1e;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 0x28;

    Unknown2C[1] = 0xc;

    Unknown2C[2] = 0xc;

    Unknown2C[3] = 0xc;

    Unknown2C[5] = 0xc;

    Unknown2C[4] = 0xc;

    Unknown2C[6] = 0xc;

    Unknown2C[7] = 0xc;

    Unknown2C[8] = 0xc;

    Unknown2C[9] = 0xc;

    Unknown2C[10] = 0xc;

    Unknown2C[11] = 0xc;

    Unknown2C[12] = 0xc;

    Unknown2C[13] = 0xc;

    Unknown2C[14] = 0xc;

    Unknown2C[15] = 0xc;

    SkillCapsPre50[1] = 200;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0xaf;

    SkillCapsPre50[5] = 0xaf;

    SkillCapsPre50[4] = 0x96;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 0x4b;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0x96;

    SkillCapsPost50[9] = 0xe1;

    SkillCapsPost50[7] = 0xe1;

    SkillCapsPost50[1] = 0xe1;

    SkillCapsPost50[5] = 200;

    SkillCapsPost50[3] = 200;

    SkillCapsPost50[15] = 0xb9;

    SkillCapsPost50[4] = 0xb9;

    break;

  case SKILL_ROUND_KICK:

    nName = STR_ROUND_KICK;

    ReuseTimer = 0x2134;

    Unknown08 = 0;

    BaseDamage = 5;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 5;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 9;

    Unknown2C[2] = 9;

    Unknown2C[3] = 9;

    Unknown2C[5] = 9;

    Unknown2C[4] = 9;

    Unknown2C[6] = 9;

    Unknown2C[7] = 9;

    Unknown2C[8] = 9;

    Unknown2C[9] = 9;

    Unknown2C[10] = 9;

    Unknown2C[11] = 9;

    Unknown2C[12] = 9;

    Unknown2C[13] = 9;

    Unknown2C[14] = 9;

    ImageIndex = 0x82;

    Unknown2C[15] = 9;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    SkillCapsPost50[7] = 0xe1;

    ImageIndex2 = 0x83;

LAB_004d27cb:

    Accuracy = 0.25f;


    Unknown09 = 1;


    AltTimer = 2;

    break;

  case SKILL_SAFE_FALL:

    nName = STR_SAFE_FALL;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 3;

    MinLevel[8] = 0x18;

    MinLevel[9] = 0xc;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 5;

    Unknown2C[2] = 5;

    Unknown2C[3] = 5;

    Unknown2C[5] = 5;

    Unknown2C[4] = 5;

    Unknown2C[6] = 5;

    Unknown2C[7] = 5;

    Unknown2C[8] = 5;

    Unknown2C[9] = 5;

    Unknown2C[10] = 5;

    Unknown2C[11] = 5;

    Unknown2C[12] = 5;

    Unknown2C[13] = 5;

    Unknown2C[14] = 5;

    Unknown2C[15] = 5;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 0x28;

    SkillCapsPre50[9] = 0x5e;


    SkillCapsPre50[10] = 0;


    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;


    SkillCapsPre50[15] = 0;

    break;

  case SKILL_SENSE_HEADING:

    nName = STR_SENSE_HEADING;

    ReuseTimer = 2000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 7;

    Unknown2C[2] = 7;

    Unknown2C[3] = 7;

    Unknown2C[5] = 7;

    Unknown2C[4] = 7;

    Unknown2C[6] = 7;

    Unknown2C[7] = 7;

    Unknown2C[8] = 7;

    Unknown2C[9] = 7;

    Unknown2C[10] = 7;

    Unknown2C[11] = 7;

    Unknown2C[12] = 7;

    Unknown2C[13] = 7;

    Unknown2C[14] = 7;

    ImageIndex = 0x70;

    Unknown2C[15] = 7;

    SkillCapsPre50[1] = 200;

    SkillCapsPre50[2] = 200;

    SkillCapsPre50[3] = 200;

    SkillCapsPre50[5] = 200;

    SkillCapsPre50[4] = 200;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 200;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 200;

    SkillCapsPre50[11] = 200;

    SkillCapsPre50[12] = 200;

    SkillCapsPre50[13] = 200;

    SkillCapsPre50[14] = 200;

    SkillCapsPre50[15] = 200;

    ImageIndex2 = 0x71;


    Unknown09 = 1;

    break;

  case SKILL_SENSE_TRAPS:

    nName = STR_SENSE_TRAPS;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 0x14;

    MinLevel[9] = 8;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 8;

    Unknown2C[2] = 8;

    Unknown2C[3] = 8;

    Unknown2C[5] = 8;

    Unknown2C[4] = 8;

    Unknown2C[6] = 8;

    Unknown2C[7] = 8;

    Unknown2C[8] = 8;

    Unknown2C[9] = 8;

    Unknown2C[10] = 8;

    Unknown2C[11] = 8;

    Unknown2C[12] = 8;

    Unknown2C[13] = 8;

    Unknown2C[14] = 8;

    Unknown09 = 1;

    ImageIndex = 0x9c;

    Unknown2C[15] = 8;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0x4b;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    ImageIndex2 = 0x9d;

    break;

  case SKILL_SINGING:

    nName = STR_SINGING;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    goto LAB_004d451e;

  case SKILL_SNEAK:

    nName = STR_SNEAK;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 10;

    MinLevel[6] = 1;

    MinLevel[7] = 8;

    MinLevel[8] = 0x11;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 4;

    Unknown2C[2] = 4;

    Unknown2C[3] = 4;

    Unknown2C[5] = 4;

    Unknown2C[4] = 4;

    Unknown2C[6] = 4;

    Unknown2C[7] = 4;

    Unknown2C[8] = 4;

    Unknown2C[9] = 3;

    Unknown2C[10] = 4;

    Unknown2C[11] = 4;

    Unknown2C[12] = 4;

    Unknown2C[13] = 4;

    Unknown2C[14] = 4;

    ImageIndex = 0x6a;

    Unknown2C[15] = 4;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0x4b;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0x71;

    SkillCapsPre50[8] = 0x4b;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    ImageIndex2 = 0x6b;


    Unknown09 = 1;

    break;

  case SKILL_SPECIALIZE_ABJURE:

    nName = STR_SPECIALIZE_ABJURE;


    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 0x1e;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 0x1e;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 0x1e;

    MinLevel[11] = 0x14;

    MinLevel[12] = 0x14;

    MinLevel[13] = 0x14;

    MinLevel[14] = 0x14;

    MinLevel[15] = 1;

    Unknown2C[1] = 0x1c;

    Unknown2C[2] = 0x1c;

    Unknown2C[3] = 0x1c;

    Unknown2C[5] = 0x1c;

    Unknown2C[4] = 0x1c;

    Unknown2C[6] = 0x1c;

    Unknown2C[7] = 0x1c;

    Unknown2C[8] = 0x1c;

    Unknown2C[9] = 0x1c;

    Unknown2C[10] = 0x1c;

    Unknown2C[11] = 0x1c;

    Unknown2C[12] = 0x1c;

    Unknown2C[13] = 0x1c;

    Unknown2C[14] = 0x1c;

    Unknown2C[15] = 0x1c;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 200;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 200;


    SkillCapsPre50[11] = 200;

    SkillCapsPre50[12] = 200;

    SkillCapsPre50[13] = 200;

    SkillCapsPre50[14] = 200;


    SkillCapsPre50[15] = 0;

    break;

  case SKILL_SPECIALIZE_ALTERATION:

    nName = STR_SPECIALIZE_ALTERATION;


    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 0x1e;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 0x1e;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 0x1e;

    MinLevel[11] = 0x14;

    MinLevel[12] = 0x14;

    MinLevel[13] = 0x14;

    MinLevel[14] = 0x14;

    MinLevel[15] = 1;

    Unknown2C[1] = 0x1c;

    Unknown2C[2] = 0x1c;

    Unknown2C[3] = 0x1c;

    Unknown2C[5] = 0x1c;

    Unknown2C[4] = 0x1c;

    Unknown2C[6] = 0x1c;

    Unknown2C[7] = 0x1c;

    Unknown2C[8] = 0x1c;

    Unknown2C[9] = 0x1c;

    Unknown2C[10] = 0x1c;

    Unknown2C[11] = 0x1c;

    Unknown2C[12] = 0x1c;

    Unknown2C[13] = 0x1c;

    Unknown2C[14] = 0x1c;

    Unknown2C[15] = 0x1c;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 200;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 200;


    SkillCapsPre50[11] = 200;

    SkillCapsPre50[12] = 200;

    SkillCapsPre50[13] = 200;

    SkillCapsPre50[14] = 200;


    SkillCapsPre50[15] = 0;

    break;

  case SKILL_SPECIALIZE_CONJURATION:

    nName = STR_SPECIALIZE_CONJURATION;


    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 0x1e;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 0x1e;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 0x1e;

    MinLevel[11] = 0x14;

    MinLevel[12] = 0x14;

    MinLevel[13] = 0x14;

    MinLevel[14] = 0x14;

    MinLevel[15] = 1;

    Unknown2C[1] = 0x1c;

    Unknown2C[2] = 0x1c;

    Unknown2C[3] = 0x1c;

    Unknown2C[5] = 0x1c;

    Unknown2C[4] = 0x1c;

    Unknown2C[6] = 0x1c;

    Unknown2C[7] = 0x1c;

    Unknown2C[8] = 0x1c;

    Unknown2C[9] = 0x1c;

    Unknown2C[10] = 0x1c;

    Unknown2C[11] = 0x1c;

    Unknown2C[12] = 0x1c;

    Unknown2C[13] = 0x1c;

    Unknown2C[14] = 0x1c;

    Unknown2C[15] = 0x1c;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 200;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 200;


    SkillCapsPre50[11] = 200;

    SkillCapsPre50[12] = 200;

    SkillCapsPre50[13] = 200;

    SkillCapsPre50[14] = 200;


    SkillCapsPre50[15] = 0;

    break;

  case SKILL_SPECIALIZE_DIVINATION:

    nName = STR_SPECIALIZE_DIVINATION;


    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 0x1e;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 0x1e;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 0x1e;

    MinLevel[11] = 0x14;

    MinLevel[12] = 0x14;

    MinLevel[13] = 0x14;

    MinLevel[14] = 0x14;

    MinLevel[15] = 1;

    Unknown2C[1] = 0x1c;

    Unknown2C[2] = 0x1c;

    Unknown2C[3] = 0x1c;

    Unknown2C[5] = 0x1c;

    Unknown2C[4] = 0x1c;

    Unknown2C[6] = 0x1c;

    Unknown2C[7] = 0x1c;

    Unknown2C[8] = 0x1c;

    Unknown2C[9] = 0x1c;

    Unknown2C[10] = 0x1c;

    Unknown2C[11] = 0x1c;

    Unknown2C[12] = 0x1c;

    Unknown2C[13] = 0x1c;

    Unknown2C[14] = 0x1c;

    Unknown2C[15] = 0x1c;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 200;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 200;


    SkillCapsPre50[11] = 200;

    SkillCapsPre50[12] = 200;

    SkillCapsPre50[13] = 200;

    SkillCapsPre50[14] = 200;


    SkillCapsPre50[15] = 0;

    break;

  case SKILL_SPECIALIZE_EVOCATION:

    nName = STR_SPECIALIZE_EVOCATION;

LAB_004d3d77:

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 0x1e;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 0x1e;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 0x1e;

    MinLevel[11] = 0x14;

    MinLevel[12] = 0x14;

    MinLevel[13] = 0x14;

    MinLevel[14] = 0x14;

    MinLevel[15] = 1;

    Unknown2C[1] = 0x1c;

    Unknown2C[2] = 0x1c;

    Unknown2C[3] = 0x1c;

    Unknown2C[5] = 0x1c;

    Unknown2C[4] = 0x1c;

    Unknown2C[6] = 0x1c;

    Unknown2C[7] = 0x1c;

    Unknown2C[8] = 0x1c;

    Unknown2C[9] = 0x1c;

    Unknown2C[10] = 0x1c;

    Unknown2C[11] = 0x1c;

    Unknown2C[12] = 0x1c;

    Unknown2C[13] = 0x1c;

    Unknown2C[14] = 0x1c;

    Unknown2C[15] = 0x1c;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 200;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 200;

LAB_004d3e29:

    SkillCapsPre50[11] = 200;

    SkillCapsPre50[12] = 200;

    SkillCapsPre50[13] = 200;

    SkillCapsPre50[14] = 200;


    SkillCapsPre50[15] = 0;

    break;

  case SKILL_PICK_POCKETS:

    nName = STR_PICK_POCKETS;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 7;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 4;

    Unknown2C[2] = 4;

    Unknown2C[3] = 4;

    Unknown2C[5] = 4;

    Unknown2C[4] = 4;

    Unknown2C[6] = 4;

    Unknown2C[7] = 4;

    Unknown2C[8] = 4;

    Unknown2C[9] = 4;

    Unknown2C[10] = 4;

    Unknown2C[11] = 4;

    Unknown2C[12] = 4;

    Unknown2C[13] = 4;

    Unknown2C[14] = 4;

    ImageIndex = 0x92;

    Unknown2C[15] = 4;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    ImageIndex2 = 0x93;


    Unknown09 = 1;

    break;

  case SKILL_STRINGED_INSTRUMENTS:

    nName = STR_STRINGED_INSTRUMENTS;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 8;

    goto LAB_004d451e;

  case SKILL_SWIMMING:

    nName = STR_SWIMMING;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 8;

    Unknown2C[2] = 8;

    Unknown2C[3] = 8;

    Unknown2C[5] = 8;

    Unknown2C[4] = 8;

    Unknown2C[6] = 8;

    Unknown2C[7] = 8;

    Unknown2C[8] = 8;

    Unknown2C[9] = 8;

    Unknown2C[10] = 8;

    Unknown2C[11] = 8;

    Unknown2C[12] = 8;


    Unknown2C[13] = 8;

    Unknown2C[14] = 8;

    Unknown2C[15] = 8;

    SkillCapsPre50[1] = 200;

    SkillCapsPre50[2] = 200;

    SkillCapsPre50[3] = 200;

    SkillCapsPre50[5] = 200;

    SkillCapsPre50[4] = 200;

    SkillCapsPre50[6] = 200;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 200;

    SkillCapsPre50[9] = 200;


    SkillCapsPre50[10] = 200;

    SkillCapsPre50[11] = 200;

    SkillCapsPre50[12] = 200;

    SkillCapsPre50[13] = 200;

    SkillCapsPre50[14] = 200;


    SkillCapsPre50[15] = 200;

    break;

  case SKILL_TAILORING:

    nName = STR_TAILORING;


    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown0B = 0;

    Unknown2C[1] = 2;

    Unknown2C[2] = 2;

    Unknown2C[3] = 2;

    Unknown2C[5] = 2;

    Unknown2C[4] = 2;

    Unknown2C[6] = 2;

    Unknown2C[7] = 2;

    Unknown2C[8] = 2;

    Unknown2C[9] = 2;

    Unknown2C[10] = 2;

    Unknown2C[11] = 2;

    Unknown2C[12] = 2;

    Unknown2C[13] = 2;

    Unknown2C[14] = 2;

    Unknown2C[15] = 2;


    SkillCapsPre50[1] = 0xfa;

    SkillCapsPre50[2] = 0xfa;

    SkillCapsPre50[3] = 0xfa;

    SkillCapsPre50[5] = 0xfa;

    SkillCapsPre50[4] = 0xfa;

    SkillCapsPre50[6] = 0xfa;

    SkillCapsPre50[7] = 0xfa;

    SkillCapsPre50[8] = 0xfa;

    SkillCapsPre50[9] = 0xfa;

    SkillCapsPre50[10] = 0xfa;

    SkillCapsPre50[11] = 0xfa;

    SkillCapsPre50[12] = 0xfa;

    SkillCapsPre50[13] = 0xfa;

    SkillCapsPre50[14] = 0xfa;

    SkillCapsPre50[15] = 0xfa;


    ImageIndex = 0x68;

    ImageIndex2 = 0x69;

    break;

  case SKILL_THROWING:

    nName = STR_THROWING;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 2;

    Unknown2C[2] = 4;

    Unknown2C[3] = 4;

    Unknown2C[5] = 4;

    Unknown2C[4] = 4;

    Unknown2C[6] = 4;

    Unknown2C[7] = 2;

    Unknown2C[8] = 4;

    Unknown2C[9] = 2;

    Unknown2C[10] = 4;

    Unknown2C[11] = 4;

    SkillCapsPre50[1] = 0x71;

    SkillCapsPre50[4] = 0x71;

    SkillCapsPre50[7] = 0x71;

    SkillCapsPre50[8] = 0x71;

    SkillCapsPre50[15] = 0x71;

    Unknown2C[12] = 4;

    Unknown2C[13] = 4;

    Unknown2C[14] = 4;

    Unknown2C[15] = 2;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[9] = 0xdc;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0x4b;

    SkillCapsPre50[12] = 0x4b;

    SkillCapsPre50[13] = 0x4b;

    SkillCapsPre50[14] = 0x4b;

    SkillCapsPost50[7] = 200;

    SkillCapsPost50[1] = 200;

    SkillCapsPost50[9] = 0xfa;

LAB_004d41fe:

    Accuracy = 0.1f;

    break;

  case SKILL_TIGER_CLAW:

    nName = STR_TIGER_CLAW;

    ReuseTimer = 0x157c;

    Unknown08 = 0;

    BaseDamage = 4;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 10;

    MinLevel[8] = 1;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 9;

    Unknown2C[2] = 9;

    Unknown2C[3] = 9;

    Unknown2C[5] = 9;

    Unknown2C[4] = 9;

    Unknown2C[6] = 9;

    Unknown2C[7] = 9;

    Unknown2C[8] = 9;

    Unknown2C[9] = 9;

    Unknown2C[10] = 9;

    Unknown2C[11] = 9;

    Unknown2C[12] = 9;

    Unknown2C[13] = 9;

    Unknown2C[14] = 9;

    ImageIndex = 0x88;

    Unknown2C[15] = 9;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 200;

    SkillCapsPre50[8] = 0;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    SkillCapsPost50[7] = 0xe1;

    ImageIndex2 = 0x89;

LAB_004d42f7:

    Accuracy = 0.2f;

LAB_004d4301:

    Unknown09 = 1;

LAB_004d4305:

    AltTimer = 2;

    break;

  case SKILL_TRACKING:

    nName = STR_TRACKING;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 0x14;

    MinLevel[7] = 1;

    MinLevel[8] = 0x23;

    MinLevel[9] = 1;

    MinLevel[10] = 1;

    MinLevel[11] = 1;

    MinLevel[12] = 1;

    MinLevel[13] = 1;

    MinLevel[14] = 1;

    MinLevel[15] = 1;

    Unknown2C[1] = 8;

    Unknown2C[2] = 8;

    Unknown2C[3] = 8;

    Unknown2C[5] = 8;

    Unknown2C[4] = 8;

    Unknown2C[6] = 8;

    Unknown2C[7] = 8;

    Unknown2C[8] = 8;

    Unknown2C[9] = 8;

    Unknown2C[10] = 8;

    Unknown2C[11] = 8;

    Unknown2C[12] = 8;

    Unknown2C[13] = 8;

    Unknown2C[14] = 8;

    ImageIndex = 0x78;

    Unknown2C[15] = 8;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 200;

    SkillCapsPre50[6] = 0x7d;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 100;

    SkillCapsPre50[9] = 0;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    ImageIndex2 = 0x79;

LAB_004d43f1:

    Unknown09 = 1;

    break;

  case SKILL_INTIMIDATION:

    nName = STR_INTIMIDATION;

    ReuseTimer = 10000;

    Unknown08 = 0;

    BaseDamage = 2;

    MinLevel[1] = 0;

    MinLevel[2] = 0;

    MinLevel[3] = 0;

    MinLevel[5] = 0;

    MinLevel[4] = 0;

    MinLevel[6] = 0;

    MinLevel[7] = 0x12;

    MinLevel[8] = 0x1a;

    MinLevel[9] = 0x16;

    MinLevel[10] = 0;

    MinLevel[11] = 0;

    MinLevel[12] = 0;

    MinLevel[13] = 0;

    MinLevel[14] = 0;

    MinLevel[15] = 0;

    Unknown2C[1] = 0xc;

    Unknown2C[2] = 0xc;

    Unknown2C[3] = 0xc;

    Unknown2C[5] = 0xc;

    Unknown2C[4] = 0xc;

    Unknown2C[6] = 0xc;

    Unknown2C[7] = 4;

    Unknown2C[8] = 6;

    Unknown2C[9] = 2;

    Unknown2C[10] = 0xc;

    Unknown2C[11] = 0xc;

    Unknown2C[12] = 0xc;

    Unknown2C[13] = 0xc;

    Unknown2C[14] = 0xc;



    Unknown2C[15] = 0xc;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 200;

    ImageIndex = 0x9a;
    ImageIndex2 = 0x9b;

    SkillCapsPre50[8] = 100;

    SkillCapsPre50[9] = 200;

    SkillCapsPre50[10] = 0;

    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;

    SkillCapsPre50[15] = 0;

    Accuracy = 2.5f;


    Unknown09 = 1;

    AltTimer = 1;

    break;

  case SKILL_WIND_INSTRUMENTS:

    nName = STR_WIND_INSTRUMENTS;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 1;

    MinLevel[2] = 1;

    MinLevel[3] = 1;

    MinLevel[5] = 1;

    MinLevel[4] = 1;

    MinLevel[6] = 1;

    MinLevel[7] = 1;

    MinLevel[8] = 0xe;

    goto LAB_004d451e;

  default:

    nName = STR_NONE;

    ReuseTimer = 0;

    Unknown08 = 0;

    BaseDamage = 0;

    MinLevel[1] = 0;

    MinLevel[2] = 0;

    MinLevel[3] = 0;

    MinLevel[5] = 0;

    MinLevel[4] = 0;

    MinLevel[6] = 0;

    MinLevel[7] = 0;

    MinLevel[8] = 0;

    MinLevel[9] = 0;

    MinLevel[10] = 0;

    MinLevel[11] = 0;

    MinLevel[12] = 0;

    MinLevel[13] = 0;

    MinLevel[14] = 0;

    MinLevel[15] = 0;

    Unknown2C[1] = 0;

    Unknown2C[2] = 0;

    Unknown2C[3] = 0;

    Unknown2C[5] = 0;

    Unknown2C[4] = 0;

    Unknown2C[6] = 0;

    Unknown2C[7] = 0;

    Unknown2C[8] = 0;

    Unknown2C[9] = 0;

    Unknown2C[10] = 0;

    Unknown2C[11] = 0;

    Unknown2C[12] = 0;

    Unknown2C[13] = 0;

    Unknown2C[14] = 0;

    Unknown2C[15] = 0;

    SkillCapsPre50[1] = 0;

    SkillCapsPre50[2] = 0;

    SkillCapsPre50[3] = 0;

    SkillCapsPre50[5] = 0;

    SkillCapsPre50[4] = 0;

    SkillCapsPre50[6] = 0;

    SkillCapsPre50[7] = 0;

    SkillCapsPre50[8] = 0;


    SkillCapsPre50[9] = 0;


    SkillCapsPre50[10] = 0;


    SkillCapsPre50[11] = 0;

    SkillCapsPre50[12] = 0;

    SkillCapsPre50[13] = 0;

    SkillCapsPre50[14] = 0;


    SkillCapsPre50[15] = 0;

    break;

  }

  switch ((int)skill) {

  case SKILL_2H_BLUNT:

  case SKILL_2H_SLASHING:

    {

      Unknown2C[1] = 0xc;

      Unknown2C[2] = 0x11;

      Unknown2C[3] = 0xc;

      Unknown2C[5] = 0xc;

      Unknown2C[4] = 0xc;

      Unknown2C[6] = 0x11;

      Unknown2C[7] = 0xc;

      Unknown2C[8] = 0xc;

      Unknown2C[9] = 0xc;

      Unknown2C[10] = 0xf;

      Unknown2C[11] = 0x13;

      Unknown2C[12] = 0x13;

      Unknown2C[13] = 0x13;

      Unknown2C[14] = 0x13;

      Unknown2C[15] = 0xc;

      break;

    }

  case SKILL_1H_BLUNT:

  case SKILL_1H_SLASHING:

  case SKILL_PIERCING:

    Unknown2C[1] = 0xf;

    Unknown2C[2] = 0x12;

    Unknown2C[3] = 0xf;

    Unknown2C[5] = 0xf;

    Unknown2C[4] = 0xf;

    Unknown2C[6] = 0xf;

    Unknown2C[7] = 0xf;

    Unknown2C[8] = 0xf;

    Unknown2C[9] = 0xf;

    Unknown2C[10] = 0x11;

    Unknown2C[11] = 0x14;

    Unknown2C[12] = 0x14;

    Unknown2C[13] = 0x14;

    Unknown2C[14] = 0x14;

    Unknown2C[15] = 0xf;

    break;

  }

  for (int j = 0; j < 0x20; j++) {   // a class with no cap above 50 (-1) takes its cap below 50; a default 0xFF there becomes 0 first
    if (SkillCapsPost50[j] == -1) {
      if (SkillCapsPre50[j] == 0xff) {
        SkillCapsPre50[j] = 0;
      }
      SkillCapsPost50[j] = SkillCapsPre50[j];
    }
  }

  return;

}
