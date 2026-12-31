#include <string.h>  // strcat, strcpy (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names
// 0x0050845d EQPlayer_GetActorTag


extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314; -- own pick-any copy
extern "C" void __cdecl EQPlayer_TackOnNeuterChar(char *buf, unsigned short race);   // 0x0050839c
extern "C" void __cdecl EQPlayer_GetPCActorTag(char *buf, unsigned short raceId, unsigned char gender);   // 0x00509646

#include "EQPlayer.h"

void EQPlayer::GetActorTag(char *buffer)   // 0x0050845d
{
    if (Race == RACE_QEYNOS_CITIZEN && Gender == GENDER_NEUTER) {
        Gender = GENDER_MALE;
    }
    if (Race == 0xfc) {   // a race id without a client text (GetRaceDesc names none): stays a number
        strcpy(buffer, "MINIPOM200");  // 0x005c63c0; 0x00610198
        return;
    }
    if (Race == 0x8cd) {   // a race id without a client text (GetRaceDesc names none): stays a number
        strcpy(buffer, "PPOINT");  // 0x005c63c0; 0x00610190
        return;
    }
    if (Race == 0x8ce) {   // a race id without a client text (GetRaceDesc names none): stays a number
        strcpy(buffer, "PPOINT");  // 0x005c63c0; 0x00610190
        return;
    }
    if (Race == 0x8cf) {   // a race id without a client text (GetRaceDesc names none): stays a number
        strcpy(buffer, "PPOINT");  // 0x005c63c0; 0x00610190
        return;
    }
    if (Race == 0x8d0) {   // a race id without a client text (GetRaceDesc names none): stays a number
        strcpy(buffer, "PPOINT");  // 0x005c63c0; 0x00610190
        return;
    }
    if (Race == 0x8d1) {   // a race id without a client text (GetRaceDesc names none): stays a number
        strcpy(buffer, "PPOINT");  // 0x005c63c0; 0x00610190
        return;
    }
    switch (Race) {   // race ids; the cases without a client text (GetRaceDesc names none) stay numbers
    case RACE_BOAT: strcpy(buffer, "BOAT"); goto do_gender;  // 0x005c63c0; 0x00610188
    case RACE_SHIP:
        if (Gender == GENDER_MALE) strcpy(buffer, "SHIP");  // 0x005c63c0; 0x00610180
        else strcpy(buffer, "PRE");  // 0x005c63c0; 0x0061017c
        goto do_gender;
    case RACE_LAUNCH: strcpy(buffer, "LAUNCH"); goto do_gender;  // 0x005c63c0; 0x00610174
    case RACE_LAVA_DRAGON: strcpy(buffer, "DRA"); goto do_gender;  // 0x005c63c0; 0x00610170
    case RACE_GNOLL: strcpy(buffer, "GNN"); goto do_gender;  // 0x005c63c0; 0x0061016c
    case RACE_GOBLIN: strcpy(buffer, "GOB"); goto do_gender;  // 0x005c63c0; 0x00610168
    case RACE_BEAR: strcpy(buffer, "BEA"); goto do_gender;  // 0x005c63c0; 0x00610164
    case RACE_QEYNOS_CITIZEN: strcpy(buffer, "QC"); goto do_gender;  // 0x005c63c0; 0x006091a8
    case RACE_GIANT_SNAKE: strcpy(buffer, "SNA"); goto do_gender;  // 0x005c63c0; 0x00610160
    case RACE_SKELETON: strcpy(buffer, "SKE"); goto do_gender;  // 0x005c63c0; 0x00609108
    case RACE_MINOTAUR: strcpy(buffer, "MIN"); goto do_gender;  // 0x005c63c0; 0x00609104
    case RACE_FISH: strcpy(buffer, "FIS"); goto do_gender;  // 0x005c63c0; 0x0061015c
    case RACE_GELATINOUS_CUBE: strcpy(buffer, "CUB"); goto do_gender;  // 0x005c63c0; 0x00610158
    case RACE_WOLF: strcpy(buffer, "WO"); goto do_gender;  // 0x005c63c0; 0x006090b0
    case RACE_PIRANHA: strcpy(buffer, "PIR"); goto do_gender;  // 0x005c63c0; 0x00610154
    case RACE_ELEMENTAL: strcpy(buffer, "ELE"); goto do_gender;  // 0x005c63c0; 0x00610150
    case RACE_GIANT_BAT: strcpy(buffer, "BAT"); goto do_gender;  // 0x005c63c0; 0x0061014c
    case RACE_GIANT_RAT: strcpy(buffer, "RAT"); goto do_gender;  // 0x005c63c0; 0x00610148
    case RACE_AVIAK: strcpy(buffer, "AV"); goto do_gender;  // 0x005c63c0; 0x00610144
    case RACE_HIGHPASS_CITIZEN: strcpy(buffer, "HH"); goto do_gender;  // 0x005c63c0; 0x006091ac
    case RACE_ZOMBIE: strcpy(buffer, "ZO"); goto do_gender;  // 0x005c63c0; 0x00609190
    case RACE_GHOUL: strcpy(buffer, "GHU"); goto do_gender;  // 0x005c63c0; 0x006090f4
    case RACE_FROGLOK: strcpy(buffer, "FRO"); goto do_gender;  // 0x005c63c0; 0x00610140
    case RACE_EVIL_EYE: case RACE_GASBAG: strcpy(buffer, "BEH"); goto do_gender;  // 0x005c63c0; 0x0061013c
    case RACE_KERRA: strcpy(buffer, "CP"); goto do_gender;  // 0x005c63c0; 0x00610138
    case RACE_HUMAN_BEGGAR: strcpy(buffer, "BG"); goto do_gender;  // 0x005c63c0; 0x00610134
    case RACE_FROGLOK_GHOUL: strcpy(buffer, "FRG"); goto do_gender;  // 0x005c63c0; 0x006090f0
    case RACE_WERE_WOLF: strcpy(buffer, "WER"); goto do_gender;  // 0x005c63c0; 0x00610130
    case RACE_BROWNIE: strcpy(buffer, "BR"); goto do_gender;  // 0x005c63c0; 0x00609198
    case RACE_GIANT_CYCLOPS: strcpy(buffer, "GIA"); goto do_gender;  // 0x005c63c0; 0x0061012c
    case RACE_BEETLE: strcpy(buffer, "BET"); goto do_gender;  // 0x005c63c0; 0x006090a0
    case RACE_FAIRY: strcpy(buffer, "FA"); goto do_gender;  // 0x005c63c0; 0x00603ca8
    case RACE_WILL_O_WISP: strcpy(buffer, "WIL"); goto do_gender;  // 0x005c63c0; 0x00610128
    case RACE_TREANT: strcpy(buffer, "TRE"); goto do_gender;  // 0x005c63c0; 0x00610124
    case RACE_TENTACLE: strcpy(buffer, "TE"); goto do_gender;  // 0x005c63c0; 0x00610120
    case RACE_GIANT_SPIDER: strcpy(buffer, "SP"); goto do_gender;  // 0x005c63c0; 0x0061011c
    case RACE_PIXIE: strcpy(buffer, "PI"); goto do_gender;  // 0x005c63c0; 0x00610118
    case RACE_SHARK: strcpy(buffer, "SHA"); goto do_gender;  // 0x005c63c0; 0x00610114
    case RACE_FREEPORT_GUARDS: strcpy(buffer, "FP"); goto do_gender;  // 0x005c63c0; 0x006091a0
    case RACE_TIGER: strcpy(buffer, "TIG"); goto do_gender;  // 0x005c63c0; 0x006090e4
    case RACE_LION: strcpy(buffer, "LI"); goto do_gender;  // 0x005c63c0; 0x00610110
    case RACE_PUMA: strcpy(buffer, "PUM"); goto do_gender;  // 0x005c63c0; 0x006090e8
    case RACE_NERIAK_CITIZEN: strcpy(buffer, "NG"); goto do_gender;  // 0x005c63c0; 0x006091a4
    case RACE_ERUDITE_CITIZEN: strcpy(buffer, "EG"); goto do_gender;  // 0x005c63c0; 0x0060919c
    case RACE_BIXIE: strcpy(buffer, "BIX"); goto do_gender;  // 0x005c63c0; 0x0061010c
    case RACE_GOLEM: strcpy(buffer, "GO"); goto do_gender;  // 0x005c63c0; 0x00610108
    case RACE_ARMADILLO: strcpy(buffer, "ARM"); goto do_gender;  // 0x005c63c0; 0x006090c8
    case RACE_CLOCKWORK_GNOME: strcpy(buffer, "CL"); goto do_gender;  // 0x005c63c0; 0x00610104
    case RACE_DRAKE: strcpy(buffer, "DRK"); goto do_gender;  // 0x005c63c0; 0x00610100
    case RACE_FUNGUSMAN: strcpy(buffer, "FUN"); goto do_gender;  // 0x005c63c0; 0x006100fc
    case RACE_GRIFFIN: strcpy(buffer, "GRI"); goto do_gender;  // 0x005c63c0; 0x006090c4
    case RACE_ORC: strcpy(buffer, "ORC"); goto do_gender;  // 0x005c63c0; 0x006100f8
    case RACE_REANIMATED_HAND: strcpy(buffer, "REA"); goto do_gender;  // 0x005c63c0; 0x006100f4
    case RACE_RIVERVALE_CITIZEN: strcpy(buffer, "RI"); goto do_gender;  // 0x005c63c0; 0x006100f0
    case RACE_SCARECROW: strcpy(buffer, "SCA"); goto do_gender;  // 0x005c63c0; 0x006100ec
    case RACE_SKUNK: strcpy(buffer, "SKU"); goto do_gender;  // 0x005c63c0; 0x006090cc
    case RACE_SNAKE_ELEMENTAL: strcpy(buffer, "SNE"); goto do_gender;  // 0x005c63c0; 0x006090d4
    case RACE_SPECTRE: strcpy(buffer, "SPE"); goto do_gender;  // 0x005c63c0; 0x006100e8
    case RACE_SPHINX: strcpy(buffer, "SPH"); goto do_gender;  // 0x005c63c0; 0x006090c0
    case RACE_HALAS_CITIZEN: strcpy(buffer, "HL"); goto do_gender;  // 0x005c63c0; 0x00609194
    case RACE_ALLIGATOR: strcpy(buffer, "ALL"); goto do_gender;  // 0x005c63c0; 0x00600338
    case RACE_GARGOYLE: strcpy(buffer, "GA"); goto do_gender;  // 0x005c63c0; 0x006100e4
    case RACE_LIZARD_MAN: strcpy(buffer, "LIZ"); goto do_gender;  // 0x005c63c0; 0x006100e0
    case RACE_GROBB_CITIZEN: strcpy(buffer, "GR"); goto do_gender;  // 0x005c63c0; 0x006100dc
    case RACE_OGGOK_CITIZEN: strcpy(buffer, "OK"); goto do_gender;  // 0x005c63c0; 0x005fcecc
    case RACE_KALADIM_CITIZEN: strcpy(buffer, "KA"); goto do_gender;  // 0x005c63c0; 0x00609140
    case RACE_CAZIC_THULE: strcpy(buffer, "CAZ"); goto do_gender;  // 0x005c63c0; 0x006100d8
    case RACE_COCKATRICE: strcpy(buffer, "COC"); goto do_gender;  // 0x005c63c0; 0x006100d4
    case RACE_DAISY_MAN: strcpy(buffer, "DIA"); goto do_gender;  // 0x005c63c0; 0x006100d0
    case RACE_ELF_VAMPIRE: strcpy(buffer, "VS"); goto do_gender;  // 0x005c63c0; 0x006100cc
    case RACE_VAMPIRE: strcpy(buffer, "DV"); goto do_gender;  // 0x005c63c0; 0x006100c8
    case RACE_DENIZEN: strcpy(buffer, "DEN"); goto do_gender;  // 0x005c63c0; 0x006100c4
    case RACE_DERVISH: strcpy(buffer, "DER"); goto do_gender;  // 0x005c63c0; 0x006100c0
    case RACE_EFREETI: strcpy(buffer, "EFR"); goto do_gender;  // 0x005c63c0; 0x006100bc
    case RACE_FROGLOK_TADPOLE: strcpy(buffer, "FRT"); goto do_gender;  // 0x005c63c0; 0x006100b8
    case RACE_GORILLA: strcpy(buffer, "GOR"); goto do_gender;  // 0x005c63c0; 0x006100b4
    case RACE_KEDGE: strcpy(buffer, "KED"); goto do_gender;  // 0x005c63c0; 0x006100b0
    case RACE_LEECH: strcpy(buffer, "LEE"); goto do_gender;  // 0x005c63c0; 0x006100ac
    case RACE_MIMIC: strcpy(buffer, "MI"); goto do_gender;  // 0x005c63c0; 0x006100a8
    case RACE_SWORDFISH: strcpy(buffer, "SWO"); goto do_gender;  // 0x005c63c0; 0x006100a4
    case RACE_FELGUARD: strcpy(buffer, "FE"); goto do_gender;  // 0x005c63c0; 0x006100a0
    case RACE_MAMMOTH: strcpy(buffer, "MAM"); goto do_gender;  // 0x005c63c0; 0x0061009c
    case RACE_WASP: strcpy(buffer, "WAS"); goto do_gender;  // 0x005c63c0; 0x00610098
    case RACE_MERMAID: strcpy(buffer, "MER"); goto do_gender;  // 0x005c63c0; 0x00610094
    case RACE_HARPIE: strcpy(buffer, "HAR"); goto do_gender;  // 0x005c63c0; 0x00610090
    case RACE_FAYGUARD: strcpy(buffer, "GF"); goto do_gender;  // 0x005c63c0; 0x00609178
    case RACE_DRIXIE: strcpy(buffer, "DRI"); goto do_gender;  // 0x005c63c0; 0x0061008c
    case RACE_GHOST_SHIP: strcpy(buffer, "GSP"); goto do_gender;  // 0x005c63c0; 0x00610088
    case RACE_CLAM: strcpy(buffer, "CLA"); goto do_gender;  // 0x005c63c0; 0x00610084
    case RACE_SEA_HORSE: strcpy(buffer, "SEA"); goto do_gender;  // 0x005c63c0; 0x00610080
    case RACE_GHOST_DWARF: strcpy(buffer, "GD"); goto do_gender;  // 0x005c63c0; 0x0060913c
    case RACE_GHOST: strcpy(buffer, "GH"); goto do_gender;  // 0x005c63c0; 0x0061007c
    case RACE_KOBOLD: strcpy(buffer, "KOB"); goto do_gender;  // 0x005c63c0; 0x006090ac
    case RACE_ERUDITE_GHOST: strcpy(buffer, "GE"); goto do_gender;  // 0x005c63c0; 0x00609174
    case RACE_WOLF_ELEMENTAL: strcpy(buffer, "WOE"); goto do_gender;  // 0x005c63c0; 0x00610078
    case RACE_IMP: strcpy(buffer, "IMP"); goto do_gender;  // 0x005c63c0; 0x006090a8
    case RACE_GORGON: strcpy(buffer, "GRG"); goto do_gender;  // 0x005c63c0; 0x00610074
    case RACE_DRAGON_SKELETON: strcpy(buffer, "DRU"); goto do_gender;  // 0x005c63c0; 0x00610070
    case RACE_INNORUUK: strcpy(buffer, "INN"); goto do_gender;  // 0x005c63c0; 0x0061006c
    case RACE_CENTAUR: strcpy(buffer, "CE"); goto do_gender;  // 0x005c63c0; 0x00610068
    case RACE_UNICORN: strcpy(buffer, "UNI"); goto do_gender;  // 0x005c63c0; 0x00610064
    case RACE_PEGASUS: strcpy(buffer, "PEG"); goto do_gender;  // 0x005c63c0; 0x00610060
    case RACE_DJINN: strcpy(buffer, "DJI"); goto do_gender;  // 0x005c63c0; 0x0061005c
    case RACE_INVISIBLE_MAN: strcpy(buffer, "IV"); goto do_gender;  // 0x005c63c0; 0x00609184
    case RACE_EYE_OF_ZOMM: strcpy(buffer, "EYE"); goto do_gender;  // 0x005c63c0; 0x00610058
    case RACE_SCORPION: strcpy(buffer, "SCR"); goto do_gender;  // 0x005c63c0; 0x00610054
    case RACE_SARNAK: strcpy(buffer, "SRW"); goto do_gender;  // 0x005c63c0; 0x00610050
    case RACE_DRAGLOCK: strcpy(buffer, "DLK"); goto do_gender;  // 0x005c63c0; 0x0061004c
    case RACE_LYCANTHROPE: strcpy(buffer, "LYC"); goto do_gender;  // 0x005c63c0; 0x00610048
    case RACE_MOSQUITO: strcpy(buffer, "MOS"); goto do_gender;  // 0x005c63c0; 0x00610044
    case RACE_RHINO: strcpy(buffer, "RHI"); goto do_gender;  // 0x005c63c0; 0x00610040
    case RACE_XALGOZ: strcpy(buffer, "XAL"); goto do_gender;  // 0x005c63c0; 0x0061003c
    case RACE_KUNARK_GOBLIN: strcpy(buffer, "KGO"); goto do_gender;  // 0x005c63c0; 0x00610038
    case RACE_YETI: strcpy(buffer, "YET"); goto do_gender;  // 0x005c63c0; 0x00610034
    case RACE_BLOODGILLS: strcpy(buffer, "BGG"); goto do_gender;  // 0x005c63c0; 0x00609088
    case RACE_IKSAR_CITIZEN: strcpy(buffer, "IC"); goto do_gender;  // 0x005c63c0; 0x00610030
    case RACE_DEMI_LICH: strcpy(buffer, "DML"); goto do_gender;  // 0x005c63c0; 0x0061002c
    case RACE_FOREST_GIANT: strcpy(buffer, "FGI"); goto do_gender;  // 0x005c63c0; 0x00610028
    case RACE_TRAKENON: strcpy(buffer, "TRK"); goto do_gender;  // 0x005c63c0; 0x00610024
    case RACE_DOPPLEGANGER: strcpy(buffer, "VST"); goto do_gender;  // 0x005c63c0; 0x00610020
    case RACE_DRACNID: strcpy(buffer, "DR"); goto do_gender;  // 0x005c63c0; 0x00605324
    case RACE_SOLUSEK_RO: strcpy(buffer, "SOL"); goto do_gender;  // 0x005c63c0; 0x0061001c
    case RACE_TUNARE: strcpy(buffer, "TUN"); goto do_gender;  // 0x005c63c0; 0x00610018
    case RACE_RALLOS_ZEK: strcpy(buffer, "RAL"); goto do_gender;  // 0x005c63c0; 0x00610014
    case RACE_SABERTOOTH_CAT: strcpy(buffer, "STC"); goto do_gender;  // 0x005c63c0; 0x006090e0
    case RACE_BURYNAI: strcpy(buffer, "BRN"); goto do_gender;  // 0x005c63c0; 0x00610010
    case RACE_GOO: strcpy(buffer, "GOO"); goto do_gender;  // 0x005c63c0; 0x0061000c
    case RACE_SPECTRAL_SARNAK: strcpy(buffer, "SSN"); goto do_gender;  // 0x005c63c0; 0x00610008
    case RACE_SPECTRAL_IKSAR: strcpy(buffer, "SI"); goto do_gender;  // 0x005c63c0; 0x00610004
    case RACE_KUNARK_FISH: strcpy(buffer, "BAC"); goto do_gender;  // 0x005c63c0; 0x00610000
    case RACE_IKSAR_SCORPION: strcpy(buffer, "ISC"); goto do_gender;  // 0x005c63c0; 0x0060fffc
    case RACE_EROLLISI: strcpy(buffer, "ERO"); goto do_gender;  // 0x005c63c0; 0x006091dc
    case RACE_TRIBUNAL: strcpy(buffer, "TRI"); goto do_gender;  // 0x005c63c0; 0x00609110
    case RACE_BERTOXXULOUS: strcpy(buffer, "BER"); goto do_gender;  // 0x005c63c0; 0x0060fff8
    case RACE_BRISTLEBANE: strcpy(buffer, "BRI"); goto do_gender;  // 0x005c63c0; 0x006091cc
    case RACE_FAY_DRAKE: strcpy(buffer, "FDR"); goto do_gender;  // 0x005c63c0; 0x0060fff4
    case RACE_SARNAK_SKELETON: strcpy(buffer, "SSK"); goto do_gender;  // 0x005c63c0; 0x00609084
    case RACE_RATMAN: strcpy(buffer, "VR"); goto do_gender;  // 0x005c63c0; 0x0060fff0
    case RACE_WYVERN: strcpy(buffer, "WYV"); goto do_gender;  // 0x005c63c0; 0x0060ffec
    case RACE_WURM: strcpy(buffer, "WUR"); goto do_gender;  // 0x005c63c0; 0x0060907c
    case RACE_DEVOURER: strcpy(buffer, "DEV"); goto do_gender;  // 0x005c63c0; 0x0060ffe8
    case RACE_IKSAR_GOLEM: strcpy(buffer, "IKG"); goto do_gender;  // 0x005c63c0; 0x0060ffe4
    case RACE_IKSAR_SKELETON: strcpy(buffer, "IKS"); goto do_gender;  // 0x005c63c0; 0x005fede4
    case RACE_MAN_EATING_PLANT: strcpy(buffer, "MEP"); goto do_gender;  // 0x005c63c0; 0x0060ffe0
    case RACE_RAPTOR: strcpy(buffer, "RAP"); goto do_gender;  // 0x005c63c0; 0x0060ffdc
    case RACE_SARNAK_GOLEM: strcpy(buffer, "SGO"); goto do_gender;  // 0x005c63c0; 0x0060ffd8
    case RACE_WATER_DRAGON: strcpy(buffer, "SED"); goto do_gender;  // 0x005c63c0; 0x0060ffd4
    case RACE_IKSAR_HAND: strcpy(buffer, "IKH"); goto do_gender;  // 0x005c63c0; 0x00609080
    case RACE_SUCCULENT: strcpy(buffer, "SUC"); goto do_gender;  // 0x005c63c0; 0x0060ffd0
    case RACE_FLYING_MONKEY: strcpy(buffer, "FMO"); goto do_gender;  // 0x005c63c0; 0x006090bc
    case RACE_BRONTOTHERIUM: strcpy(buffer, "BTM"); goto do_gender;  // 0x005c63c0; 0x00609074
    case RACE_SNOW_DERVISH: strcpy(buffer, "SDE"); goto do_gender;  // 0x005c63c0; 0x00609070
    case RACE_DIRE_WOLF: strcpy(buffer, "DIW"); goto do_gender;  // 0x005c63c0; 0x0060ffcc
    case RACE_MANTICORE: strcpy(buffer, "MTC"); goto do_gender;  // 0x005c63c0; 0x006090dc
    case RACE_TOTEM: strcpy(buffer, "TOT"); goto do_gender;  // 0x005c63c0; 0x0060906c
    case RACE_COLD_SPECTRE: strcpy(buffer, "SPC"); goto do_gender;  // 0x005c63c0; 0x00609068
    case RACE_ENCHANTED_ARMOR: strcpy(buffer, "ENA"); goto do_gender;  // 0x005c63c0; 0x0060910c
    case RACE_SNOW_BUNNY: strcpy(buffer, "SBU"); goto do_gender;  // 0x005c63c0; 0x0060ffc8
    case RACE_WALRUS: strcpy(buffer, "WA"); goto do_gender;  // 0x005c63c0; 0x0060ffc4
    case RACE_ROCK_GEM_MEN: strcpy(buffer, "RGM"); goto do_gender;  // 0x005c63c0; 0x0060ffc0
    case RACE_YAK_MAN: strcpy(buffer, "YAK"); goto do_gender;  // 0x005c63c0; 0x006090fc
    case RACE_FAUN: strcpy(buffer, "FAN"); goto do_gender;  // 0x005c63c0; 0x006090f8
    case RACE_COLDAIN: strcpy(buffer, "CO"); goto do_gender;  // 0x005c63c0; 0x0060ffbc
    case RACE_VELIOUS_DRAGONS: strcpy(buffer, "DR2"); goto do_gender;  // 0x005c63c0; 0x006091c4
    case RACE_HAG: strcpy(buffer, "HAG"); goto do_gender;  // 0x005c63c0; 0x006091d4
    case RACE_HIPPOGRIFF: strcpy(buffer, "HIP"); goto do_gender;  // 0x005c63c0; 0x0060ffb8
    case RACE_SIREN: strcpy(buffer, "SIR"); goto do_gender;  // 0x005c63c0; 0x006091d8
    case RACE_FROST_GIANT: strcpy(buffer, "FSG"); goto do_gender;  // 0x005c63c0; 0x0060ffb4
    case RACE_STORM_GIANT: strcpy(buffer, "ST"); goto do_gender;  // 0x005c63c0; 0x0060ffb0
    case RACE_OTTERMEN: strcpy(buffer, "OTM"); goto do_gender;  // 0x005c63c0; 0x0060ffac
    case RACE_WALRUS_MAN: strcpy(buffer, "WLM"); goto do_gender;  // 0x005c63c0; 0x0060ffa8
    case RACE_CLOCKWORK_DRAGON: strcpy(buffer, "CCD"); goto do_gender;  // 0x005c63c0; 0x006091c0
    case RACE_ABHORENT: strcpy(buffer, "ABH"); goto do_gender;  // 0x005c63c0; 0x006091d0
    case RACE_SEA_TURTLE: strcpy(buffer, "STU"); goto do_gender;  // 0x005c63c0; 0x0060ffa4
    case RACE_BLACK_AND_WHITE_DRAGONS: strcpy(buffer, "BWD"); goto do_gender;  // 0x005c63c0; 0x006091bc
    case RACE_GHOST_DRAGON: strcpy(buffer, "GDR"); goto do_gender;  // 0x005c63c0; 0x00609078
    case RACE_RONNIE_TEST: strcpy(buffer, "RON"); goto do_gender;  // 0x005c63c0; 0x0060ffa0
    case RACE_PRISMATIC_DRAGON: strcpy(buffer, "PRI"); goto do_gender;  // 0x005c63c0; 0x00600ba4
    case RACE_SHIKNAR: strcpy(buffer, "SKN"); goto do_gender;  // 0x005c63c0; 0x0060ff9c
    case RACE_ROCKHOPPER: strcpy(buffer, "RHP"); goto do_gender;  // 0x005c63c0; 0x0060ff98
    case RACE_UNDERBULK: strcpy(buffer, "UNB"); goto do_gender;  // 0x005c63c0; 0x0060ff94
    case RACE_GRIMLING: strcpy(buffer, "GM"); goto do_gender;  // 0x005c63c0; 0x005fe5b8
    case RACE_VACUUM_WORM: strcpy(buffer, "VAC"); goto do_gender;  // 0x005c63c0; 0x0060ff90
    case RACE_EVAN_TEST: strcpy(buffer, "ECS"); goto do_gender;  // 0x005c63c0; 0x0060ff8c
    case RACE_KAHLI_SHAH: strcpy(buffer, "KHA"); goto do_gender;  // 0x005c63c0; 0x0060ff88
    case RACE_OWLBEAR: strcpy(buffer, "OWB"); goto do_gender;  // 0x005c63c0; 0x0060ff84
    case RACE_RHINO_BEETLE: strcpy(buffer, "RNB"); goto do_gender;  // 0x005c63c0; 0x0060ff80
    case RACE_VAMPYRE: strcpy(buffer, "VP"); goto do_gender;  // 0x005c63c0; 0x0060ff7c
    case RACE_EARTH_ELEMENTAL: strcpy(buffer, "EEL"); goto do_gender;  // 0x005c63c0; 0x0060ff78
    case RACE_AIR_ELEMENTAL: strcpy(buffer, "AEL"); goto do_gender;  // 0x005c63c0; 0x0060ff74
    case RACE_WATER_ELEMENTAL: strcpy(buffer, "WEL"); goto do_gender;  // 0x005c63c0; 0x0060903c
    case RACE_FIRE_ELEMENTAL: strcpy(buffer, "FEL"); goto do_gender;  // 0x005c63c0; 0x00609038
    case RACE_WETFANG_MINNOW: strcpy(buffer, "WET"); goto do_gender;  // 0x005c63c0; 0x0060ff70
    case RACE_THOUGHT_HORROR: strcpy(buffer, "THO"); goto do_gender;  // 0x005c63c0; 0x0060ff6c
    case RACE_TEGI: strcpy(buffer, "TEG"); goto do_gender;  // 0x005c63c0; 0x0060ff68
    case RACE_HORSE: strcpy(buffer, "HS"); goto do_gender;  // 0x005c63c0; 0x0060ff64
    case RACE_SHISSAR: strcpy(buffer, "SH"); goto do_gender;  // 0x005c63c0; 0x0060ff60
    case RACE_FUNGAL_FIEND: strcpy(buffer, "FUG"); goto do_gender;  // 0x005c63c0; 0x0060ff5c
    case RACE_VAMPIRE_VOLATALIS: strcpy(buffer, "VOL"); goto do_gender;  // 0x005c63c0; 0x0060ff58
    case RACE_STONEGRABBER: strcpy(buffer, "SGR"); goto do_gender;  // 0x005c63c0; 0x0060ff54
    case RACE_SCARLET_CHEETAH: strcpy(buffer, "SCH"); goto do_gender;  // 0x005c63c0; 0x0060ff50
    case RACE_ZELNIAK: strcpy(buffer, "ZEL"); goto do_gender;  // 0x005c63c0; 0x0060ff4c
    case RACE_LIGHTCRAWLER: strcpy(buffer, "LCR"); goto do_gender;  // 0x005c63c0; 0x0060ff48
    case RACE_SHADE: strcpy(buffer, "SD"); goto do_gender;  // 0x005c63c0; 0x0060ff44
    case RACE_SUNFLOWER: strcpy(buffer, "SNN"); goto do_gender;  // 0x005c63c0; 0x0060ff40
    case RACE_SUN_REVENANT: strcpy(buffer, "SRV"); goto do_gender;  // 0x005c63c0; 0x0060ff3c
    case RACE_SHRIEKER: strcpy(buffer, "SHR"); goto do_gender;  // 0x005c63c0; 0x0060ff38
    case RACE_GALORIAN: strcpy(buffer, "GAL"); goto do_gender;  // 0x005c63c0; 0x0060ff34
    case RACE_NETHERBIAN: strcpy(buffer, "NET"); goto do_gender;  // 0x005c63c0; 0x0060ff30
    case RACE_AKHEVA: strcpy(buffer, "AK"); goto do_gender;  // 0x005c63c0; 0x0060ff2c
    case RACE_SPIRE_SPIRIT: strcpy(buffer, "SPR"); goto do_gender;  // 0x005c63c0; 0x0060ff28
    case RACE_SONIC_WOLF: strcpy(buffer, "SOW"); goto do_gender;  // 0x005c63c0; 0x0060ff24
    case RACE_GROUND_SHAKER: strcpy(buffer, "GS"); goto do_gender;  // 0x005c63c0; 0x0060ff20
    case RACE_TELEPORT_MAN: strcpy(buffer, "TP"); goto do_gender;  // 0x005c63c0; 0x0060ff1c
    case RACE_VAH_SHIR_SKELETON: strcpy(buffer, "KES"); goto do_gender;  // 0x005c63c0; 0x00609030
    case RACE_MUTANT_HUMANOID: strcpy(buffer, "MUH"); goto do_gender;  // 0x005c63c0; 0x0060ff18
    case RACE_SERU: strcpy(buffer, "SER"); goto do_gender;  // 0x005c63c0; 0x0060ff14
    case RACE_RECUSO: strcpy(buffer, "RE"); goto do_gender;  // 0x005c63c0; 0x0060ff10
    case RACE_VAH_SHIR_KING: strcpy(buffer, "VSK"); goto do_gender;  // 0x005c63c0; 0x00609028
    case RACE_VAH_SHIR_GUARD: strcpy(buffer, "VSG"); goto do_gender;  // 0x005c63c0; 0x0060902c
    case RACE_LUJEIN: strcpy(buffer, "LUJ"); goto do_gender;  // 0x005c63c0; 0x0060ff0c
    case RACE_NAIAD: strcpy(buffer, "NYD"); goto do_gender;  // 0x005c63c0; 0x00609024
    case RACE_NYMPH: strcpy(buffer, "NYM"); goto do_gender;  // 0x005c63c0; 0x0060ff08
    case RACE_ENT: strcpy(buffer, "TRN"); goto do_gender;  // 0x005c63c0; 0x0060ff04
    case 0xf5: strcpy(buffer, "WRF"); goto do_gender;  // 0x005c63c0; 0x0060ff00
    case 0xf6: strcpy(buffer, "TMR"); goto do_gender;  // 0x005c63c0; 0x0060fefc
    case 0xf7: strcpy(buffer, "SRO"); goto do_gender;  // 0x005c63c0; 0x0060fef8
    case 0xf8: strcpy(buffer, "CLG"); goto do_gender;  // 0x005c63c0; 0x0060fef4
    case 0xf9: strcpy(buffer, "CLB"); goto do_gender;  // 0x005c63c0; 0x0060fef0
    case 0xfa: strcpy(buffer, "SKB"); goto do_gender;  // 0x005c63c0; 0x0060feec
    case 0xfb: strcpy(buffer, "GOJ"); goto do_gender;  // 0x005c63c0; 0x0060fee8
    case 0xfd: strcpy(buffer, "DSB"); goto do_gender;  // 0x005c63c0; 0x0060fee4
    case 0xfe: strcpy(buffer, "SRG"); goto do_gender;  // 0x005c63c0; 0x0060fee0
    case 0xff: strcpy(buffer, "BTX"); goto do_gender;  // 0x005c63c0; 0x0060fedc
    case 0x100: strcpy(buffer, "TBU"); goto do_gender;  // 0x005c63c0; 0x0060fed8
    case 0x101: strcpy(buffer, "TRT"); goto do_gender;  // 0x005c63c0; 0x0060fed4
    case 0x102: strcpy(buffer, "VEG"); goto do_gender;  // 0x005c63c0; 0x0060fed0
    case 0x103: strcpy(buffer, "CRO"); goto do_gender;  // 0x005c63c0; 0x0060fecc
    case 0x104: strcpy(buffer, "NBT"); goto do_gender;  // 0x005c63c0; 0x0060fec8
    case 0x105: strcpy(buffer, "SLG"); goto do_gender;  // 0x005c63c0; 0x0060fec4
    case 0x106: strcpy(buffer, "TRQ"); goto do_gender;  // 0x005c63c0; 0x0060fec0
    case 0x107: strcpy(buffer, "TIN"); goto do_gender;  // 0x005c63c0; 0x0060febc
    case 0x108: strcpy(buffer, "NMW"); goto do_gender;  // 0x005c63c0; 0x0060feb8
    case 0x109: strcpy(buffer, "MAL"); goto do_gender;  // 0x005c63c0; 0x0060feb4
    case 0x10a: strcpy(buffer, "KOP"); goto do_gender;  // 0x005c63c0; 0x0060feb0
    case 0x10b: strcpy(buffer, "LEP"); goto do_gender;  // 0x005c63c0; 0x0060feac
    case 0x10c: strcpy(buffer, "BUB"); goto do_gender;  // 0x005c63c0; 0x0060fea8
    case 0x10d: strcpy(buffer, "BUU"); goto do_gender;  // 0x005c63c0; 0x0060fea4
    case 0x10e: strcpy(buffer, "PUS"); goto do_gender;  // 0x005c63c0; 0x0060fea0
    case 0x10f: strcpy(buffer, "WMP"); goto do_gender;  // 0x005c63c0; 0x0060fe9c
    case 0x110: strcpy(buffer, "STR"); goto do_gender;  // 0x005c63c0; 0x00600c44
    case 0x111: strcpy(buffer, "JUB"); goto do_gender;  // 0x005c63c0; 0x0060fe98
    case 0x112: strcpy(buffer, "BRC"); goto do_gender;  // 0x005c63c0; 0x0060fe94
    case 0x113: strcpy(buffer, "GLC"); goto do_gender;  // 0x005c63c0; 0x0060fe90
    case 0x114: strcpy(buffer, "CWB"); goto do_gender;  // 0x005c63c0; 0x0060fe8c
    case 0x115: strcpy(buffer, "NMG"); goto do_gender;  // 0x005c63c0; 0x0060fe88
    case 0x116: strcpy(buffer, "KAR"); goto do_gender;  // 0x005c63c0; 0x0060fe84
    case 0x117: strcpy(buffer, "BRV"); goto do_gender;  // 0x005c63c0; 0x0060fe80
    case 0x118: strcpy(buffer, "GGL"); goto do_gender;  // 0x005c63c0; 0x0060fe7c
    case 0x119: strcpy(buffer, "MOI"); goto do_gender;  // 0x005c63c0; 0x0060fe78
    case 0x11a: strcpy(buffer, "HSS"); goto do_gender;  // 0x005c63c0; 0x0060fe74
    case 0x11b: strcpy(buffer, "SAR"); goto do_gender;  // 0x005c63c0; 0x0060fe70
    case 0x11c: strcpy(buffer, "FEN"); goto do_gender;  // 0x005c63c0; 0x0060fe6c
    case 0x11d: strcpy(buffer, "TRW"); goto do_gender;  // 0x005c63c0; 0x0060fe68
    case 0x11e: strcpy(buffer, "NPT"); goto do_gender;  // 0x005c63c0; 0x0060fe64
    case 0x11f: strcpy(buffer, "NMH"); goto do_gender;  // 0x005c63c0; 0x0060fe60
    case 0x120: strcpy(buffer, "RAZ"); goto do_gender;  // 0x005c63c0; 0x0060fe5c
    case 0x122: strcpy(buffer, "TAZ"); goto do_gender;  // 0x005c63c0; 0x0060fe58
    case 0x121: strcpy(buffer, "VAZ"); goto do_gender;  // 0x005c63c0; 0x0060fe54
    case 0x123: strcpy(buffer, "AMP"); goto do_gender;  // 0x005c63c0; 0x0060fe50
    case 0x124: strcpy(buffer, "EMP"); goto do_gender;  // 0x005c63c0; 0x0060fe4c
    case 0x125: strcpy(buffer, "FMP"); goto do_gender;  // 0x005c63c0; 0x0060fe48
    case 0x126: strcpy(buffer, "NMP"); goto do_gender;  // 0x005c63c0; 0x0060fe44
    case 0x127: strcpy(buffer, "ZEB"); goto do_gender;  // 0x005c63c0; 0x0060fe40
    case 0x128: strcpy(buffer, "MAR"); goto do_gender;  // 0x005c63c0; 0x0060fe3c
    case 0x129: strcpy(buffer, "UDK"); goto do_gender;  // 0x005c63c0; 0x0060fe38
    case 0x12a: strcpy(buffer, "RTH"); goto do_gender;  // 0x005c63c0; 0x0060fe34
    case 0x12b: strcpy(buffer, "XEG"); goto do_gender;  // 0x005c63c0; 0x0060fe30
    case 0x12c: strcpy(buffer, "GTD"); goto do_gender;  // 0x005c63c0; 0x0060fe2c
    case 0x12d: strcpy(buffer, "ONT"); goto do_gender;  // 0x005c63c0; 0x0060fe28
    case 0x12e: strcpy(buffer, "CRB"); goto do_gender;  // 0x005c63c0; 0x0060fe24
    case 0x12f: strcpy(buffer, "PHX"); goto do_gender;  // 0x005c63c0; 0x0060fe20
    case 0x130: strcpy(buffer, "TMT"); goto do_gender;  // 0x005c63c0; 0x0060fe1c
    case 0x131: strcpy(buffer, "PBR"); goto do_gender;  // 0x005c63c0; 0x0060fe18
    case 0x132: strcpy(buffer, "STA"); goto do_gender;  // 0x005c63c0; 0x00600c40
    case 0x133: strcpy(buffer, "SSA"); goto do_gender;  // 0x005c63c0; 0x0060fe14
    case 0x134: strcpy(buffer, "SKR"); goto do_gender;  // 0x005c63c0; 0x0060fe10
    case 0x135: strcpy(buffer, "SVO"); goto do_gender;  // 0x005c63c0; 0x0060fe0c
    case 0x136: strcpy(buffer, "SMA"); goto do_gender;  // 0x005c63c0; 0x0060fe08
    case 0x137: strcpy(buffer, "STF"); goto do_gender;  // 0x005c63c0; 0x0060fe04
    case 0x138: strcpy(buffer, "SCE"); goto do_gender;  // 0x005c63c0; 0x0060fe00
    case 0x139: strcpy(buffer, "WRW"); goto do_gender;  // 0x005c63c0; 0x0060fdfc
    case 0x13a: strcpy(buffer, "WRU"); goto do_gender;  // 0x005c63c0; 0x0060fdf8
    case 0x13b: strcpy(buffer, "KRK"); goto do_gender;  // 0x005c63c0; 0x0060fdf4
    case 0x13c: strcpy(buffer, "PAF"); goto do_gender;  // 0x005c63c0; 0x0060fdf0
    case 0x13d: strcpy(buffer, "QZT"); goto do_gender;  // 0x005c63c0; 0x0060fdec
    case 0x13e: strcpy(buffer, "VAL"); goto do_gender;  // 0x005c63c0; 0x0060fde8
    case 0x13f: strcpy(buffer, "WRB"); goto do_gender;  // 0x005c63c0; 0x0060fde4
    case 0x140: strcpy(buffer, "EFE"); goto do_gender;  // 0x005c63c0; 0x0060fde0
    case 0x141: strcpy(buffer, "WBU"); goto do_gender;  // 0x005c63c0; 0x0060fddc
    case 0x144: strcpy(buffer, "UDF"); goto do_gender;  // 0x005c63c0; 0x0060fdd8
    case 0x142: strcpy(buffer, "BKN"); goto do_gender;  // 0x005c63c0; 0x0060fdd4
    case 0x143: strcpy(buffer, "AAM"); goto do_gender;  // 0x005c63c0; 0x0060fdd0
    case 0x145: strcpy(buffer, "RZM"); goto do_gender;  // 0x005c63c0; 0x0060fdcc
    case 0x146: strcpy(buffer, "SPD"); goto do_gender;  // 0x005c63c0; 0x0060fdc8
    case 0x147: strcpy(buffer, "SPL"); goto do_gender;  // 0x005c63c0; 0x00609020
    case 0x148: strcpy(buffer, "ZBC"); goto do_gender;  // 0x005c63c0; 0x0060fdc4
    case 0x149: strcpy(buffer, "BTP"); goto do_gender;  // 0x005c63c0; 0x0060fdc0
    case 0x14a: strcpy(buffer, "FR"); goto do_gender;  // 0x005c63c0; 0x0060fdbc
    default:
        goto do_default;
    }
do_gender:
    switch (Gender) {
    case GENDER_MALE:
        if (Race != RACE_SHIP) strcat(buffer, "M");  // 0x005c63d0; 0x0060cc24
        break;
    case GENDER_FEMALE:
        strcat(buffer, "F");  // 0x005c63d0; 0x0060cc20
        break;
    case GENDER_NEUTER:
        EQPlayer_TackOnNeuterChar(buffer, Race);   // 0x0050839c
        break;
    default:
        EQTRACE("csex = %d\n", (int)Gender);   // 0x00402314; 0x0060fdb0
        strcat(buffer, "M");  // 0x005c63d0; 0x0060cc24
        break;
    }
    return;
do_default:
    EQPlayer_GetPCActorTag(buffer, Race, Gender);   // 0x00509646
}
