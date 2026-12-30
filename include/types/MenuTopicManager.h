// MenuTopicManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "NiPoint3.h"

class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSScene;
class MenuOpenCloseEvent;
class NiPoint3;
struct PositionPlayerEvent;
class TESObjectREFR;
class TESTopicInfo;

class MenuTopicManager : public BSTSingletonSDM<MenuTopicManager,BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<MenuOpenCloseEvent>, public BSTEventSink<PositionPlayerEvent>
{
public:
    virtual ~MenuTopicManager();
    void ClearData();
    bool Initialize(TESObjectREFR *, bool, TESTopicInfo *, bool);
    bool IsCraftingMenuOpen();
    void SetCanSkip(bool);
    void TryToInterruptDialogueLine(int);
    void SetOutofDialogueMenuTimer(float);
    void UpdateOutofDialogueMenuTimer();
    TESObjectREFR *GetActorIsInDialogue();
    void OnMenuButtonPress(int);
    void UpdateSpeaker();
    void SetSpeaker(TESObjectREFR *);
    void SetLastSpeaker(Actor *);
    bool GetSpeakerAsActor(Actor *&);
    void SpeakerShutMenu(TESObjectREFR *, BGSScene *, bool);
    void ComputeCenterPoint();
    NiPoint3 QCenterPoint();
    void SaveGame(BGSSaveGameBuffer *);
    void FinishLoadGame(BGSLoadGameBuffer *);
    void ResetInputLayer();

    __declspec(align(4)) uint8_t hSpeaker[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x14
    __declspec(align(4)) uint8_t hLastSpeaker[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x18
    __declspec(align(8)) uint8_t pInputLayer[0x8];   // BSTSmartPointer<BSInputEnableLayer,BSTSmartPointerIntrusiveRefCount>, 0x20
    float fReLookTimer;   // 0x28
    float fNotInMenuTimer;   // 0x2c
    float fRestartMenuOnFocus;   // 0x30
    float fMenuStart;   // 0x34
    float fButtonShowTimer;   // 0x38
    NiPoint3 CenterPoint;   // 0x3c
    unsigned int uiNumRefsInScene;   // 0x48
    bool bMenuOpen;   // 0x4c
    bool bShutMenu;   // 0x4d
    bool bCanSkip;   // 0x4e
    bool bShuttingDown;   // 0x4f
    bool bMenuSlow;   // 0x50
    bool bDoneFOV;   // 0x51
    bool bLeaveMenuOpen;   // 0x52
    bool bShowhelpbutton;   // 0x53
    bool bNeedEnterDialogueAction;   // 0x54
    bool bAllowInput;   // 0x55
    bool b3rdPersonCameraReady;   // 0x56
    bool bSpeechChallengeAlwaysSucceed;   // 0x57
    bool bSpeechChallengeAlwaysFail;   // 0x58
    bool overSceneActor;   // 0x59
    bool bForceCameraRotationonStart;   // 0x5a

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetDialogueMenuOpen(bool);
    void SetDialogueMenuSlow(bool);
    void ResetLookTimer();
    bool StopRotation();
    void StartCamera();
    void StopCamera();
    void LoadGame(BGSLoadGameBuffer *);
    void Revert(BGSLoadGameBuffer *);
    bool QLeaveOpen();
    bool QReady3rdPersonCamera();
    void SetReady3rdPersonCamera(bool);
    void SetForceCameraRotation(bool);
};   // 0x60
