// ScopeMenu: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/GameMenuBase.h"
#include "types/ImageSpaceModifierInstance.h"

class ButtonEvent;
class TESObjectWEAP;
class UIMessage;

class ScopeMenu : public GameMenuBase
{
public:
    virtual ~ScopeMenu();
    virtual int ProcessMessage(UIMessage &);
    virtual void AdvanceMovie(float, unsigned __int64);
    virtual void HandleEvent(const ButtonEvent *);
    void OnEnteringFade();
    void OnExitingFade();
    static void PlayIronSightsSound(const TESObjectWEAP &, int);

    __declspec(align(8)) uint8_t spFadeCallback[0x8];   // BSTSmartPointer<ScopeMenuUtil::FadeCallback,BSTSmartPointerIntrusiveRefCount>, 0xe0
    __declspec(align(8)) uint8_t spInputLayer[0x8];   // BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>, 0xe8
    NiPointer<ImageSpaceModifierInstance> spImageSpaceMod;   // 0xf0
    bool bWasIn3rdPerson;   // 0xf8
};   // 0x100
