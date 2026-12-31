// EQ_Character.h -- shared class header.
// Not polymorphic (Mac: no vtable). Size 0xEC4 (ctor 0x004b8d32 memsets 0xEC4). Member names: a definer's own
// real name, else the callgraph's class-qualified label, else g_0xADDR; signatures: the definitions'. The 23
// functions once written as free __stdcall are ordinary members (callers load ECX; they ignore this). Field names:
// Zeal GAMECHARINFO names where our code agrees, else names our own byte-identical code proves (the evidence is in each comment);
// UnknownXXXX where no functions here proves a name. Types are the definers' (the bytes proved them), not Zeal's.
#ifndef EQ_CHARACTER_H
#define EQ_CHARACTER_H

struct Entity; class EQPlayer; class EQ_PC; class EQ_Equipment; struct Action_Struct; class EQ_Spell;

// Class ids (EQ_Character::Class, EQPlayer's class byte). Names: Zeal's ClassTypes, the same as the Server's Class:: list; our
// GetClassDesc 0x004bbe66 maps each id to the string id noted. #define, not enum: an enum here changes declaration-sensitive files.
#define CLASS_WARRIOR       1     // string 0x5de
#define CLASS_CLERIC        2     // string 0x5e2
#define CLASS_PALADIN       3     // string 0x5e6
#define CLASS_RANGER        4     // string 0x5ee
#define CLASS_SHADOWKNIGHT  5     // string 0x5ea
#define CLASS_DRUID         6     // string 0x5f2
#define CLASS_MONK          7     // string 0x5f6
#define CLASS_BARD          8     // string 0x5fa
#define CLASS_ROGUE         9     // string 0x5fe
#define CLASS_SHAMAN        10    // string 0x602
#define CLASS_NECROMANCER   11    // string 0x606
#define CLASS_WIZARD        12    // string 0x60a
#define CLASS_MAGICIAN      13    // string 0x60e
#define CLASS_ENCHANTER     14    // string 0x612
#define CLASS_BEASTLORD     15    // string 0x616
#define CLASS_BANKER            16    // string 0x5ce
#define CLASS_WARRIOR_GM        17    // string 0x5cf
#define CLASS_CLERIC_GM         18    // string 0x5d0
#define CLASS_PALADIN_GM        19    // string 0x5d1
#define CLASS_RANGER_GM         20    // string 0x5d3
#define CLASS_SHADOWKNIGHT_GM   21    // string 0x5d2
#define CLASS_DRUID_GM          22    // string 0x5d4
#define CLASS_MONK_GM           23    // string 0x5d5
#define CLASS_BARD_GM           24    // string 0x5d6
#define CLASS_ROGUE_GM          25    // string 0x5d7
#define CLASS_SHAMAN_GM         26    // string 0x5d8
#define CLASS_NECROMANCER_GM    27    // string 0x5d9
#define CLASS_WIZARD_GM         28    // string 0x5da
#define CLASS_MAGICIAN_GM       29    // string 0x5db
#define CLASS_ENCHANTER_GM      30    // string 0x5dc
#define CLASS_BEASTLORD_GM      31    // string 0x5dd
#define CLASS_MERCHANT          32    // string 0x5cd
#define CLASS_UNKNOWN       0     // GetClassDesc's default text 0x5cc (MMOBUGS's name for 0)

// Skill ids (EQ_Character::Skills[] index, the skill arguments of HasSkill / CheckSkillImprove ...). Names: the client's own
// skill names (eqstr_en.txt), from the string id SkillManager::SkillManager 0x004d0e88 gives each skill (nName).
#define SKILL_1H_BLUNT                 0     // string 13855
#define SKILL_1H_SLASHING              1     // string 13856
#define SKILL_2H_BLUNT                 2     // string 13857
#define SKILL_2H_SLASHING              3     // string 13858
#define SKILL_ABJURATION               4     // string 13859
#define SKILL_ALTERATION               5     // string 13861
#define SKILL_APPLY_POISON             6     // string 13862
#define SKILL_ARCHERY                  7     // string 13863
#define SKILL_BACKSTAB                 8     // string 13864
#define SKILL_BIND_WOUND               9     // string 13866
#define SKILL_BASH                     10    // string 13867
#define SKILL_BLOCK                    11    // string 13871
#define SKILL_BRASS_INSTRUMENTS        12    // string 13872
#define SKILL_CHANNELING               13    // string 13874
#define SKILL_CONJURATION              14    // string 13875
#define SKILL_DEFENSE                  15    // string 13876
#define SKILL_DISARM                   16    // string 13877
#define SKILL_DISARM_TRAPS             17    // string 13878
#define SKILL_DIVINATION               18    // string 13879
#define SKILL_DODGE                    19    // string 13880
#define SKILL_DOUBLE_ATTACK            20    // string 13881
#define SKILL_DRAGON_PUNCH             21    // string 13882
#define SKILL_DUAL_WIELD               22    // string 13883
#define SKILL_EAGLE_STRIKE             23    // string 13884
#define SKILL_EVOCATION                24    // string 13885
#define SKILL_FEIGN_DEATH              25    // string 13886
#define SKILL_FLYING_KICK              26    // string 13888
#define SKILL_FORAGE                   27    // string 13889
#define SKILL_HAND_TO_HAND             28    // string 13890
#define SKILL_HIDE                     29    // string 13891
#define SKILL_KICK                     30    // string 13893
#define SKILL_MEDITATE                 31    // string 13894
#define SKILL_MEND                     32    // string 13895
#define SKILL_OFFENSE                  33    // string 13896
#define SKILL_PARRY                    34    // string 13897
#define SKILL_PICK_LOCK                35    // string 13899
#define SKILL_PIERCING                 36    // string 13900
#define SKILL_RIPOSTE                  37    // string 13903
#define SKILL_ROUND_KICK               38    // string 13904
#define SKILL_SAFE_FALL                39    // string 13905
#define SKILL_SENSE_HEADING            40    // string 13906
#define SKILL_SINGING                  41    // string 13908
#define SKILL_SNEAK                    42    // string 13909
#define SKILL_SPECIALIZE_ABJURE        43    // string 13910
#define SKILL_SPECIALIZE_ALTERATION    44    // string 13911
#define SKILL_SPECIALIZE_CONJURATION   45    // string 13912
#define SKILL_SPECIALIZE_DIVINATION    46    // string 13913
#define SKILL_SPECIALIZE_EVOCATION     47    // string 13914
#define SKILL_PICK_POCKETS             48    // string 13915
#define SKILL_STRINGED_INSTRUMENTS     49    // string 13916
#define SKILL_SWIMMING                 50    // string 13917
#define SKILL_THROWING                 51    // string 13919
#define SKILL_TIGER_CLAW               52    // string 13920
#define SKILL_TRACKING                 53    // string 13921
#define SKILL_WIND_INSTRUMENTS         54    // string 13923
#define SKILL_FISHING                  55    // string 13854
#define SKILL_MAKE_POISON              56    // string 13853
#define SKILL_TINKERING                57    // string 13852
#define SKILL_RESEARCH                 58    // string 13851
#define SKILL_ALCHEMY                  59    // string 13850
#define SKILL_BAKING                   60    // string 13865
#define SKILL_TAILORING                61    // string 13918
#define SKILL_SENSE_TRAPS              62    // string 13907
#define SKILL_BLACKSMITHING            63    // string 13870
#define SKILL_FLETCHING                64    // string 13887
#define SKILL_BREWING                  65    // string 13873
#define SKILL_ALCOHOL_TOLERANCE        66    // string 13860
#define SKILL_BEGGING                  67    // string 13868
#define SKILL_JEWELRY_MAKING           68    // string 13892
#define SKILL_POTTERY                  69    // string 13901
#define SKILL_PERCUSSION_INSTRUMENTS   70    // string 13898
#define SKILL_INTIMIDATION             71    // string 13922
#define SKILL_BERSERKING               72    // string 13869
#define SKILL_TAUNT                    73    // string 13902

// Race ids (EQ_Character::Race, EQPlayer::Race). Names: the client's own race texts (eqstr_en.txt), from the string id
// CEverQuest::GetRaceDesc 0x0052db3a gives each race. Ids it does not name stay numbers.
#define RACE_HUMAN                     1     // string 1470
#define RACE_BARBARIAN                 2     // string 1471
#define RACE_ERUDITE                   3     // string 1472
#define RACE_WOOD_ELF                  4     // string 1473
#define RACE_HIGH_ELF                  5     // string 1474
#define RACE_DARK_ELF                  6     // string 1475
#define RACE_HALF_ELF                  7     // string 1476
#define RACE_DWARF                     8     // string 1477
#define RACE_TROLL                     9     // string 1478
#define RACE_OGRE                      10    // string 1479
#define RACE_HALFLING                  11    // string 1480
#define RACE_GNOME                     12    // string 1481
#define RACE_AVIAK                     13    // string 2469
#define RACE_WERE_WOLF                 14    // string 2523
#define RACE_BROWNIE                   15    // string 2471
#define RACE_CENTAUR                   16    // string 2472
#define RACE_GOLEM                     17    // string 2473
#define RACE_GIANT_CYCLOPS             18    // string 2474
#define RACE_TRAKENON                  19    // string 2475
#define RACE_DOPPLEGANGER              20    // string 2476
#define RACE_EVIL_EYE                  21    // string 2477
#define RACE_BEETLE                    22    // string 2478
#define RACE_KERRA                     23    // string 2479
#define RACE_FISH                      24    // string 2480
#define RACE_FAIRY                     25    // string 2481
#define RACE_FROGLOK                   26    // string 2482
#define RACE_FROGLOK_GHOUL             27    // string 2483
#define RACE_FUNGUSMAN                 28    // string 2484
#define RACE_GARGOYLE                  29    // string 2485
#define RACE_GASBAG                    30    // string 2486
#define RACE_GELATINOUS_CUBE           31    // string 2487
#define RACE_GHOST                     32    // string 2488
#define RACE_GHOUL                     33    // string 2489
#define RACE_GIANT_BAT                 34    // string 2490
#define RACE_GIANT_EEL                 35    // string 2491
#define RACE_GIANT_RAT                 36    // string 2492
#define RACE_GIANT_SNAKE               37    // string 2493
#define RACE_GIANT_SPIDER              38    // string 2494
#define RACE_GNOLL                     39    // string 2495
#define RACE_GOBLIN                    40    // string 2496
#define RACE_GORILLA                   41    // string 2497
#define RACE_WOLF                      42    // string 2498
#define RACE_BEAR                      43    // string 2499
#define RACE_FREEPORT_GUARDS           44    // string 2500
#define RACE_DEMI_LICH                 45    // string 2501
#define RACE_IMP                       46    // string 2502
#define RACE_GRIFFIN                   47    // string 2503
#define RACE_KOBOLD                    48    // string 2504
#define RACE_LAVA_DRAGON               49    // string 2505
#define RACE_LION                      50    // string 2506
#define RACE_LIZARD_MAN                51    // string 2507
#define RACE_MIMIC                     52    // string 2508
#define RACE_MINOTAUR                  53    // string 2509
#define RACE_ORC                       54    // string 2510
#define RACE_HUMAN_BEGGAR              55    // string 2511
#define RACE_PIXIE                     56    // string 2512
#define RACE_DRACNID                   57    // string 2513
#define RACE_SOLUSEK_RO                58    // string 2514
#define RACE_BLOODGILLS                59    // string 2515
#define RACE_SKELETON                  60    // string 2516
#define RACE_SHARK                     61    // string 2517
#define RACE_TUNARE                    62    // string 2518
#define RACE_TIGER                     63    // string 2519
#define RACE_TREANT                    64    // string 2520
#define RACE_VAMPIRE                   65    // string 2521
#define RACE_RALLOS_ZEK                66    // string 2522
#define RACE_HIGHPASS_CITIZEN          67    // string 2470
#define RACE_TENTACLE                  68    // string 2524
#define RACE_WILL_O_WISP               69    // string 2525
#define RACE_ZOMBIE                    70    // string 2526
#define RACE_QEYNOS_CITIZEN            71    // string 2527
#define RACE_SHIP                      72    // string 2528
#define RACE_LAUNCH                    73    // string 2529
#define RACE_PIRANHA                   74    // string 2530
#define RACE_ELEMENTAL                 75    // string 2531
#define RACE_PUMA                      76    // string 2533
#define RACE_NERIAK_CITIZEN            77    // string 2534
#define RACE_ERUDITE_CITIZEN           78    // string 2535
#define RACE_BIXIE                     79    // string 2536
#define RACE_REANIMATED_HAND           80    // string 2537
#define RACE_RIVERVALE_CITIZEN         81    // string 2538
#define RACE_SCARECROW                 82    // string 2539
#define RACE_SKUNK                     83    // string 2540
#define RACE_SNAKE_ELEMENTAL           84    // string 2541
#define RACE_SPECTRE                   85    // string 2542
#define RACE_SPHINX                    86    // string 2543
#define RACE_ARMADILLO                 87    // string 2544
#define RACE_CLOCKWORK_GNOME           88    // string 2545
#define RACE_DRAKE                     89    // string 2546
#define RACE_HALAS_CITIZEN             90    // string 2547
#define RACE_ALLIGATOR                 91    // string 2548
#define RACE_GROBB_CITIZEN             92    // string 2549
#define RACE_OGGOK_CITIZEN             93    // string 2550
#define RACE_KALADIM_CITIZEN           94    // string 2551
#define RACE_CAZIC_THULE               95    // string 2552
#define RACE_COCKATRICE                96    // string 2553
#define RACE_DAISY_MAN                 97    // string 2554
#define RACE_ELF_VAMPIRE               98    // string 2555
#define RACE_DENIZEN                   99    // string 2556
#define RACE_DERVISH                   100   // string 2557
#define RACE_EFREETI                   101   // string 2558
#define RACE_FROGLOK_TADPOLE           102   // string 2559
#define RACE_KEDGE                     103   // string 2560
#define RACE_LEECH                     104   // string 2561
#define RACE_SWORDFISH                 105   // string 2562
#define RACE_FELGUARD                  106   // string 2563
#define RACE_MAMMOTH                   107   // string 2564
#define RACE_EYE_OF_ZOMM               108   // string 2565
#define RACE_WASP                      109   // string 2566
#define RACE_MERMAID                   110   // string 2567
#define RACE_HARPIE                    111   // string 2568
#define RACE_FAYGUARD                  112   // string 2569
#define RACE_DRIXIE                    113   // string 2570
#define RACE_GHOST_SHIP                114   // string 2571
#define RACE_CLAM                      115   // string 2572
#define RACE_SEA_HORSE                 116   // string 2573
#define RACE_GHOST_DWARF               117   // string 2574
#define RACE_ERUDITE_GHOST             118   // string 2575
#define RACE_SABERTOOTH_CAT            119   // string 2576
#define RACE_WOLF_ELEMENTAL            120   // string 2577
#define RACE_GORGON                    121   // string 2578
#define RACE_DRAGON_SKELETON           122   // string 2579
#define RACE_INNORUUK                  123   // string 2580
#define RACE_UNICORN                   124   // string 2581
#define RACE_PEGASUS                   125   // string 2582
#define RACE_DJINN                     126   // string 2583
#define RACE_INVISIBLE_MAN             127   // string 2584
#define RACE_IKSAR                     128   // string 1482
#define RACE_SCORPION                  129   // string 2586
#define RACE_VAH_SHIR                  130   // string 1483
#define RACE_SARNAK                    131   // string 2587
#define RACE_DRAGLOCK                  132   // string 2588
#define RACE_LYCANTHROPE               133   // string 2589
#define RACE_MOSQUITO                  134   // string 2590
#define RACE_RHINO                     135   // string 2591
#define RACE_XALGOZ                    136   // string 2592
#define RACE_KUNARK_GOBLIN             137   // string 2593
#define RACE_YETI                      138   // string 2594
#define RACE_IKSAR_CITIZEN             139   // string 2595
#define RACE_FOREST_GIANT              140   // string 2596
#define RACE_BOAT                      141   // string 2532
#define RACE_BURYNAI                   144   // string 2597
#define RACE_GOO                       145   // string 2598
#define RACE_SPECTRAL_SARNAK           146   // string 2599
#define RACE_SPECTRAL_IKSAR            147   // string 2600
#define RACE_KUNARK_FISH               148   // string 2601
#define RACE_IKSAR_SCORPION            149   // string 2602
#define RACE_EROLLISI                  150   // string 2603
#define RACE_TRIBUNAL                  151   // string 2604
#define RACE_BERTOXXULOUS              152   // string 2605
#define RACE_BRISTLEBANE               153   // string 2606
#define RACE_FAY_DRAKE                 154   // string 2607
#define RACE_SARNAK_SKELETON           155   // string 2608
#define RACE_RATMAN                    156   // string 2609
#define RACE_WYVERN                    157   // string 2610
#define RACE_WURM                      158   // string 2611
#define RACE_DEVOURER                  159   // string 2612
#define RACE_IKSAR_GOLEM               160   // string 2613
#define RACE_IKSAR_SKELETON            161   // string 2614
#define RACE_MAN_EATING_PLANT          162   // string 2615
#define RACE_RAPTOR                    163   // string 2616
#define RACE_SARNAK_GOLEM              164   // string 2617
#define RACE_WATER_DRAGON              165   // string 2618
#define RACE_IKSAR_HAND                166   // string 2619
#define RACE_SUCCULENT                 167   // string 2620
#define RACE_FLYING_MONKEY             168   // string 2621
#define RACE_BRONTOTHERIUM             169   // string 2622
#define RACE_SNOW_DERVISH              170   // string 2623
#define RACE_DIRE_WOLF                 171   // string 2624
#define RACE_MANTICORE                 172   // string 2625
#define RACE_TOTEM                     173   // string 2626
#define RACE_COLD_SPECTRE              174   // string 2627
#define RACE_ENCHANTED_ARMOR           175   // string 2628
#define RACE_SNOW_BUNNY                176   // string 2629
#define RACE_WALRUS                    177   // string 2630
#define RACE_ROCK_GEM_MEN              178   // string 2631
#define RACE_YAK_MAN                   181   // string 2632
#define RACE_FAUN                      182   // string 2633
#define RACE_COLDAIN                   183   // string 2634
#define RACE_VELIOUS_DRAGONS           184   // string 2635
#define RACE_HAG                       185   // string 2636
#define RACE_HIPPOGRIFF                186   // string 2637
#define RACE_SIREN                     187   // string 2638
#define RACE_FROST_GIANT               188   // string 2639
#define RACE_STORM_GIANT               189   // string 2640
#define RACE_OTTERMEN                  190   // string 2641
#define RACE_WALRUS_MAN                191   // string 2642
#define RACE_CLOCKWORK_DRAGON          192   // string 2643
#define RACE_ABHORENT                  193   // string 2644
#define RACE_SEA_TURTLE                194   // string 2645
#define RACE_BLACK_AND_WHITE_DRAGONS   195   // string 2646
#define RACE_GHOST_DRAGON              196   // string 2647
#define RACE_RONNIE_TEST               197   // string 2648
#define RACE_PRISMATIC_DRAGON          198   // string 2649
#define RACE_SHIKNAR                   199   // string 2650
#define RACE_ROCKHOPPER                200   // string 2651
#define RACE_UNDERBULK                 201   // string 2652
#define RACE_GRIMLING                  202   // string 2653
#define RACE_VACUUM_WORM               203   // string 2655
#define RACE_EVAN_TEST                 204   // string 2656
#define RACE_KAHLI_SHAH                205   // string 2657
#define RACE_OWLBEAR                   206   // string 2658
#define RACE_RHINO_BEETLE              207   // string 2659
#define RACE_VAMPYRE                   208   // string 2660
#define RACE_EARTH_ELEMENTAL           209   // string 2661
#define RACE_AIR_ELEMENTAL             210   // string 2662
#define RACE_WATER_ELEMENTAL           211   // string 2663
#define RACE_FIRE_ELEMENTAL            212   // string 2664
#define RACE_WETFANG_MINNOW            213   // string 2665
#define RACE_THOUGHT_HORROR            214   // string 2666
#define RACE_TEGI                      215   // string 2667
#define RACE_HORSE                     216   // string 2668
#define RACE_SHISSAR                   217   // string 2669
#define RACE_FUNGAL_FIEND              218   // string 2670
#define RACE_VAMPIRE_VOLATALIS         219   // string 2671
#define RACE_STONEGRABBER              220   // string 2672
#define RACE_SCARLET_CHEETAH           221   // string 2673
#define RACE_ZELNIAK                   222   // string 2674
#define RACE_LIGHTCRAWLER              223   // string 2675
#define RACE_SHADE                     224   // string 2676
#define RACE_SUNFLOWER                 225   // string 2677
#define RACE_SUN_REVENANT              226   // string 2678
#define RACE_SHRIEKER                  227   // string 2679
#define RACE_GALORIAN                  228   // string 2680
#define RACE_NETHERBIAN                229   // string 2681
#define RACE_AKHEVA                    230   // string 2682
#define RACE_SPIRE_SPIRIT              231   // string 2683
#define RACE_SONIC_WOLF                232   // string 2684
#define RACE_GROUND_SHAKER             233   // string 2685
#define RACE_VAH_SHIR_SKELETON         234   // string 2687
#define RACE_MUTANT_HUMANOID           235   // string 2688
#define RACE_SERU                      236   // string 2689
#define RACE_RECUSO                    237   // string 2690
#define RACE_VAH_SHIR_KING             238   // string 2691
#define RACE_VAH_SHIR_GUARD            239   // string 2692
#define RACE_TELEPORT_MAN              240   // string 2686
#define RACE_LUJEIN                    241   // string 2693
#define RACE_NAIAD                     242   // string 2694
#define RACE_NYMPH                     243   // string 2695
#define RACE_ENT                       244   // string 2696

// Deity ids (EQ_Character::Deity). Names: the client's own deity texts (eqstr_en.txt), from the string id CEverQuest's
// deity description 0x0052ea51 (Mac: CEverQuest::GetDeityDesc) gives each deity.
#define DEITY_BERTOXXULOUS             201   // string 0xcb3
#define DEITY_BRELL_SERILIS            202   // string 0xcbe
#define DEITY_CAZIC_THULE              203   // string 0xcb5
#define DEITY_EROLLISI_MARR            204   // string 0xcb8
#define DEITY_BRISTLEBANE              205   // string 0xcb4
#define DEITY_INNORUUK                 206   // string 0xcb6
#define DEITY_KARANA                   207   // string 0xcb7
#define DEITY_MITHANIEL_MARR           208   // string 0xcb9
#define DEITY_PREXUS                   209   // string 0xcbb
#define DEITY_QUELLIOUS                210   // string 0xcbc
#define DEITY_RALLOS_ZEK               211   // string 0xcc2
#define DEITY_RODCET_NIFE              212   // string 0xcba
#define DEITY_SOLUSEK_RO               213   // string 0xcbd
#define DEITY_THE_TRIBUNAL             214   // string 0xcbf
#define DEITY_TUNARE                   215   // string 0xcc0
#define DEITY_VEESHAN                  216   // string 0xcc1
#define DEITY_AGNOSTIC                 396   // string 0xcb2
#define DEITY_MNPC                     20000 // no client text; named from our code: CEverQuest::loadCustom loads the custom file mnpc_<class> for this deity

// Gender (EQ_Character::Gender, EQPlayer::Gender): 0 and 1 as our do_becomenpc reads "M" / "F"; 2 is the Server's neuter
// (GetActorTag treats it as genderless).
#define GENDER_MALE                    0
#define GENDER_FEMALE                  1
#define GENDER_NEUTER                  2

// Body types (EQPlayer::BodyType). Names: the client's own texts (eqstr_en.txt), from the string id
// CEverQuest::GetBodyTypeDesc 0x0052d856 gives each type. Types it does not name stay numbers.
#define BODYTYPE_HUMANOID              1     // string 0x98b
#define BODYTYPE_LYCANTHROPE           2     // string 0x98d
#define BODYTYPE_UNDEAD                3     // string 0x991
#define BODYTYPE_GIANT                 4     // string 0x98a
#define BODYTYPE_CONSTRUCT             5     // string 0x986
#define BODYTYPE_EXTRAPLANAR           6     // string 0x989
#define BODYTYPE_MAGICAL               7     // string 0x98e
#define BODYTYPE_VAMPYRE               12    // string 0x995
#define BODYTYPE_ATENHA_RA             13    // string 0x992
#define BODYTYPE_GREATER_AKHEVA        14    // string 0x993
#define BODYTYPE_KHATI_SHA             15    // string 0x994
#define BODYTYPE_ZEK                   19    // string 0x167a
#define BODYTYPE_ANIMAL                21    // string 0x985
#define BODYTYPE_INSECT                22    // string 0x98c
#define BODYTYPE_MONSTER               23    // string 0x98f
#define BODYTYPE_ELEMENTAL             24    // string 0x988
#define BODYTYPE_PLANT                 25    // string 0x990
#define BODYTYPE_DRAGON                26    // string 0x987
#define BODYTYPE_SUMMONED_CREATURE     28    // string 0x996

struct _GAMEBUFFINFO {          // one buff (affect) slot, 10 bytes -- Zeal's name and fields; types from our readers. Also the item's buff record
                                // (EQ_Equipment +0x114 EffectBuffType .. HouseLockID) that the *ItemState arrays copy
    unsigned char  BuffType;      // +0x00 (active buffs are non-zero)
    unsigned char  CasterLevel;   // +0x01
    unsigned char  Modifier;      // +0x02 (bard song modifier x10)
    unsigned char  Activated;     // +0x03
    short          SpellId;       // +0x04 (ours: read as a signed short)
    short          Ticks;         // +0x06 (duration in 6-second ticks)
    short          Counters;      // +0x08 (rune amount / poison-disease-curse counters)
};

class EQ_Item;
class EQ_Character {
public:
    EQ_Character();                                                                              // 0x004b8d32
    void ModifyCurHP(int hpChange, int unused);                                                  // 0x004b8dce
    static int __cdecl normal_to_special(int skillType);                                         // 0x004b8e5d
    ~EQ_Character();                                                                             // 0x004b8e8f
    int IsSpellcaster();                                                                         // 0x004b8ea1
    void DoLight(unsigned char unused);                                                           // 0x004b8ebc (unsigned char: Mac, PPC, MMOBUGS's list)
    int Skill(int skillId);                                                                      // 0x004b8efd
    int HasSpell(short spellId);                                                                 // 0x004b90e4
    void ResetCur_HP(int levelIndex);                                                            // 0x004b910b (MMOBUGS's, Mac's and PPC's name; ours: SetBaseHPToMaxHPDifference)
    int Cur_HP(int updateFlag);                                                                  // 0x004b912f
    int GetHPFromItems();                                                                        // 0x004b917d (PPC's name; ours: CalculateBaseHP)
    int GetHPFromStamina(int baseHPValue);                                                       // 0x004b92bf (MMOBUGS's name; ours: CalculateStaminaHPBonus)
    int Max_HP(int skipAltAdvBonus);                                                             // 0x004b92ec
    short Cur_Mana();                                                                            // 0x004b9450
    short Max_Mana();                                                                            // 0x004b9483
    int IsMage();                                                                                // 0x004b9606
    short GetClassACBonus(short agility);                                                        // 0x004b961b
    short old_ac(int applyLevelCap);                                                             // 0x004b98a7
    void ac(int a);                                                                              // 0x004b9b8a
    short compute_tohit(int skillId);                                                            // 0x004b9b96
    short defense_agility_bonus();                                                               // 0x004b9c7d
    short compute_defense();                                                                     // 0x004b9d19
    short offense(unsigned char skillId);                                                        // 0x004b9dda
    short HasSkill(int skillId);                                                                 // 0x004b9f08
    short GetInherentRacialSkillLevel(int skillId, int word);                                                   // 0x004b9fac
    void InitMyLanguages();                                                                      // 0x004ba03a
    short BaneDamage(EQ_Equipment* equipment);                                                          // 0x004ba356 (MMOBUGS's and PPC's name; ours: CheckRaceFactionBonus)
    short ElementResistDmg(EQ_Equipment* equipment, int characterPtr);                                  // 0x004ba3cf
    short CapStat(int statValue, int statType);                                                  // 0x004ba483  (MMOBUGS's and PPC's name; ours: CalculateMaxStatAA2, the callgraph's AltAdvManager_CalculateMaxStatAA2; this = the character: the stat functions call it on themselves, and it reads Level and SpawnInfo)
    short GetFoodDrinkBonus(unsigned short itemType, short attributeType);                       // 0x004ba538 (Mac's and PPC's name; ours: GetAttributeModifierFromItems)
    int basesave_magic();                                                                        // 0x004ba6d7
    int save_magic(int characterPtr);                                                                 // 0x004ba710
    int basesave_fire();                                                                         // 0x004ba884
    int save_fire(int characterPtr);                                                                  // 0x004ba8c1
    int basesave_cold();                                                                         // 0x004baa58
    int save_cold(int characterPtr);                                                                  // 0x004baa95
    int basesave_disease();                                                                      // 0x004bac17
    int save_disease(int characterPtr);                                                               // 0x004bac4f
    int basesave_poison();                                                                       // 0x004badff
    int save_poison(int characterPtr);                                                                // 0x004bae34
    int Str();                                                                                   // 0x004bafcb
    int Sta();                                                                                   // 0x004bb127
    int Cha();                                                                                   // 0x004bb255
    int Dex();                                                                                   // 0x004bb34e
    int Int();                                                                                   // 0x004bb484
    int Agi();                                                                                   // 0x004bb5d8
    int Wis();                                                                                   // 0x004bb726
    unsigned short ApplyFatigue(unsigned short baseStat);                                              // 0x004bb87b (MMOBUGS's and PPC's name; ours: ApplyFatigueToStat)
    float encum_factor();                                                                        // 0x004bb9c7
    int cur_encumbrance();                                                                       // 0x004bbb78
    char* getRaceString(short raceId);                                                           // 0x004bbd39
    int GetClassDesc(unsigned short classID);                                                    // 0x004bbe66  (the label's GetClassDesc; was the stand-in stub_0x004bbe66 -- this = the character: 0xFFFF means its own Class)
    int KunarkClass(unsigned short classId, unsigned short level, unsigned char unused, char useBasicNames); // 0x004bc06a
    unsigned char ClassMin(short classIndex, short raceIndex, unsigned char attr);    // 0x004bc677 (our binary's messages, MMOBUGS, Mac and PPC name it; ours: BaseAttr)
    short PrimReq(short classId, unsigned char attrType);                       // 0x004bc715 (Mac's and PPC's name; ours: GetCharacterAttributeValue)
    char CheckClass(short raceIndex, short classIndex);                               // 0x004bc730
    char CanWorship(short raceId, short classId, unsigned char deityId);                         // 0x004bc786
    char HumanCanWorship(unsigned char classId, unsigned char deityId);         // 0x004bc8ee
    char BarbarianCanWorship(unsigned char classId, unsigned char deityId);     // 0x004bc92a
    char EruditeCanWorship(unsigned char classId, unsigned char deityId);       // 0x004bc96c
    char ElfCanWorship(unsigned char classId, unsigned char deityId);           // 0x004bc9ac
    char HighElfCanWorship(unsigned char classId, unsigned char deityId);       // 0x004bc9de
    char DarkElfCanWorship(unsigned char classId, unsigned char deityId);       // 0x004bca0a
    char HalfElfCanWorship(unsigned char classId, unsigned char deityId);       // 0x004bca36
    char DwarfCanWorship(unsigned char classId, unsigned char deityId);         // 0x004bca71
    char TrollCanWorship(unsigned char classId, unsigned char deityId);         // 0x004bca9d
    char OgreCanWorship(unsigned char classId, unsigned char deityId);          // 0x004bcac9
    char HalflingCanWorship(unsigned char classId, unsigned char deityId);      // 0x004bcaf5
    char GnomeCanWorship(unsigned char classId, unsigned char deityId);         // 0x004bcb27
    char IksarCanWorship(unsigned char classId, unsigned char deityId);         // 0x004bcb53
    char VahShirCanWorship(unsigned char classId, unsigned char deityId);       // 0x004bcb7f
    char FroglokCanWorship(unsigned char classId, unsigned char deityId);       // 0x004bcbb4
    char CityCanStart(short cityId, short raceId, short deityId, short classId); // 0x004bcbe9
    int MinAlign(unsigned char deityChoice);                                         // 0x004bcdd3
    int MaxAlign(unsigned char deityChoice);                                         // 0x004bcde2
    unsigned char BaseAttr(short raceIndex, unsigned char attributeType);         // 0x004bcdf1 (MMOBUGS's, Mac's and PPC's name; ours: ClassMin)
    void InitSkills(unsigned char classId, int unused);                                          // 0x004bce1d (MMOBUGS's, Mac's and PPC's name; ours: InitializeCharacterSkills)
    void InitInnates(unsigned short race, unsigned short classId);                               // 0x004bd4f5
    int IsSpecialBazaarSpot(EQPlayer* self);                                                       // 0x004bd927
    char CanSecondaryAttack(EQPlayer* unused);                                                   // 0x004bdaaa (MMOBUGS's, Mac's and PPC's name; ours: CheckThrowingSkill)
    char CanDoubleAttack(EQPlayer* unused1, int attackType);                                     // 0x004bdb36 (MMOBUGS's, Mac's and PPC's name; ours: CheckArcherySuccess)
    int AntiTwinkAdj(EQ_Equipment* equipment, int statValue, int skillId);                          // 0x004bdbab
    unsigned char GetSkillBaseDamage(int skillId, EQPlayer* targetEntity);                             // 0x004bdc9c
    void UseSkill(char skillId, EQPlayer* p2);                                                         // 0x004bdf2f
    void DoIntimidationEvent();                                                                  // 0x004bf6b4
    void DoFishingEvent();                                                                       // 0x004bf8a7
    int FindClosest(int entityTypeFilter, int bodyTypeFilter1, int bodyTypeFilter2, int bodyTypeFilter3); // 0x004bfb72
    void IAmDead(Action_Struct* hit, int damage);                                                // 0x004bfcfc (MMOBUGS's name; ours: SendDeathMessage)
    long TotalOnPerson();                                                                        // 0x004bfd92
    void ItemSold(long saleAmount);                                                          // 0x004bfdbd
    short TakeFallDamage(float fallDistance);                                                    // 0x004bfe16 (keeps short: MMOBUGS's int changes 2 of its bytes)
    short IHaveSkill(int a);                                                                        // 0x004bfff5 (Zeal's name at the address, MMOBUGS's, Mac's, PPC's; ours: HasSkill2; keeps int: their unsigned char grows its code 12 -> 14 bytes; keeps short: MMOBUGS's int return grows it to 15)
    void StunMe(unsigned int stunDurationMs);                                                    // 0x004c0001
    void UnStunMe();                                                                             // 0x004c0102  (MMOBUGS's, Mac's and PPC's name; ours: SetGenericEnvironment_StunRelated, the callgraph's CDisplay_SetGenericEnvironment_StunRelated; this = the character: it ends the stun -- clears StunnedState and the spawn's StunEndTime -- and resets the display environment; ApplyDamage 0x004c0150, DoPassageOfTime 0x004c131d and RemovePCAffectex 0x004cb0e2 call it on themselves)
    unsigned short ApplyDamage(int damageAmount, Action_Struct* damagePacket, unsigned char sendDamagePacket, int spellId, bool checkDamageShields); // 0x004c0150
    void NotifyPCAffectChange(int effectId, int changeType);                                     // 0x004c09b6
    void MakeMeVisible(int notifyClient);                                                        // 0x004c0a0f
    void UpdateMyVisibleStatus();                                                                // 0x004c0b2b
    unsigned char CanISeeInvis();                                                                // 0x004c0d02
    unsigned char CanIBreathe();                                                                 // 0x004c0dab
    void ProcessEnvironment();                                                                   // 0x004c0e32
    void ProcessHungerandThirst(unsigned int currentTime);                                       // 0x004c0f62
    int TotalItemSpellAffects(int effectType);                                                   // 0x004c1235 (Zeal's name at the address; ours: CalculateSpellEffectModifier)
    void DoPassageOfTime();                                                                      // 0x004c131d
    unsigned char FindItemByClass(short skillType, short *outSlot, short *outSubSlot);           // 0x004c342a (MMOBUGS's and PPC's name; ours: FindItemBySkillId)
    unsigned char FindItemByRecord(short spellId, short *outSlot, short *outSubSlot);            // 0x004c34e4 (MMOBUGS's, Mac's and PPC's name; ours: FindItemBySpellId)
    unsigned char FindItemQty(short itemId, short requiredCount);                                // 0x004c358d (MMOBUGS's, Mac's and PPC's name; ours: HasEnoughItemsForSpell)
    unsigned char CanMedOnHorse();                                                               // 0x004c36a1 (MMOBUGS's name; ours: IsCharacterMeditating)
    unsigned char ExpendItemCharge(short skillId, short spellId);                                // 0x004c36dc
    int AutoEat(unsigned char isThirst);                                                         // 0x004c3988
    int CheckFoodAndWater();                                                                     // 0x004c3bfa (MMOBUGS's and PPC's name; ours: CalculateHungerThirstStatus)
    void DoMeditation();                                                                         // 0x004c3def
    int SetLocalVar(char* a, int value);                                        // 0x004c3fa9
    int GetAbility(int abilityId) const;                                                         // 0x004c3fb0
    const int GetFocusConserveRegChance(const EQ_Spell* spellData, EQ_Equipment** outItemPtr);                      // 0x004c3fe3 (MMOBUGS's, Mac's and PPC's name; ours: GetSpellFocusChanceBonus)
    const int GetFocusCastingTimeModifier(const EQ_Spell* spellData, EQ_Equipment** outItemPtr);                      // 0x004c4071
    const int GetFocusRangeModifier(const EQ_Spell* spellData, EQ_Equipment** outItemPtr);                          // 0x004c4105
    EQ_Equipment* GetFocusItem(const EQ_Spell* spell, int focusAttributeId);                                 // 0x004c41b5
    EQ_Spell* GetFocusEffect(const EQ_Spell* targetSpell, int focusAttributeType);                         // 0x004c42cb
    bool DoesSpellMatchFocusFilters(const EQ_Spell* spellToCast, const EQ_Spell* focusSpell);                      // 0x004c4432
    EQPlayer* GetMyPetPlayer();                                                                 // 0x004c4601  (MMOBUGS's name; ours: IsFlyer, the callgraph's EQPlayer_IsFlyer; this = the character: returns g_EntityArray[SpawnInfo->ActorInfo->PetID] -- its pet -- or 0; CastSpell 0x004c483b calls it on itself)
    unsigned char GetMaxBuffs() const;                                                           // 0x004c4637 (Zeal's name at the address; Mac, PPC, MMOBUGS: GetMaxEffects; ours: GetMaxEffect_Buffs)
    _GAMEBUFFINFO* GetBuff(short buffSlot);                                                                 // 0x004c465a (Zeal's name at the address; Mac, PPC, MMOBUGS: GetEffect; ours: GetEffect_BuffSlot)
    short GetBuffSourceID(short buffSlot);                                                       // 0x004c469e
    void SetBuffSourceID(unsigned char buffSlot, unsigned short sourceId);                       // 0x004c46bb (ours: UpdateBuffSlotIndicator; MMOBUGS: SetEffectId)
    char CastSpell(int spellGemNumber, int spellId, void** itemPtr, short itemSlot);             // 0x004c483b
    int GetBardInstrumentMod(short skillId);                                                     // 0x004c584e (MMOBUGS's and PPC's name; ours: GetHighestBardSongModifier)
    int CalculateBardSongMod(short spellId);                                                     // 0x004c589a
    char CastingRequirementsMet(short spell_ID);                                                 // 0x004c5a5d
    int GetAACastingTimeModifier(EQ_Spell* spellData);                                              // 0x004c5fb2
    int BardCastBard(EQ_Spell* spell, int effectType);                                           // 0x004c61f1
    char IsValidAffect(int buffSlotIdx);                                                         // 0x004c6218
    void HandleSpecialPCAffects(int applyEffects);                                               // 0x004c62bd
    short CalcAffectChange(EQ_Spell* spellData, unsigned char casterLevel, unsigned char effectIndex, _GAMEBUFFINFO* buffSlotPtr); // 0x004c657d
    _GAMEBUFFINFO* GetPCSpellAffect(char effectType, short* outBuffSlot);                                 // 0x004c69fe
    short TotalSpellAffects(char effectType, char includeItems, short* effectValues);            // 0x004c6b6d
    char IsSpellAffectingPC(short spellId);                                                      // 0x004c70e7 (Zeal's name at the address, MMOBUGS's, Mac's and PPC's; ours: HasSpellEffect)
    char SpellFizzled(int spellGemNumber, EQ_Spell* spellData);                                     // 0x004c712b
    void ProcessAffects();                                                                       // 0x004c7448
    unsigned short WhoPutThisEffectOnMe(char attributeType, int spellId);                        // 0x004c7910
    void* FindAffectSlot(short spellId, void* targetEntity, int* outBuffSlotIndex, int preserveExistingSlot); // 0x004c7a3e
    char IsStackBlocked(EQ_Spell* newSpell);                                                        // 0x004c830b
    void HitBySpell(Action_Struct* hit);                                                         // 0x004c8492
    short CalculateSpellDuration(EQ_Spell* spellData, unsigned char casterLevel, char isQuery); // 0x004ca746
    int eqspa_change_form(EQ_Spell* spellData, short spellId, short raceId, _GAMEBUFFINFO* buffSlot);     // 0x004ca8b2
    void eqspa_movement_rate(short movementModifier);                                            // 0x004caaba
    void eqspa_levitation();                                                                     // 0x004cac0d (MMOBUGS's name; ours: Levitate)
    void eqspa_locate_corpse();                                                                  // 0x004cac8a
    int InSpecialBindSpot(EQPlayer* entity);                                                       // 0x004cadbc
    void RemovePCAffect(int buffSlot);                                                           // 0x004cb0d4
    void RemovePCAffectex(_GAMEBUFFINFO* slot, int sendToServer);                                 // 0x004cb0e2
    void StopSpellCast2(int forceStop);                                                          // 0x004cb4e8 (MMOBUGS, Mac, PPC: StopSpellCast(unsigned char); kept, as that overload moves MainThread's $T: see the definer)
    void StopSpellCast(char showInterruptMessage, short spellId);                                // 0x004cb510

    char           Unknown0000[2];        // +0x0000  (ours: not accessed by any function here -- only the whole-object memset of the ctor 0x004b8d32 and the EQ_PC ctor's memcpy cover it; still unknown because nothing reads or writes these 2 bytes)
    char           Name[64];              // +0x0002
    char           LastName[32];          // +0x0042  surname (msg_last_name 0x004e4651 copies it here and into the spawn's LastName; the name labels show it; was LastName[66] -- the 34 bytes after it are Unknown0062)
    char           Unknown0062[34];       // +0x0062  (ours: msg_grant_title 0x004e45eb (message 0x40d4) copies the message's +0x80 string here when the spawn found is the local player; the inspect reply 0x004e769d sends it as its +0x6b0 string; still unknown because nothing shows it, so our code does not say what the string is)
    int            Unknown0084;           // +0x0084  (ours: the EQ_PC ctor 0x004ce53e zeroes it in the new-character path; still unknown because nothing reads it)
    char           Gender;           // +0x0088
    char           pad0089[0x1];          // +0x0089  (alignment before the short Race; not accessed by any function here)
    short          Race;           // +0x008A  race
    unsigned char  Class;           // +0x008C  class
    char           pad008D[0x1];          // +0x008D  (alignment before the short Unknown008E; not accessed by any function here)
    unsigned short Unknown008E;           // +0x008E  (ours: BaneDamage 0x004ba356 compares its faction argument with it; still unknown because that compare is its only use and nothing in our code sets it)
    unsigned char  Level;           // +0x0090  level
    char           Unknown0091;           // +0x0091  (ours: not accessed by any function here; Zeal: Level is a WORD, ours reads +0x90 as a byte; still unknown because nothing reads or writes it)
    short          Unknown0092;           // +0x0092  (ours: not accessed by any function here; still unknown because nothing reads or writes it)
    unsigned int   Experience;            // +0x0094
    short          PracticePoints;           // +0x0098  Zeal PracticePoints (EQ_PC BitchCanTrain)
    short          Mana;           // +0x009A  mana
    short          CurHPWithoutItems;     // +0x009C  (ours: the current HP not counting the items' HP bonus -- Cur_HP 0x004b912f returns GetHPFromItems 0x004b917d (the worn items' and the pack HP item's Health) + this; ResetCur_HP 0x004b910b stores Max_HP 0x004b92ec minus that bonus, ModifyCurHP 0x004b8dce adds damage and healing, the HP messages set it, LevelUpAffects 0x004eff2d sets Max_HP and the resurrect message Max_HP / 3)
    unsigned char  StunnedState;           // +0x009E
    char           pad009F[0x1];          // +0x009F  (alignment before the short BaseSTR; not accessed by any function here)
    short          BaseSTR;           // +0x00A0  char-create base stat (EQ_CharCreateS 0x00441d1d)
    short          BaseSTA;           // +0x00A2  char-create base stat (EQ_CharCreateS 0x00441d1d)
    short          BaseCHA;           // +0x00A4  char-create base stat (EQ_CharCreateS 0x00441d1d)
    short          BaseDEX;           // +0x00A6  char-create base stat (EQ_CharCreateS 0x00441d1d)
    short          BaseINT;           // +0x00A8  char-create base stat (EQ_CharCreateS 0x00441d1d)
    short          BaseAGI;           // +0x00AA  char-create base stat (EQ_CharCreateS 0x00441d1d)
    short          BaseWIS;           // +0x00AC  char-create base stat (EQ_CharCreateS 0x00441d1d)
    char           Face;                  // +0x00AE  (CFacePick's view names it; RandomizeFacialFeatures 0x0040ba4e sets it; SetPlayerAppearanceFromNewPC passes it on)
    unsigned char  Unknown00AF[9];        // +0x00AF  (ours: GetArmorType 0x004d0c11 returns [slot] and copies it into ArmorType[slot] while that is <= 0, then clears it; SetArmorType 0x004d0c5d clears it; slots 0..8; still unknown because our code only moves it into ArmorType and nothing shows where the value comes from)
    int            EquipmentMaterialColor[9]; // +0x00B8  (SavePC 0x00535eca copies the player's EQPlayer::EquipmentMaterialColor[0..8] here)
    short          InventoryItemId[30];   // +0x00DC  the ID (+0xB4) of the item in each Inventory slot as SavePC 0x00535eca saves it, 0xFFFF = empty (EmptyPossessionSlots 0x004cfef0)
    unsigned char  Languages[0x20];       // +0x0118  language levels (CSkillsWnd::Activate 0x0043287a lists [j] as skill j + 100; BitchCanTrain 0x004efc95 caps them at 100)
    _GAMEBUFFINFO  InventoryItemState[30]; // +0x0138  per Inventory slot: a copy of the item's 10-byte buff record (EQ_Equipment +0x114, EffectBuffType .. HouseLockID) as SavePC 0x00535eca saves it
    _GAMEBUFFINFO  Buff[15];              // +0x0264  (GetBuff 0x004c465a: slots 0..14 = this + 0x264 + slot * 10)
    short          BagItemId[90];         // +0x02FA  9 bags x 10: the item IDs inside the pack bags (Inventory[22..29]) and, as bag 8, the cursor bag (SavePC)
    _GAMEBUFFINFO  BagItemState[90];      // +0x03AE  9 bags x 10: the same buff record for those items
    short          SpellBook[512];        // +0x0732  (ours: indexed up to +0x0ABA, i.e. past 256 entries)
    short          MemorizedSpell[8];     // +0x0B32  (StopSpellCast 0x004cb510: bard loop over the 8 gems)
    short          Unknown0B42[8];        // +0x0B42  (ours: FinalizeNewPCAndSendToWorld 0x0040c966 / DoCharacterCreation 0x0053901e set the 16 shorts from MemorizedSpell (+0xB32) to +0xB51 to 0xFFFF for a new character -- these are the last 8; still unknown because nothing else touches them; Zeal: BYTE[14] + WORD)
    short          Unknown0B52;           // +0x0B52  (ours: not accessed by any function here; still unknown because nothing reads or writes it)
    float          ZoneEnterY;            // +0x0B54  (ours: SavePC 0x00535eca stores the player's Y here, DoMainLoop 0x0053df6e puts the player back here on zone-in, PrepareForRepop 0x004cff9d copies the bind point in)
    float          ZoneEnterX;            // +0x0B58
    float          ZoneEnterZ;            // +0x0B5C
    float          ZoneEnterHeading;      // +0x0B60  (ours: SavePC stores the player's Heading, DoMainLoop restores it, PrepareForRepop zeroes it; Zeal: Unknown)
    char           StandingState;           // +0x0B64  stance (ctor: 0x64)
    char           pad0B65[0x3];          // +0x0B65  (alignment before the int Platinum; not accessed by any function here)
    int            Platinum;           // +0x0B68  platinum
    int            Gold;           // +0x0B6C  gold
    int            Silver;           // +0x0B70  silver
    int            Copper;           // +0x0B74  copper
    int            BankPlatinum;          // +0x0B78  (CBankWnd::GetBankQtyFromCoinType 0x00404c0d case 0; MoveMoney 0x00530fd3 bank slots)
    int            BankGold;              // +0x0B7C
    int            BankSilver;            // +0x0B80
    int            BankCopper;            // +0x0B84
    int            CursorPlatinum;           // +0x0B88  cursor platinum (DestroyHeldItemOrMoney 0x004d0d88)
    int            CursorGold;           // +0x0B8C  cursor gold (DestroyHeldItemOrMoney 0x004d0d88)
    int            CursorSilver;           // +0x0B90  cursor silver (DestroyHeldItemOrMoney 0x004d0d88)
    int            CursorCopper;           // +0x0B94  cursor copper (DestroyHeldItemOrMoney 0x004d0d88)
    char           Unknown0B98[0x10];     // +0x0B98  (ours: not accessed by any function here; still unknown because nothing reads or writes it)
    short          Skills[100];      // +0x0BA8  skills (index = skill id; +0xBF6 = [39])
    short          Innates[25];           // +0x0C70  (InitInnates 0x004bd4f5: all 0xFF = not innate, then zeroes the race's / class's entries;
                                          //  [6] +0xC7C = Zeal Vision1, CanISeeInvis 0x004c0d02 zeroes it while spell affect 0x41 is on;
                                          //  [13] +0xC8A = Zeal Vision2, zeroed while affect 0x42 is on, and by InitInnates for the dark-elf races)
    char           pad0CA2[0x1];          // +0x0CA2  (an unknown byte: not accessed by any function here)
    char           Unknown0CA3;           // +0x0CA3  (ours: ctor 0xFF; CDisplay::HandleMaterial 0x004a28b0 tests it beside EQPlayer::Texture and sets both to -1; still unknown because our code only defaults and resets it)
    float          Unknown0CA4;           // +0x0CA4  (ours: ctor -1.0; still unknown because only the ctor touches it)
    float          Unknown0CA8;           // +0x0CA8  (ours: ctor 3.0; still unknown because only the ctor touches it)
    float          Unknown0CAC;           // +0x0CAC  (ours: ctor 2.5; still unknown because only the ctor touches it)
    float          Unknown0CB0;           // +0x0CB0  (ours: ctor 5.5; still unknown because only the ctor touches it)
    char           VehicleName[64];       // +0x0CB4  (ours: DoPassageOfTime 0x004c131d copies the Name of the spawn at ActorInfo+0x190 here; SavePC 0x00535eca / IFoundMyVehicle 0x0053dcc5 pass it to StripShipName / IHaveTicket; size = the gap to +0xCF4)
    int            Inventory13IDFileNumber; // +0x0CF4  (ours: SavePC 0x00535eca / SavePCForce 0x0052b089 store atoi of the item's IDFile after its first 2 characters for Inventory[13] -- the slot offense() 0x004b9dda / CanSecondaryAttack 0x004bdaaa / GetSkillBaseDamage 0x004bdc9c read as the weapon -- else 0; nothing reads it)
    int            Inventory14IDFileNumber; // +0x0CF8  (ours: the same for Inventory[14])
    int            Unknown0CFC;           // +0x0CFC  (ours: CastSpell 0x004c483b stores 0; CastingRequirementsMet 0x004c5a5d: 0 skips a test, otherwise (value * 3) / 4 + 1 is a loop count; still unknown because no non-zero store is in our code -- EQ_PC is also filled in bulk)
    int            Unknown0D00;           // +0x0D00  (ours: DoAttack 0x0050a0f8: no melee swing while it is non-zero; the EQ_PC ctor zeroes it; still unknown because nothing in our code sets it non-zero)
    int            CannotBreathe;         // +0x0D04  (ours: CanIBreathe 0x004c0dab sets 1 when the character can't breathe -- head under water or a no-air zone, not a water-breathing race -- and 0 when it can; a water-breathing affect returns early without touching it; the EQ_PC ctor clears it; nothing reads it; was IsSwimmingUnderwater (Zeal), but the no-air-zone path is not under water)
    char           Unknown0D08[8];        // +0x0D08  (ours: not accessed by any function here; still unknown because nothing reads or writes it)
    int            IsAutoSplitEnabled;    // +0x0D10  (do_autosplit 0x004fb3cd sets / toggles it, ToggleAutoSplit 0x005376af sends it, DoLoot 0x0047f42b tests it; Zeal: BYTE, ours: int)
    int            Unknown0D14;           // +0x0D14  (ours: HandleWorldMessage 0x418c shows string 0x566 and sets it to 1; while set: AllowedToAttack 0x0050996a refuses fights above ActorInfo+0x420's level, PrepareForRepop / RefitNewbieEQ treat the player like level >= 10, encum_factor drops its low-level threshold, eqspa_change_form refuses, CastSpell skips a check; still unknown because our code shows what it gates but not what the 0x418c message means)
    int            CanUseOffset;          // +0x0D18  (ours: the EQPlayer ctor 0x00506802 adds it to the time base, stores the sum in g_0x007cd6d0 and prints "time is %d and can use is %d and offset is %d" with the time, that sum and this value)
    char           pad0D1C[0x8];          // +0x0D1C  (unknown bytes: not accessed by any function here)
    int            Unknown0D24;           // +0x0D24  (ours: SavePC 0x00535eca: 1 when the player is a GM or IsGameMaster (+0x1362) is set, else 0; still unknown because nothing reads it)
    char           pad0D28[0x14];         // +0x0D28  (unknown bytes: not accessed by any function here)
    unsigned int   Expansions;            // +0x0D3C  (Zeal's name and DWORD; bits ours: 4 gates the AA window (do_alternateadv 0x004fed79), 8 the raid commands (do_raidinvite 0x004f3b9f ...), 0x1f the skill limits (GetMaxSkill 0x004ef9e6 / AtSkillLimit 0x004d0808); GetKunarkThreshold 0x004d074f tests the whole DWORD for 0)
    int            Unknown0D40;           // +0x0D40  (ours: DoPassageOfTime 0x004c131d: while > 0, counts down once per 300 s of real time when idle; still unknown because nothing in our code sets it, so what it counts is not shown)
    char           pad0D44[0x8];          // +0x0D44  (unknown bytes: not accessed by any function here)
    unsigned int   RefitNewbieEQFlags;    // +0x0D4C  (ours: RefitNewbieEQ 0x004d020f -- for level >= 10 or Unknown0D14 -- puts one starting item id per set bit: 1/2/4/8/0x10 -> InventoryItemId[25..29], 0x20 -> [24]; 0 = the level / class refit instead)
    char           pad0D50[0x4];          // +0x0D50  (unknown bytes: not accessed by any function here)
    int            Hunger;           // +0x0D54
    int            Thirst;           // +0x0D58
    char           pad0D5C[0x14];         // +0x0D5C  (unknown bytes: not accessed by any function here)
    int            ZoneId;           // +0x0D70  zone id
    EQPlayer*      SpawnInfo;           // +0x0D74  the owning spawn (dtor clears its +0x88)
    EQ_Item*       Inventory[30];         // +0x0D78  index = inventory slot id: [0] the held / cursor item (DestroyHeldItemOrMoney 0x004d0d88, CCursorAttachment::Activate 0x00418abb; Zeal CursorItem), [1..21] worn (DoLight 0x004b8ebc / GetBardInstrumentMod 0x004c584e walk them; [12..14] the weapon slots GetSkillBaseDamage 0x004bdc9c reads; Zeal InventoryItem[21]), [22..29] pack (CheckFoodAndWater 0x004c3bfa; Zeal InventoryPackItem[8])
    char           Unknown0DF0[2];        // +0x0DF0  (ours: [0]: Max_Mana 0x004b9483 uses it in place of the level when it is above the level and the spawn is Type 1; the EQ_PC ctor clears it; still unknown because nothing in our code sets it)
    _GAMEBUFFINFO  BuffsExt[15];          // +0x0DF2  (GetBuff 0x004c465a: slots 15..29 = this + (slot + 0x156) * 10)
    short          BuffCasterId[30];       // +0x0E88  buff source ids
};   // 0xEC4 bytes

// EQ_Character data (defined once in EQ_Character_data.cpp; data_names.txt points at the line below so the name map knows its address):
extern char g_processNameBuffer[0x1000];   // 0x00807e90  ?g_processNameBuffer@@3PADA  the process-name list fillEvilProcessNames 0x0055890c fills

// Byte offsets of fields, for the few sites that must keep the int arithmetic (g_0x007f94e8 + 0xD78): there the field form
// changes c2's code (measured), the constant does not. EQ_PC_data.cpp checks every value against the class with offsetof.
#define EQ_OFFSET(cls, field) EQ_OFFSET_##cls##_##field
#define EQ_OFFSET_EQ_Character_EquipmentMaterialColor 0x00B8
#define EQ_OFFSET_EQ_Character_InventoryItemId    0x00DC
#define EQ_OFFSET_EQ_Character_Languages          0x0118
#define EQ_OFFSET_EQ_Character_InventoryItemState 0x0138
#define EQ_OFFSET_EQ_Character_BagItemId          0x02FA
#define EQ_OFFSET_EQ_Character_BagItemState       0x03AE
#define EQ_OFFSET_EQ_Character_SpellBook          0x0732
#define EQ_OFFSET_EQ_Character_MemorizedSpell     0x0B32
#define EQ_OFFSET_EQ_Character_CursorPlatinum     0x0B88
#define EQ_OFFSET_EQ_Character_CursorGold         0x0B8C
#define EQ_OFFSET_EQ_Character_CursorSilver       0x0B90
#define EQ_OFFSET_EQ_Character_CursorCopper       0x0B94
#define EQ_OFFSET_EQ_Character_Skills             0x0BA8
#define EQ_OFFSET_EQ_Character_Innates            0x0C70
#define EQ_OFFSET_EQ_Character_VehicleName        0x0CB4
#define EQ_OFFSET_EQ_Character_Expansions         0x0D3C
#define EQ_OFFSET_EQ_Character_Inventory          0x0D78

#endif // EQ_CHARACTER_H
