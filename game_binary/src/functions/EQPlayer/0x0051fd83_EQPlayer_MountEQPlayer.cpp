#include "CDisplay.h"
#include "StringTable.h"   // the constants this file now names
#include "EQPlayer.h"
#include "EQ_PC.h"
extern const float g_0x005e8d60;   // 0x005e8d60 .rdata 0.85f (const: the binary holds it in .rdata; shared with process_physics 0x0054d964; defined in EQPlayer_data.cpp)

// 0x0051fd83 EQPlayer_MountEQPlayer

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy

// Globals

#define PL(v)      ((EQPlayer *)(v))          // a player held in an int local (the bytes need the int base)



#include "EQ_Character.h"
#include "EQMisc.h"   // token_string_to_client 0x004ef3bd
#include "EQPMInfo.h"
void EQPlayer::MountEQPlayer(EQPlayer*mount)   // 0x0051fd83
{
	int dagPoint = 0;
	EQPlayer* mountI = mount;
	EQPlayer* thisI = this;

	if ((int)mountI == dagPoint)
		return;
	if ((int)PL(mountI)->ActorInfo == dagPoint)
		return;
	EQPMInfo* thisActor = PL(thisI)->ActorInfo;
	if ((int)thisActor == dagPoint)
		return;
	EQPlayer* curMount = thisActor->Mount;
	if ((int)curMount != dagPoint) {
		if ((int)curMount == (int)mountI)
			return;
		Dismount(); // 0x0051ff5f
	}

	if ((char)g_pDisplay->LuclinModelsEnabled == 0) {
		EQPMInfo* mountActor = PL(mountI)->ActorInfo;
		mountActor->Rider = thisI;
		return;
	}

	if (((short)PL(mountI)->Race) != (short)RACE_HORSE)
		goto not_horse;

	{
		int hasInvalid = HasInvalidRiderTexture(); // 0x0051fca6
		if ((char)hasInvalid != 0) {
			EQPMInfo* mountActor = PL(mountI)->ActorInfo;
			mountActor->Rider = thisI;
		}
	}

	if (((short)PL(mountI)->Race) == (short)RACE_HORSE) {
		mount->ChangeHeight(PL(thisI)->Height); // 0x0050c160
		goto after_dag;
	}

not_horse:
	{
		EQPMInfo* mountActor = PL(mountI)->ActorInfo;
		dagPoint = (int)(mountActor)->DagRightPoint;
	}

after_dag:
	{
		CDisplay* cdisplay2 = g_pDisplay;
		int result = cdisplay2->AttachPlayerToPlayerDag(this, mount, dagPoint); // 0x004b079f

		if (result != 0) {
			EQPMInfo* thisActor2 = PL(thisI)->ActorInfo;
			thisActor2->Mount = mountI;
			EQPMInfo* mountActor2 = PL(mountI)->ActorInfo;
			mountActor2->Rider = thisI;

			if (((short)PL(thisI)->LevitationState) == 2) {
				EQPMInfo* thisActor3 = PL(thisI)->ActorInfo;
				EQPlayer* myMount = thisActor3->Mount;
				myMount->SetNoGrav(2); // 0x0052094c
			}

			EQPlayer* self = g_pSelf;
			if ((int)thisI == (int)self && ((short)PL(mountI)->Race) == (short)RACE_HORSE) {
				g_pControlledPlayer = mountI;
				PL(self)->MovementSpeed = 0.0f;
				EQPlayer* self2 = g_pSelf;
				PL(self2)->MovementSpeedHeading = 0.0f;
				{ double c = PL(thisI)->CameraHeightOffset; float *p = &PL(thisI)->CameraHeightOffset; *p = c * g_0x005e8d60; }
			}

			CDisplay* cdisplay3 = g_pDisplay;
			cdisplay3->UpdatePlayerVisibility(this); // 0x004af894

			EQPMInfo* thisActor4 = PL(thisI)->ActorInfo;
			thisActor4->Animation = 0;

			EQPMInfo* thisActor5 = PL(thisI)->ActorInfo;
			if ((int)(thisActor5)->AttachedEntity != 0) {
				EQTRACE("* * On a horse, on a boat, at night. * *\n");   // 0x00402314; 0x00610410
				PL(mountI)->Y = PL(thisI)->Y;
				EQPMInfo* mountActor3 = PL(mountI)->ActorInfo;
				PL(mountI)->X = PL(thisI)->X;
				PL(mountI)->Z = PL(thisI)->Z;
				EQPMInfo* thisActor6 = PL(thisI)->ActorInfo;
				mountActor3->FloorZ = thisActor6->FloorZ;
				CDisplay* cdisplay4 = g_pDisplay;
				cdisplay4->UpdatePlayerActor(mount); // 0x004af76e
			}
		}
		else if (thisI == g_pSelf) {
			token_string_to_client(g_pCharInfo, (int)(STR_YOU_MUST_HAVE_BOTH_THE_HORSE), (int)(0xd), (short)(0));
			EQ_PC* charInfo = g_pCharInfo;
			int affect = (int)(charInfo->GetPCSpellAffect(0x71, 0)); // 0x004c69fe
			EQ_PC* charInfo2 = g_pCharInfo;
			charInfo2->RemovePCAffect(affect); // 0x004cb0d4
		}
	}
}
