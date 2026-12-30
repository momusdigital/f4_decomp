// VATSCameraContext: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "Actor.h"
#include "BSSimpleList.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

class BGSCameraPath;
class BGSCameraShot;
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstanceRB;
class Projectile;
class VATSCommand;

class VATSCameraContext
{
public:
    void ClearContext();
    void UpdateCurrentCameraAction(const VATSCommand &, int, const NiPointer<Projectile> &, const NiPointer<Projectile> &);
    void StartCameraImagespaceMod();
    static float ScaleByPlayerMult(float, const BGSCameraShot &, bool);
    void InitializeCamera(const VATSCommand &, const NiPointer<Actor> &, const NiPointer<TESObjectREFR> &, const NiPointer<Projectile> &, const NiPointer<Projectile> &);
    bool UseNextCamera();

    BGSCameraPath *pForceCameraPath;   // 0x0
    BGSCameraPath *pCameraPath;   // 0x8
    BSSimpleList<BGSCameraShot *> *pCameraList;   // 0x10
    BGSCameraShot *pCamera;   // 0x18
    ImageSpaceModifierInstanceForm *pImagespaceMod;   // 0x20
    ImageSpaceModifierInstanceRB *pTransitionImagespaceMod;   // 0x28
    int eCameraAction;   // 0x30
    __declspec(align(8)) uint8_t spCameraCommand[0x8];   // BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>, 0x38
    __declspec(align(8)) uint8_t spPreviousCommand[0x8];   // BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>, 0x40
    float fCameraTimer;   // 0x48
    float fCameraMinTimer;   // 0x4c
    float fDynamicCamCutTime;   // 0x50
    float fDynamicCamShotTimer;   // 0x54
    float fDynamicCamActionTime;   // 0x58
    float fDynamicCamIntroTime;   // 0x5c
    float fDynamicCamOutroTime;   // 0x60
    float fNextHitFrameSec;   // 0x64
    bool bAdvanceCameraShot;   // 0x68
    bool bHasFollowCamera;   // 0x69
    bool bHasHitCamera;   // 0x6a
    bool bDynamicCameraTimes;   // 0x6b
    bool bCalculateHitFrame;   // 0x6c
    bool bForce1stPerson;   // 0x6d
    bool bCameraPathFinished;   // 0x6e
    NiPoint3 DollyStartingPos;   // 0x70
    float fDollyStartTime;   // 0x7c
    float fDollyPercentage;   // 0x80
    float fDollyTime;   // 0x84
    bool bDollyToNewPos;   // 0x88
    bool bPlayCameraZoomSounds;   // 0x89

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ClearCamera();
    void StartPlayback();
    void EndPlayback();
    static float ScaleByInversePlayerMult(float, const BGSCameraShot &, bool);
    BGSCameraShot *GetNextCamera(BGSCameraShot *);
};   // 0x90
