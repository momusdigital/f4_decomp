// BGSCameraShot: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "shared/TESCondition.h"
#include "types/TESImageSpaceModifiableForm.h"
#include "types/TESModel.h"

class NiAVObject;
class NiPoint3;
class TESFile;
class TESObjectREFR;

class BGSCameraShot : public TESForm, public TESModel, public TESImageSpaceModifiableForm
{
public:
    // src: PC_PDB_2019
    enum CAM_ACTION
    {
        CA_SHOOT,
        CA_FLY,
        CA_HIT,
        CA_ZOOM,
        CA_COUNT,
    };

    // src: PC_PDB_2019
    enum CAM_USER
    {
        CAM_NONE,
        CAM_VATS,
        CAM_DIALOGUE,
    };

    // src: PC_PDB_2019
    enum CAM_OBJECT
    {
        CO_ATTACKER,
        CO_PROJECTILE,
        CO_TARGET,
        CO_LEAD_ACTOR,
        CO_COUNT,
    };

    virtual ~BGSCameraShot();
    virtual bool Load(TESFile *);
    void InitCamera(TESObjectREFR *, TESObjectREFR *, float, int, float, float);
    bool IsInitialized() const;
    void FreeCamera();
    void SetCameraLocation(NiAVObject *);
    void SetCameraTarget(NiAVObject *);
    void SetCameraLocationRef(TESObjectREFR *);
    void SetCameraTargetRef(TESObjectREFR *);
    void Update(float, NiPoint3);
    NiPoint3 GetTargetPos();
    NiAVObject *GetLocationNode() const;
    NiAVObject *GetTargetNode() const;
    NiAVObject *GetImagespaceTarget() const;

    __declspec(align(8)) uint8_t Data[0x40];   // BGSCameraShot::CAMERA_SHOT_DATA, 0x60
    TESCondition Conditions;   // 0xa0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float GetPlayerTimeMult() const;
    float GetTargetTimeMult() const;
    int GetTargetObject() const;
    bool GetPosFollowsTarget() const;
    bool GetRotFollowsTarget() const;
    bool GetNoTracer() const;
    bool GetStartAtTimeZero() const;
    bool GetKeepLocationSpring() const;
    bool GetKeepTargetSpring() const;
    float GetTargetPercentBetweenActors() const;
    static const NiPoint3 &QCurrentCameraPos();
    static float QCurrentLocationSpring();
    static float QCurrentLocationPitchSpring();
    static float QCurrentTargetSpring();
    static const NiPoint3 &QLocationRadiusAdjustment();
    static const NiPoint3 &QRotationOffset();
    static void ResetContext();
    static void ResetPath();
    static void SetEnableFOVChange(bool);
};   // 0xa8
