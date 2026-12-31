// CDisplay.h -- shared class header.
// Binary facts: no vtable (~CDisplay 0x0049f1e6 stores none); size 0x3444 (CEverQuest::CEverQuest 0x005264cf does
// operator new(0x3444) and calls the ctor 0x0049ec7e; the instance pointer is 0x7f9510). Member names: eqmac where the
// callgraph label carries it, the labels otherwise; g_0xADDR = placeholder (callgraph name shared). Members whose call
// sites do not pass `this` (ecx) are static. Signatures: the definitions' (player pointers EQPlayer*, eqmac). Fields:
// named from our code, typed as the definers use them.
#ifndef CDISPLAY_H
#define CDISPLAY_H

struct HWND__;
class EQPlayer; class EQ_PC; class EQ_Equipment;
struct T3D_RGB;
struct tagRECT;
struct tagPOINT;
struct T3D_tagACTORINSTANCE;

struct ReferenceList {   // 0x10 bytes, Zeal's struct: the t3d reference lists (s3dGetWorldVisibleActorList fills them)
    int  Unknown00;        // +0x00  no reader in our code: t3dInitReferenceList / t3dFreeReferenceList get the whole list's address
    unsigned int Count;    // +0x04  Zeal Count; GetEnvironment and MovePlayer read the zone list's (unsigned), MovePlayer clears it
    int  AllocatedSize;    // +0x08  Zeal AllocatedSize; no reader in our code
    int* List;             // +0x0C  the entries: RealRender_World and the nearest-actor functions walk it
};

class CDisplay {   // 0x3444 bytes
public:
    CDisplay(HWND__* hwnd);                                    // 0x0049ec7e
    ~CDisplay();                                               // 0x0049f1e6
    int SwapNPCMaterials(EQPlayer* entity);                                                 // 0x0049f248
    void OffsetRenderWindow();                                                              // 0x0049f494
    void ResetRenderWindow();                                                               // 0x0049f5d8 (MMOBUGS's name at the address; ours: UpdateCameraAfterModeSwitch_t3dSetCameraRenderWindow)
    void renderDoll();                                                                      // 0x0049f61b
    int GetRaceSexITOffset(EQPlayer* characterData);                                              // 0x0049f7c7 (Mac's and PPC's name; ours: GetRaceOffsetForAttachmentITs)
    int SetHairOrBeard(EQPlayer* entity, int attachmentId);                                       // 0x0049f884
    int SetFHEB(EQPlayer* entity, unsigned char val, unsigned char type);                   // 0x0049f915
    void SetCCreateCamera(int cameraMode);                                                  // 0x0049fa4e
    int SetDagSpriteTint(int dag, char* color);                                             // 0x0049ff51
    int SetFHEB_Color(EQPlayer* entity, unsigned int ci, char at);                          // 0x004a0015
    int GetDagPointerByITS(EQPlayer* entity, int equipSlot, int attachPt);                        // 0x004a00d9
    void UpdateAppearance(EQPlayer* player);                                                // 0x004a0233
    void SetDefaultITAttachments(int self, int startSlot, int arg3);                        // 0x004a02e8
    void SetDefaultITAttachments_DagColor(EQPlayer* entity);                                      // 0x004a0714
    int SetEyeMaterial(EQPlayer* entity, unsigned char eyeIndex, int eyeColorId);           // 0x004a0792
    void FindDefaultEyeMaterialIndexes(EQPlayer* entity);                                         // 0x004a095e
    int ReplaceMaterial(char* matName, int newMaterial, int dagIndex, char* tintColor, int flag); // 0x004a0a95
    int ReplaceCloakMaterials(int cloakType, int dagIndex, int materialData);               // 0x004a0bbf
    int ReplaceSpecialCloakMaterials(EQPlayer* entity);                                           // 0x004a0d05
    int SwapFace(EQPlayer* entity, int newFaceId, int oldFaceId);                           // 0x004a0e67
    void InitEverQuestLocale(int localeId);                                                 // 0x004a13ba
    void ReloadUI(char useIniFile);                                                         // 0x004a1465
    int GetAttachedHelmITNum(EQPlayer* entityPtr, int headModelId, int* showHelm);                // 0x004a1512 (Mac's and PPC's name; ours: SwapHead2)
    int SwapHead(EQPlayer* entity, int armorType, int specialHeadType, int materialColor, int updateVisuals); // 0x004a1735
    int SwapMaterial(EQPlayer* self, int equipSlot, int primaryTextureId, int secondaryTextureId, int materialId, unsigned char textureFlag); // 0x004a1eb7
    int SwapBody(EQPlayer* entity, int sourceBodyIndex, int targetBodyIndex);               // 0x004a2702
    void HandleMaterial(EQ_PC* self, short equipSlot, EQ_Equipment* oldItem, EQ_Equipment* newItem);               // 0x004a28b0
    void HandleMaterialEx(EQPlayer* entityPtr, int equipSlot, unsigned short materialData, unsigned short contextData, unsigned long parentContext, int flag); // 0x004a2a7a
    int SetPlayerPitchType(EQPlayer *entity);                                               // 0x004a2cdd
    float FixHeading(float heading);                                                        // 0x004a2eed
    float HeadingDiff(float heading1, float heading2, float* pDifference);                  // 0x004a2f3a
    void ProcessParticleEmitter(class EQSwitch* door);                                     // 0x004a3023 (MMOBUGS's and PPC's name; ours: UpdateDoorStateBasedOnWorldTime; it sets a type 0x35 switch, a particle emitter, on or off by the hour)
    void ProcessSwitches();                                                                 // 0x004a3237 (MMOBUGS's, Mac's and PPC's name; ours: UpdateDoorStates)
    void InitGameUI();                                                                      // 0x004a60b5 (MMOBUGS's, Mac's and PPC's name; ours: InitializeGameUserInterface)
    void DoPoly(char red, char green, char blue, char blendMode, char unused, int* rect);   // 0x004a2f89
    void DeleteParticleCloudInstance(int actorId);                                          // 0x004a3011 (MMOBUGS's, Mac's and PPC's name; ours: DeleteActorFromDisplay)
    void default_cameras();                                                                 // 0x004a3b4b (MMOBUGS's, Mac's and PPC's name; ours: DefaultCamera)
    int is_3dON();                                                                          // 0x004a3ca8
    int is_ParticleSystemON();                                                              // 0x004a3caf
    void RecreatePalette(int bmpWad, int fileName);                                            // 0x004a3cb6 (our code's name): it rebuilds Palette (destroys the old one, creates one from its two arguments; LastResult = 1 on failure); no Mac, PPC or MMOBUGS name is tied to it
    int CreateUserLight(int lightType, EQPlayer* entity, short radius);                         // 0x004a3d01
    void InitCommonLights();                                                                // 0x004a3d65
    int GetNewPCIniFlag(int raceID, int isFemale);                                          // 0x004a42a3
    int ShouldLoadNewPcModel(int raceId, int gender);                                       // 0x004a4361
    char* GetIniRaceName(int raceID);                                                       // 0x004a4418
    void InitWorld();                                                                       // 0x004a44f4
    void InitDDraw();                                                                       // 0x004a5171
    void InitNewUI();                                                                       // 0x004a5866
    void InitCharSelectUI();                                                                // 0x004a5f85
    static void CleanCharSelectUI();                                                        // 0x004a6e5b
    void CleanGameUI();                                                                     // 0x004a6ebc (Mac CleanGameUI; a member: CleanUpNewUI calls it with this in ECX)
    void CleanUpNewUI();                                                                    // 0x004a73cf
    void ActivateMainUI(bool shouldReload);                                                 // 0x004a741b
    void DeactivateMainUI();                                                                // 0x004a7705
    void NewUIProcessEscape();                                                              // 0x004a7a7c
    void KeyMapUpdated();                                                                   // 0x004a7ca5
    unsigned char LoadWorldFile(char* s3dFilePath, char* wldFilePath, unsigned char unused1, unsigned char unused2, char useDefaultWorld); // 0x004a7d62
    char LoadBMPFile();                                                                     // 0x004a8256
    short IsShieldModel(int ITnumber);                                                    // 0x004a9e6b (label name; UpdateItemSlot calls it with this in ECX)
    void StartWorldDisplay(int zoneId, unsigned char p2);                                   // 0x004a849e
    void StartWorldDisplay_Bailout(const char* errorMessage);                               // 0x004a9197
    void StopWorldDisplay();                                                                // 0x004a91dc
    void SetGammaCorrection(float gammaLevel);                                              // 0x004a94f5
    void SetPCloudDensity(int densityLevel);                                                // 0x004a9507
    void CleanUpDDraw();                                                                    // 0x004a954b
    void CloseOverlay(int overlayHandle);                                                   // 0x004a973d
    int LoadOverlay(char* overlayName, char* bitmapFilename, int active);                   // 0x004a9756
    void DrawOverlay(int overlayId, tagRECT* sourceRect, tagPOINT* destPosition, int unused); // 0x004a9b9b
    void DoItemSlot(EQPlayer* entity, short slotId);                                              // 0x004a9c8a (Zeal's name at the address, Mac's and PPC's; ours: UpdateEquipmentDisplay)
    void UpdateItemSlot(EQPlayer* entity, int slotId, int itemName);                              // 0x004a9e55
    char UpdateItemSlot(EQPlayer* entity, unsigned char slot, char* name, int arg4);              // 0x004a9eb3
    int GetItemType(int itemTypeId);                                                        // 0x004aa22c
    static int GetUserDefinedColor(int colorIndex);                                         // 0x004aa2c1
    static void SetUserDefinedColor(int colorIndex, char red, char green, char blue);       // 0x004aa40e
    static short WriteTextHD2(char* text, int x, int y, int colorCode, int fontId);         // 0x004aa5aa
    void SetActorScaleFactor(int actorId, float scale, unsigned char flags);                // 0x004aa6ac
    char GetNearestActorTag(char* out, void* filter, EQPlayer* ep);                         // 0x004aa727
    void ShowDisplay();                                                                         // 0x004aa8b7 (MMOBUGS's, Mac's and PPC's name; ours: ShowDisplayThunk): it only jumps to DDrawUpdateDisplay 0x004ac9ed (CEverQuest::HandleWorldMessage 0x004e829f calls it twice); the callgraph gives it this name too
    void Render_World();                                                                    // 0x004aa8bc
    void SetSpecialEnvironment(int environmentType);                                        // 0x004aa8cd
    void SetGenericEnvironment();                                                           // 0x004aa8ea
    void SetupEmitterEnvironment();                                                         // 0x004aa957
    void UpdateMobileEmitterLocations();                                                    // 0x004aa9e2 (MMOBUGS's name; ours: RealRender_World_EqMobileEmitter_Move)
    void RealRender_World();                                                                // 0x004aaa1b
    void SetLoadZoneWeather();                                                              // 0x004abc45 (label name; callers pass the instance 0x7f9510)
    void DoClassRandomAnimation(EQPlayer* entity);                                          // 0x004abc6d
    void Render_MinWorld();                                                                 // 0x004abe54
    void StartWeather(short wt, unsigned char wf);                                          // 0x004abf73
    void ProcessWeather();                                                                  // 0x004abfda (MMOBUGS's name; ours: StartWeather2)
    void StopWeather(short wType, unsigned char immediate);                                 // 0x004ac00d (short, unsigned char: Mac, PPC)
    void LightningStrike();                                                                 // 0x004ac087
    T3D_tagACTORINSTANCE* GetNearestPlayerInView(float maxDistance, unsigned char includePets); // 0x004ac17f (returns the actor; its +0x60 = the player)
    void ProcessEffects();                                                                  // 0x004ac3ba
    void ProcessCloud();                                                                    // 0x004ac5d5
    void DDrawUpdateDisplay();                                                              // 0x004ac9ed (MMOBUGS's name at the address; ours: ShowDisplay)
    void SetViewActor(int actorId);                                                         // 0x004ac9f7
    void SwitchToDefaultCameraMode();                                                       // 0x004aca74
    void SetYon(float newRenderDistance);                                                   // 0x004aca7f (eqmac: float)
    void SetActorYon(float yon);                                                            // 0x004aca90 (MMOBUGS's, Mac's and PPC's name; ours: SetCameraFogMode)
    void SetViewAngle(short angle);                                                         // 0x004acaa6
    int SupportsVidMode(int videoModeId);                                                   // 0x004acac4
    void UpdateCameraAfterModeSwitch();                                                     // 0x004acb64
    void NotifyVideoModeChange(long lParam);                                                         // 0x004acbe9 left on purpose by address: unless the new UI is on it sends Hwnd the message 0x4642 (wParam 0x4242, lParam = ChangeVideoMode's mode flag); its label SendMessageA is the API it calls, and the Mac client has no such method
    char ChangeVideoMode(int skipUIUpdate);                                                 // 0x004acc0f
    void ToggleView();                                                                      // 0x004adc80
    void SetFog(int fogEnabled, float fogStart, float fogEnd, unsigned char red, unsigned char green, unsigned char blue); // 0x004add26
    void ClearScreen();                                                                     // 0x004adf0c
    void CreatePlayerActor(EQPlayer* player);                                               // 0x004adf2c
    void UpdateDAGPointers(EQPlayer* entity);                                               // 0x004aebae
    void SetActorUserData(int actorId, int userData);                                       // 0x004af289
    void ChangeLight(EQPlayer* entity);                                                           // 0x004af2a3
    int CreateLight(unsigned char lightType, float radius, float posX, float posY, float posZ); // 0x004af3d5
    char GetIntensity(unsigned char lightType);                                             // 0x004af5a1
    void DeleteLight(int lightId);                                                          // 0x004af61f
    int IsValidTeleport(EQPlayer* entity, float targetY, float targetX, float targetZ, float heading, float distance); // 0x004af646
    char UpdatePlayerActor(EQPlayer* entity);                                                     // 0x004af76e
    void UpdatePlayerVisibility(EQPlayer* targetEntity);                                          // 0x004af894
    int IsInvisible(EQPlayer* self, EQPlayer* entity);                                              // 0x004afa90
    void SetInvisible(EQPlayer* target, unsigned char unused);                                    // 0x004afb1a (unsigned char: Mac, PPC)
    void PlaySoundAtLocation(float x, float y, float z, int soundId);                       // 0x004afb26
    int SetUserRender(int renderMode);                                                      // 0x004afb6e
    int GetClickedActor(int sx,int sy,int chk);                                             // 0x004b008a
    int CreateActor(char* actorDefName, int xPosition, int yPosition, int zPosition, int heading, int pitch, float rotationSpeed, int allowFallback, float initialScale); // 0x004b0120
    float SetActorBoundingRadius(int actor, float radiusMult, float minRadius);             // 0x004b0486
    void DeleteActor(int actorToDelete);                                                    // 0x004b0507
    int dupActorHierarchicalSprite(int actorInstance);                                      // 0x004b0562
    int AttachPlayerToPlayerDag(EQPlayer* rider, EQPlayer* mount, int attachPoint);                     // 0x004b079f
    int ChangeDag(int dagNodeId, char* spriteFileName);                                     // 0x004b088f
    int ChangeDagStringSprite(int dagNode, int spriteId, char* spriteText);                 // 0x004b0aa8
    void UpdateNameSprite(EQPlayer* targetEntity);                                          // 0x004b0b8c
    int SetNameSpriteState(EQPlayer* entity, int showNameSprite);                           // 0x004b0bd9
    int SetNameSpriteTint(EQPlayer* entity);                                                // 0x004b114d
    int TurnCharacterNameSpritesOn();                                                       // 0x004b143b
    int TurnCharacterNameSpritesOff();                                                      // 0x004b1471
    int TurnNPCNameSpritesOff();                                                            // 0x004b14a4
    int TurnNPCNameSpritesOn();                                                             // 0x004b14da
    int TurnInfravisionEffectOn();                                                          // 0x004b150d (MMOBUGS's name; ours: SetPlayerConstantAmbient2)
    int TurnInfravisionEffectOff();                                                         // 0x004b1559
    void SetPlayerConstantAmbient(EQPlayer* entity, T3D_RGB* ambientValue);                 // 0x004b1596
    void SpurtBloodOnDag(void* targetObject);                                               // 0x004b166d
    void SetDayPeriod(char dayPeriodValue);                                                 // 0x004b177f
    void SetSkyLayer(int layerMode);                                                        // 0x004b17fa
    int GetSkyTime(int* hourPtr, int* minutePtr);                                           // 0x004b1817 (MMOBUGS's and PPC's name; ours: GetGameTimeInfo. A member: SetSunLight 0x004b18b1 and SetSkyBackground 0x004b19f3 call it with this in ECX)
    void SetSunLight();                                                                     // 0x004b18b1
    void SetSkyBackground();                                                                // 0x004b19f3
    void ProcessSky();                                                                      // 0x004b1c47
    float SimpleDistance(float x1, float y1, float z1, float x2, float y2, float z2, float zScale); // 0x004b1e64
    float TrueDistance(float y1, float x1, float z1, float y2, float x2, float z2, float zScale); // 0x004b1ed3
    float PlayerSimpleDistance(EQPlayer* sourceEntity, EQPlayer* targetEntity, float scaleFactor);      // 0x004b1f2e
    float PlayerDistance(EQPlayer* sourceEntity, EQPlayer* targetEntity, float scaleFactor);            // 0x004b1f80
    void hideGrassObjects();                                                                // 0x004b1fd2 (MMOBUGS's, Mac's and PPC's name; ours: InitializeGrassRendering)
    void updateGrassObjects();                                                              // 0x004b1ffa (MMOBUGS's, Mac's and PPC's name; ours: UpdateGrassRenderingPosition)
    void loadGrassObjects(char* zoneName);                                                  // 0x004b2043
    void SetAmbientLight(float ambientLightIntensity);                                      // 0x004b234b
    void SetViewActorByName(char* name);                                                    // 0x004b3527
    char GetDagCoords(EQPlayer* entity, int dag, float* posOut);                                  // 0x004b360b (Mac's and PPC's name; ours: GetActorWorldPosition)
    void SetActorSpriteTint(char* colorValues, int actorId);                                // 0x004b3676
    float GetFloorHeight(float a, float b, float c);                                        // 0x004b395c
    bool GenericSphereColl(float startY, float startX, float startZ, float endY, float endX, float endZ, float* outY, float* outX, float* outZ, char collisionType); // 0x004b3c45
    float GetPlayerFloorHeight(EQPlayer* entity, int worldY, float worldX, float worldZ, char resetCol); // 0x004b3a84
    float GetCeilingHeight(float posY, float posX, float posZ, float scale);                // 0x004b3b8a
    int GetEnvironment(EQPlayer* p);                                                        // 0x004b3d3b
    void DoSwimJump(EQPlayer* entity, char isJumping);                                            // 0x004b3dcb
    float FindZoneTopZ(float posX, float posY, float posZ);                                 // 0x004b3e35
    char GetEnvironment(float posX, float posY, float posZ, int* isTerrainPortal);          // 0x004b3eeb
    bool DoTeleport(EQPlayer* entityTested, char* teleportString, int teleportIndex);             // 0x004b40aa
    char DoTeleportB(EQPlayer* entity, int zoneId, float destY, float destX, float destZ, float destHeading, char* debugMsg, int flags); // 0x004b43e1
    void PutPlayerOnFloor(EQPlayer* e);                                                           // 0x004b4572
    void MoveLocalPlayerToSafeCoords();                                                     // 0x004b459c
    void CheckForUnderFloor(EQPlayer* self);                                                // 0x004b479e
    void SetupEQPlayers();                                                                  // 0x004b4a20
    void MoveLight(int lightId, float* entityPos);                                          // 0x004b4a9e
    void InitAnimationPrefixes();                                                           // 0x004d7a21 (Mac's and PPC's name; ours: initializeHotkeyLabels)
    void InitAnimationTracks(class EQHSprite* inst, T3D_tagACTORINSTANCE* actor, EQPlayer* actorData);  // 0x004d8cab (our binary's message, Mac's and PPC's name; ours: initializeHierarchicalSprite; inst = the actor info node ActorNode::ActorNode 0x004eeba9 passes as this)
    char IsSocialAnimation(int animationId);                                                    // 0x004d92ad (MMOBUGS's name; ours: isAnimationTypeRunning; its caller passes its this)
    int GetAlternateTrackNumber(int requestedAnimId, EQPlayer* entity, unsigned char* variant); // 0x004d9192 (Mac CDisplay::GetAlternateTrackNumber(int, EQPlayer*, unsigned char*), PPC the same)
    char IsStandAnimation(int animId);                                                    // 0x004d92c2 (MMOBUGS's name; ours: isStandingAnimation)
    char IsIdleAnimation(int animationId);                                                // 0x004d92e3 (MMOBUGS's name; ours: isAnimationSitOrStand)
    char AnimationIsAggressive(int animId);                                               // 0x004d92ff (PPC's and MMOBUGS's name; ours: isMovementAnimation)
    char GetAlternateAnimVariation(int animIndex, EQPlayer* entity, unsigned char currentState);    // 0x004d9126 (PPC's name and types; ours: toggleAnimationState): GetAlternateTrackNumber 0x004d9192's first step -- it picks the track variant to use for animIndex from the variant tracks the player's prototype has (0 when it has none)
    int CalcAnimLength(EQPlayer* entity, int animIndex);                                    // 0x004d90aa (Mac CDisplay::CalcAnimLength(EQPlayer*, int)): the entity's animation track length, frame count x frame time
    void PlayAnimationTrack(EQPlayer* entity, int animId, int isLooping, int blendMode, float speedMul, float blendTime); // 0x004d933a
    char GetAlternateAnimTag(char* sourcePrefixPtr, char* destParam, unsigned char isTunicEnabled); // 0x004d8065 (Mac's and PPC's name and types; ours: mapCharacterPrefixToRaceCode: was filed free; member calls)
    void ChangeAttachmentAnimationTrackSpeeds(EQPlayer* entity, int loopFlag, float animSpeed);              // 0x004da58b (Mac's and PPC's name; ours: UpdateAttachedAnimationParameters: was filed free; member calls)
    void PlayAnimationTrack(EQPlayer* entity, int animationId, int isLooping, int blendMode, float speedMultiplier, int blendTime, int animationFlags); // 0x004d938f
    void PlayAttachmentAnimationTracks(EQPlayer* entity, int currentAnimationId, int targetAnimationId, int shouldLoop, int blendDirection, float animationSpeed, int useBlending, unsigned char animationVariant); // 0x004d9e71
    void PlayAnimationSound(EQPlayer* entity, int animationId);                                 // 0x004da6a2
    void ProcessAnimation(EQPlayer* entityParam, unsigned int stationary, int roll);        // 0x004dad79
    int InterruptCurrentAnimation(EQPlayer* entity, int animationId, int priority);             // 0x004db2ba (Mac's and PPC's name and first argument type; ours: isKeyEventValid, int entity)
    void DoCamAi(EQPlayer* player);                                                         // 0x004db384
    int MoveMissile(char* m);                                                               // 0x00503b12
    void GetOnActor(T3D_tagACTORINSTANCE* actorInstance, EQPlayer* playerEntity);                           // 0x00504202
    unsigned char CanIFitHere(EQPlayer* entity, float posY, float posX, float posZ);              // 0x0050453a
    void DoFloorCheck(EQPlayer* entity, float, float, float);                                     // 0x005046cf
    int MovePlayer(EQPlayer* e);                                                            // 0x00504765

    // Fields: names from our code (Zeal where it agrees); the Unknown ones say why.
    int RenderContext;                      // +0x0000  t3dRenderPartialScene arg 1, t3dUpdateDisplay arg 0
    int World;                              // +0x0004  t3dRenderPartialScene arg 0; Zeal World
    int Camera;                             // +0x0008  t3dSetCameraLens / t3dGetCameraLocation arg 0; Zeal ActiveCamera
    int LastResult;                         // +0x000C  the t3dSetCameraLens result; StartWorldDisplay stores 1 when LoadWorldFile fails
    char FogAvailable;                      // +0x0010  SetFog returns while 0; StartWorldDisplay sets 1
    unsigned char AnimatePlayers;           // +0x0011  MovePlayer calls ProcessAnimation only while 1; ctor 1; exploration mode toggles it
    unsigned char SkyMode;                  // +0x0012  the options display page and SetFog store 0 or the zone sky
    unsigned char Unknown0013[0x1];         // +0x0013  no access found
    int SkyType;                            // +0x0014  t3dSetSky arg 1; HandleWorldMessage stores the zone sky - 1
    float YonClip;                          // +0x0018  t3dSetCameraLens yon; SetYon; ctor 600.0
    // Left on purpose (measured): CameraY / CameraX / CameraZ are the camera location t3d reads as three floats, and seven
    // functions pass &CameraY as that location: StartWorldDisplay, RealRender_World (twice), GetNearestPlayerInView, GetEnvironment
    // 0x004b3d3b, DoCamAi (four times; at its line 230 it passes &CameraY, &CameraX, &CameraZ separately), MoveMissile, and MovePlayer
    // (once, into cameraRegionPtr, which it passes on); our code never indexes or steps that pointer. As a union with float CameraLocation[3] (Zeal's name) over these
    // three fields, MovePlayer 0x00504765 compiles to 0xD87 bytes instead of eqgame's 0xD7F, even with its own source unchanged.
    float CameraY;                          // +0x001C  t3dGetCameraLocation out; Zeal CameraLocation[0] (MovePlayer also uses it as a scratch position)
    float CameraX;                          // +0x0020  as CameraY; Zeal CameraLocation[1]
    float CameraZ;                          // +0x0024  as CameraY; Zeal CameraLocation[2]
    float CameraHeading;                    // +0x0028  DoCamAi stores the player's Heading
    float CameraPitch;                      // +0x002C  DoCamAi stores the player's Pitch
    float CameraRoll;                       // +0x0030  the third angle of the block: DoCamAi, StartWorldDisplay
    unsigned char Unknown0034[0x4];         // +0x0034  no access found
    float CurrentAmbientLight;              // +0x0038  SetAmbientLight stores its argument
    float BaseAmbientLight;                 // +0x003C  s3dSetPrecalcLighting argument; ctor stores 0x3e3851ec = 0.18f
    unsigned char CursorHasItem;            // +0x0040  EQ_DragItem::CalcRedraw tests it with Inventory[0]; ProcessButton sets 1 when picking up
    unsigned char CursorMoneyType;          // +0x0041  CalcRedraw stores 1..4 from the cursor platinum..copper; Zeal
    unsigned char CursorHasHotButton;       // +0x0042  ProcessButton sets 1 when a hot button is picked up; CalcRedraw
    unsigned char Unknown0043[0x1];         // +0x0043  no access found
    ReferenceList NearbyActors;             // +0x0044  s3dGetWorldVisibleActorList's out list; RealRender_World walks NearbyActors.List; ctor / dtor init and free it
    int Unknown0054;                        // +0x0054  StopWorldDisplay calls t3dUndefineBMInfo on it if non-zero, but only zero is ever stored: our code shows no meaning
    unsigned char Unknown0058[0x4];         // +0x0058  no access found
    int Unknown005C;                        // +0x005C  no access found
    unsigned char Unknown0060[0x1C];        // +0x0060  no access found
    int BmpWadUi;                           // +0x007C  LoadBMPFile opens %sbmpwadui.s3d into it
    int BmpWad[8];                          // +0x0080  LoadBMPFile opens bmpwad.s3d .. bmpwad8.s3d into them, in order
    unsigned char LuclinModelsEnabled;      // +0x00A0  InitWorld loads the Luclin equipment set while 1, Velious textures while 0
    unsigned char Unknown00A1[0x3];         // +0x00A1  no access found
    int AmbientLightDefinition;             // +0x00A4  SetAmbientLight looks up DEFAULT_LIGHTDEF, then GLOBALAMBIENT_LIGHTDEF
    int FogEnabled;                         // +0x00A8  SetFog stores its toggle (as an int)
    float FogStart;                         // +0x00AC  SetFog; ProcessCloud; SetTimedFog
    float FogEnd;                           // +0x00B0  SetFog; ProcessCloud
    unsigned char FogRed;                   // +0x00B4  SetFog argument 4
    unsigned char FogGreen;                 // +0x00B5  SetFog argument 5
    unsigned char FogBlue;                  // +0x00B6  SetFog argument 6
    unsigned char Unknown00B7[0xD];         // +0x00B7  no access found
    unsigned char SkyStep;                  // +0x00C4  ProcessSky adds 1 (0..0x3B); indexes the 60-entry ambient table
    unsigned char Unknown00C5[0x3];         // +0x00C5  no access found
    unsigned int GameTimeMs;                // +0x00C8  the frame's game time in ms; Zeal GameTimeMs. Unsigned, as its readers use it; EQ_Main::ProcessButton 0x00471a6a / 0x00476f70 read it as (int) (measured: read unsigned, their code changes)
    unsigned char WeatherActive;            // +0x00CC  StartWeather 1; ProcessCloud 0 when it ends
    unsigned char LightningFlash;           // +0x00CD  LightningStrike 1; RealRender_World clears it
    char LightningIntensity;                // +0x00CE  LightningStrike picks it
    char WeatherCloudsOn;                   // +0x00CF  ProcessCloud 1 when the clouds are made, 0 when they end
    char WeatherChanging;                   // +0x00D0  StartWeather and StopWeather 1; ProcessCloud 0
    char WeatherStarting;                   // +0x00D1  StartWeather 1, StopWeather 0
    char WeatherType;                       // +0x00D2  1 rain, 2 snow; ProcessCloud
    char Unknown00D3;                       // +0x00D3  no access found
    short WeatherFade;                      // +0x00D4  StartWeather 0; ProcessCloud steps it to 0x100
    unsigned char Unknown00D6[0x2];         // +0x00D6  no access found
    float FogStartStep;                     // +0x00D8  ProcessCloud subtracts it from FogStart each step
    float FogEndStep;                       // +0x00DC  ProcessCloud's step for FogEnd
    unsigned int NextLightningTime;         // +0x00E0  LightningStrike returns until the timer passes it
    unsigned char Unknown00E4[0x4];         // +0x00E4  no access found
    unsigned int NextWeatherFadeTime;       // +0x00E8  ProcessCloud returns until the timer passes it
    int RainActive;                         // +0x00EC  do_rain and ProcessCloud
    int SnowActive;                         // +0x00F0  do_snow and ProcessCloud
    int SnowSprite;                         // +0x00F4  do_snow: t3dGetPointerFromDictionary("I_SNOWFLAKESPRITE")
    int RainRingSprite;                     // +0x00F8  do_rain: I_RAINRINGSPRITE
    int RainCloudDefinition;                // +0x00FC  do_rain defines RAIN_CLOUD
    int RainCloud;                          // +0x0100  ProcessCloud creates it from RainCloudDefinition
    int RainWCloudDefinition;               // +0x0104  do_rain defines RAINW_CLOUD
    int RainWCloud;                         // +0x0108  ProcessCloud creates it
    int RainSCloudDefinition;               // +0x010C  do_rain defines RAINS_CLOUD
    int RainSCloud;                         // +0x0110  ProcessCloud creates it
    int SnowCloudDefinition;                // +0x0114  do_snow defines SNOW_CLOUD
    int SnowCloud;                          // +0x0118  ProcessCloud creates it
    int SnowWCloudDefinition;               // +0x011C  do_snow defines SNOWW_CLOUD
    int SnowWCloud;                         // +0x0120  ProcessCloud creates it
    int SnowSCloudDefinition;               // +0x0124  do_snow defines SNOWS_CLOUD
    int SnowSCloud;                         // +0x0128  ProcessCloud creates it
    int BloodCloud;                         // +0x012C  SpurtBloodOnDag creates it once
    int NearbyActorsTime;                   // +0x0130  RealRender_World refreshes NearbyActors after 0xfa ms
    int NearbyActorCount;                   // +0x0134  s3dGetWorldVisibleActorList's result
    int Unknown0138;                        // +0x0138  RealRender_World, StopWorldDisplay and CleanUpDDraw free it with t3dFreeMemory if non-zero, but nothing stores non-zero: no meaning shown
    char Unknown013C[0x2710];               // +0x013C  only ever cleared (the ctor's memset of 10000 bytes); no reader
    short Unknown284C;                      // +0x284C  only ever cleared; no reader
    unsigned char Unknown284E[0x2];         // +0x284E  no access found
    int Unknown2850;                        // +0x2850  only ever cleared; no reader
    int TorchLight;                         // +0x2854  InitCommonLights defines "torch"; CreateLight picks it by light type
    int MagicTorchLight;                    // +0x2858  "magtorch"
    int SmallLanternLight;                  // +0x285C  "smlantern"
    int LargeLanternLight;                  // +0x2860  "lglantern"
    int SmallMagicLight;                    // +0x2864  "smmagic"
    int LargeMagicLight;                    // +0x2868  "lgmagic"
    int CandleLight;                        // +0x286C  "candle"
    int RedLight;                           // +0x2870  "redLight"
    int BlueLight;                          // +0x2874  "blueLight"
    int LastPerfStat;                       // +0x2878  RealRender_World compares and stores connection_get_perf_stats [0]
    int Unknown287C;                        // +0x287C  the ctor stores 0x40800000 (4.0f) only; no reader
    int Unknown2880;                        // +0x2880  the ctor stores 0x40000000 (2.0f) only; no reader
    int Unknown2884;                        // +0x2884  the ctor stores 0x40400000 (3.0f) only; no reader
    char Indoors;                           // +0x2888  SetupEmitterEnvironment sets it while the actor's scaled ambient is below 0.48 (Mac EmitterSetIndoors)
    unsigned char Unknown2889[0x3];         // +0x2889  no access found
    int Hwnd;                               // +0x288C  the ctor stores the window; t3dCreateWorld arg 0; t3dInitializeDevice arg 1
    float FieldOfView;                      // +0x2890  t3dSetCameraLens field of view; ctor 110.0; renderDoll saves it and sets 86.0
    float Unknown2894;                      // +0x2894  the ctor stores 1.25f only; no reader (the lens call computes its own)
    int Unknown2898;                        // +0x2898  only ever cleared; no reader
    float HitherClip;                       // +0x289C  t3dSetCameraLens hither; ctor 1.0
    unsigned char Unknown28A0[0x400];       // +0x28A0  no access found
    int Palette;                            // +0x2CA0  t3dDestroyPalette; t3dSetRenderContextRGBModel
    int WorldDisplayStarted;                // +0x2CA4  is_3dON; StartWorldDisplay; Zeal
    int DirectDrawInitialized;              // +0x2CA8  InitDDraw 1; the dtor runs CleanUpDDraw while set
    int ParticleSystemOn;                   // +0x2CAC  is_ParticleSystemON returns it; InitDDraw
    // Left on purpose (measured): RenderWindowLeft .. RenderWindowBottom are the camera render window (left, top, right,
    // bottom, set from the screen rect), and OffsetRenderWindow and UpdateCameraAfterModeSwitch pass &RenderWindowLeft to
    // t3dSetCameraRenderWindow as the whole rect; our code never indexes or steps that pointer. As one member (an unnamed struct
    // RenderWindow { Left, Top, Right, Bottom }) those two compile the same, but EQ_CharCreateS::EQ_CharCreateS 0x0043fdd4, which
    // includes this header, compiles to other code of the same 0xD11 bytes. A struct named tagRECT would collide with the files that
    // define their own tagRECT and include this header (0x0043fdd4 is one), and a CXRect member would run CXRect's constructor in
    // CDisplay's.
    int RenderWindowLeft;                   // +0x2CB0  OffsetRenderWindow; the camera render window
    int RenderWindowTop;                    // +0x2CB4  OffsetRenderWindow
    int RenderWindowRight;                  // +0x2CB8  OffsetRenderWindow
    int RenderWindowBottom;                 // +0x2CBC  OffsetRenderWindow
    int CollisionSphere;                    // +0x2CC0  t3dCreateSphere(1.0) / t3dDestroySphere
    float CollisionSphereRadius;            // +0x2CC4  StartWorldDisplay 1.0; GetFloorHeight subtracts it
    int MyLightDefinition;                  // +0x2CC8  StartWorldDisplay defines light "mylight01"
    ReferenceList* ZoneList;                // +0x2CCC  the ctor LocalAllocs it (0x10) and inits it like the other two lists; t3dGetZonesContainingWorldXYZPosition fills it; GetEnvironment and MovePlayer walk it; the dtor frees it
    ReferenceList VisibleReferenceList;     // +0x2CD0  GetNearestPlayerInView / GetNearestActorTag fill it and read VisibleReferenceList.List; Zeal
    char Unknown2CE0;                       // +0x2CE0  the ctor stores -1 only; no reader
    char Unknown2CE1;                       // +0x2CE1  the ctor stores 0 only; no reader
    char Unknown2CE2;                       // +0x2CE2  the ctor stores -1 only; no reader
    char Unknown2CE3;                       // +0x2CE3  the ctor stores 0 only; no reader
    int LastBMInfo;                         // +0x2CE4  LoadOverlay stores each t3dDefineBMInfo result; loadGrassObjects
    unsigned char Unknown2CE8[0x24];        // +0x2CE8  no access found
    char WorldLoaded;                       // +0x2D0C  StartWorldDisplay 1; StopWorldDisplay tests and clears it
    char AnimationIsKeyEvent[0x4F];         // +0x2D0D  InterruptCurrentAnimation 0x004db2ba tests [v]; the ctor sets the key-event animations
    char AnimationIsAttack[0x4F];           // +0x2D5C  PlayAnimationTrack2; the ctor sets the attack animations
    char AnimationIsMovement[0x4F];         // +0x2DAB  PlayAnimationTrack2; the ctor sets the movement animations
    unsigned char Unknown2DFA[0x2];         // +0x2DFA  no access found
    int SunLightDefinition;                 // +0x2DFC  StartWorldDisplay; t3dSetLightDefinitionColorIntensityList; SetSunLight
    int SunLight;                           // +0x2E00  t3dCreateLight result
    int SunDirectionalLight;                // +0x2E04  t3dCreateDirectionalLight result; t3dAddDirectionalLightToRegion
    int NameFont;                           // +0x2E08  s3dCreateFontTexture result; ChangeDagStringSprite argument 1
    int InfravisionOn;                      // +0x2E0C  TurnInfravisionEffectOff; SwapHead / SwapFace / CreatePlayerActor apply the colour while set
    // Left on purpose: InfravisionRed / Green / Blue are the colour SwapNPCMaterials, SwapFace, SwapHead, CreatePlayerActor
    // and TurnInfravisionEffectOn 0x004b150d pass to SetPlayerConstantAmbient 0x004b1596 as a T3D_RGB* (8 calls, (T3D_RGB*)&InfravisionRed). T3D_RGB is the
    // t3d engine's colour type: SetPlayerConstantAmbient's link name carries it (name_va.txt) and hands it on to s3dSetSkinAmbientLight,
    // but no file of ours defines it, so the three bytes are passed by the first one's address. Their order is the type's name (R, G, B);
    // TurnInfravisionEffectOff's local copy of the type uses the same order.
    char InfravisionRed;                    // +0x2E10  first byte of the T3D_RGB passed to SetPlayerConstantAmbient; ctor 0
    char InfravisionGreen;                  // +0x2E11  second byte; ctor 0
    char InfravisionBlue;                   // +0x2E12  third byte; ctor 0x64
    unsigned char Unknown2E13[0x1];         // +0x2E13  no access found
    char AnimationLabels[0x4F][0x14];       // +0x2E14  InitAnimationPrefixes 0x004d7a21 fills entries 0..0x4E; PlayAttachmentAnimationTracks 0x004d9e71, IsSocialAnimation 0x004d92ad
    unsigned char SpecialEnvironment;       // +0x3440  SetSpecialEnvironment 1, SetGenericEnvironment 0
    unsigned char Unknown3441[0x3];         // +0x3441  no access found
};

// An alias, so the link name stays g_0x007f9510; the global is declared once at the end of this header (extern "C" CDisplay* g_0x007f9510).
#define g_pDisplay g_0x007f9510   // 0x007f9510  new CDisplay

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CDisplay* g_0x007f9510;   // g_pDisplay

// One camera view's settings: Zeal's Cam ("the camera info array starts at 0x00799688 with [6] entries of 0x1C each").
// camera_view (0x0063BE68) picks the entry; default_cameras 0x004a3b4b fills all six, DoCamAi 0x004db384 turns the current one into the t3d camera.
struct Cam {   // 0x1C bytes
    float zoom;          // +0x00  Zeal's name: the distance from the player (DoCamAi keeps it in 2 .. 200; the mouse wheel changes it)
    float heading;       // +0x04  Zeal's name
    float height;        // +0x08  Zeal's name (DoCamAi keeps it in 0 .. 30)
    float autoHeading;   // +0x0C  ours (Zeal: unk3): 0 = the camera takes the player's heading, otherwise DoCamAi turns it toward the player
                         //        (default_cameras 0x004a3b4b, CFacePick::Activate 0x0041a316 / Deactivate 0x0041a3e6 and SetCCreateCamera 0x0049fa4e store 0.001; the mouse wheel takes 2.0 off camera 2's)
    float pitch;         // +0x10  Zeal's name; 0.001 = DoCamAi pitches it toward the player
    float viewAngle;     // +0x14  ours (Zeal: unk5): ToggleView and PrepareForRepop pass it to SetViewAngle; DoPassageOfTime adds drunkenness
    char  userTurns;     // +0x18  ours (Zeal: unk6): on views 3 and up, set = the mouse (procMouse) and the turn keys (ProcessControls) turn it
};                       //        (the three bytes after it are the type's alignment)
// The six cameras, through the first one's datum; the data places each field as a global of its own (0x0079968C, 0x00799698 ...),
// which stay as the placement definitions. Each user declares the base itself, as extern "C" Cam g_0x00799688[] (declared as a
// scalar, DoCamAi's code changes; measured). A type here renumbers MainThread's EH temps: scope_tables.txt pins the new one.
#define g_Cameras ((Cam*)&g_0x00799688)   // 0x00799688  Cam[6]: Zeal's camera

#endif // CDISPLAY_H
