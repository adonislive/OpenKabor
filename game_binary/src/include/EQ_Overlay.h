// EQ_Overlay.h -- shared class header.
// Base of the old-UI screens (EQ_Main2..18, EQ_CharSelS, EQ_DragItem, EQ_HSlider, ...).
// Vtable 0x005e7818 has 4 slots (read from the binary); slot names from the Mac binary's vtable
// (__ZTV10EQ_Overlay: ProcessButton, Activate, Deactivate, dtor). Other member names: the callgraph's
// class-qualified names or, where Mac or PPC names the member, theirs (each declaration's comment says which);
// signatures: the definitions'. Fields from our code.
#ifndef EQ_OVERLAY_H
#define EQ_OVERLAY_H

class EQ_Button;

class EQ_Overlay {   // vtable 0x005e7818 (4 slots)
public:
    EQ_Overlay();                                          // 0x0046a075
    virtual void ProcessButton(short a, short b);          // slot 0: the binary stores 0x004d0c0e here = EQ_PC::CheckSkillImprove (an EQ_PC function); slot name from the Mac vtable
    virtual void Activate();                                // slot 1: 0x0046a4ef (Mac name); void: EQ_TextIO's override 0x0049992a returns nothing; eax = 1 here is the cached constant (10 B identical)
    virtual void Deactivate();                             // slot 2: 0x0046a4f9
    virtual ~EQ_Overlay();                                 // slot 3: 0x0046a0a8 (scalar deleting dtor 0x0046a08c)
    void draw(int param);                                  // 0x0046a0cc
    void drawExplicit(int drawMode, int destRect, int* srcRect);   // 0x0046a109
    void UpdatePartyVitals(int a, int b, int c);           // 0x0046a14b
    void drawPartial(int a, int b, int c, int d);          // 0x0046a173 (Mac drawPartial(T3D_tagOVERLAY*, tagRECT*, tagRECT*, int))
    EQ_Button* GetButton(short id);                        // 0x0046a19a the button with that Id, or 0 (Mac's and PPC's name; ours: FindOverlayElementById)
    void load(int active, int overlayId);                  // 0x0046a1b6
    int HighestButton(EQ_Button* btn, int* pt);            // 0x0046a1ef 0 when a higher-priority button also takes the click at pt (PPC's name; ours: CheckButtonPriorityConflict)
    int MouseUp(short mouseButton, short mouseX, short mouseY);  // 0x0046a224
    void AddImage(short index, int imageId, int* rect);    // 0x0046a2e4 (Mac's and PPC's name; ours: RegisterOverlayElement.; does not use this; element array 0x0079541c)
    void add_overlay_element(short elemId, int* rect, short upImage, short downImage, short state, short mode, short prio);  // 0x0046a359
    void AddButton(short elemId, int* rect, short upImage, short downImage, short state, short mode);   // 0x0046a401
    void DelButtons();                                     // 0x0046a4a6
    void TileRect(short idx, int* rect);                   // 0x0046a4fe (PPC's name; ours: CalculateOverlayElementRect)
    int GetPrivateProfileWindowValue(char* section, char* key, int defaultVal);               // 0x0046a53e (PPC's name; ours: GetConfigIntValueWithDefault.: member calls at all 278 sites; does not use this)
    void WritePrivateProfileWindowValue(char* section, char* key, int value);                 // 0x0046a5ac (Mac EQ_Overlay::WritePrivateProfileWindowValue; member calls at all 19 sites)
    void loadOverlay(int, int);                            // 0x0046ac63
    void LoadOverlayIfUsingOldUI(int, int);                // 0x0046be33
    int IsActive();                                        // 0x0049cdab

    int   OverlayHandle;       // +0x04  the T3D overlay: load stores it, draw passes it; the dtor hands it to CDisplay when OwnsHandle
    int   FrameFlip;           // +0x08  RealRender_World flips it each frame; EQ_Main alternates its blinking work on it
    int   NeedsFullRedraw;     // +0x0C  Activate 1; RealRender_World clears it; EQ_Main redraws every widget while set
    int   Active;              // +0x10  IsActive returns it (Activate 1, Deactivate 0)
    int   SourceRect[4];       // +0x14  the overlay's rect in its bitmap (draw's tagRECT)
    int   DestRect[4];         // +0x24  where it is drawn on screen (draw's tagPOINT; MouseUp's hit test; EQ_Bag moves it)
    char  ResourceFile[0x1E];  // +0x34  load passes it to LoadOverlay (CDisplay 0x004a9756; the ctors store "Overlays.t3d")
    char  BitmapFile[0x1E];    // +0x52  load passes it to LoadOverlay (the ctors store the .bmp, e.g. "main1.bmp")
    EQ_Button* Buttons;        // +0x70  the button list (AddButton links them through EQ_Button::Next)
    int   Unknown074;          // +0x74  unknown: only the ctor stores it (0); nothing reads it
    int   IgnoreBounds;        // +0x78  MouseUp skips the DestRect test while set (subclass ctors store it)
    int   OwnsHandle;          // +0x7C  1 when load created the handle; the dtor closes it only then
};                             // 0x80 bytes

#endif // EQ_OVERLAY_H
