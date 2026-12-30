// Hazard: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

class ActorCause;
class BGSHazard;
class BGSSaveFormBuffer;
struct BSPackedTask;
class NiLight;
struct SpawnData;

class Hazard : public TESObjectREFR
{
public:
    virtual ~Hazard();
    static Hazard *Spawn(const SpawnData &);
    void Kill();
    void Initialize();
    void Update(float);
    virtual void SaveGame(BGSSaveFormBuffer *);
    BGSHazard *QHazardBase() const;
    virtual void SetActorCause(ActorCause *);
    void AttachLight();
    bool IsFlagSet(int) const;
    static void QueuedClear(const BSPackedTask &);
    bool GetHazardArtReady();
    void KillNow();
    bool CheckInit3D();

    __declspec(align(8)) uint8_t hHazardDBHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x110
    __declspec(align(4)) uint8_t hOwnerActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x118
    float fAge;   // 0x11c
    float fLifetime;   // 0x120
    float fTargetTimer;   // 0x124
    float fRadius;   // 0x128
    float fMagnitude;   // 0x12c
    BGSHazard *pHazard;   // 0x130
    NiPointer<NiLight> spLight;   // 0x138
    BSSoundHandle hSound;   // 0x140
    unsigned int uiFlags;   // 0x148

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void UpdateLight(float);
    void DetachLight();
    bool IsEditorCreated();
    bool IsPermanent();
    void HandleExpiredReference();
    void HandleInitializeHazard3D();
    void StartSounds();
    void FindTargets();
};   // 0x150
