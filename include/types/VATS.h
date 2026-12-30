// VATS: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "Actor.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "NiAVObject.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

class Actor;
class ActorMagicCaster;
class BGSCameraPath;
class BGSCameraShot;
class BSLight;
class MagicItem;
class NiAVObject;
class NiPoint3;
class Projectile;
class ProjectileBeginUpdateEvent;
class ProjectileLaunchData;
class TESActionData;
struct TESDeathEvent;
class TESHitEvent;
class TESIdleForm;
class TESObjectREFR;
class TESObjectWEAP;
class VATSCommand;
class WeaponFiredEvent;

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class VATS : public BSTSingletonSDM<VATS,BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<WeaponFiredEvent>, public BSTEventSink<ProjectileBeginUpdateEvent>, public BSTEventSink<TESHitEvent>, public BSTEventSink<TESDeathEvent>
{
public:
    // src: PC_PDB_2019
    enum VATS_MODE_ENUM
    {
        VATS_MODE_NONE,
        VATS_PLAYBACK,
        VATS_MODE_COUNT,
    };

    virtual ~VATS();
    static void AimActorAtObject(Actor &, NiPointer<NiAVObject> &, bool);
    static bool IsValidForCritical(const VATSCommand &);
    static bool IsValidGoalLocation(const TESObjectREFR *, float &);
    void InitVATSActor(Actor *);
    void ClearVATSActors();
    int GetMode() const;
    void SetMode(int);
    float GetPlayerDamageTakenMult() const;
    unsigned int GetQueuedTargetCountUnique() const;
    void SetForce1stPerson(bool);
    void ProcessAttack(bool, TESObjectREFR *);
    void ProcessSpell(ActorMagicCaster &);
    void DoVATSPlayback(VATSCommand &, bool);
    void InitPlayerDeath();
    void QueueAction(VATSCommand &);
    void QuitVATSPlayback(bool, bool, bool);
    void Update();
    void GetTargetPos(NiPoint3 &) const;
    void SetFirstProjectile(const NiPointer<Projectile> &);
    void SetLastProjectile(const NiPointer<Projectile> &);
    void UpdateFollowCameraLocation(Projectile *);
    void SetForceCameraPath(BGSCameraPath *);
    void SetMagicTimeSlowdown(float, float);
    float GetPlayerUpdateMult() const;
    float GetTargetUpdateMult(const TESObjectREFR *) const;
    float GetUpdateMult(const TESObjectREFR *) const;
    void ClearCommandList();
    BGSCameraShot *GetCurrentCamera() const;
    bool CanActivateCriticals() const;
    void SetProjectileLaunchData(ProjectileLaunchData &, NiAVObject *);
    void DestroyVATSLight();
    void UpdateVATSLight(const NiPoint3 &, const NiPointer<TESObjectREFR> &);
    virtual int ProcessEvent(const TESDeathEvent &, BSTEventSource<TESDeathEvent> *);
    virtual int ProcessEvent(const TESHitEvent &, BSTEventSource<TESHitEvent> *);
    virtual int ProcessEvent(const ProjectileBeginUpdateEvent &, BSTEventSource<ProjectileBeginUpdateEvent> *);
    virtual int ProcessEvent(const WeaponFiredEvent &, BSTEventSource<WeaponFiredEvent> *);
    void FreeHeadAction();
    void SetupAttackerWarp(VATSCommand &);
    TESObjectREFR *PredictRangedAttackCollision(TESObjectREFR &, MagicItem *, int);
    void KillPredictionProjectile();
    bool CalculateProbableKillShot(Actor *);
    bool DoVATSRangedKillCamera(Actor *, Actor *, TESObjectWEAP *);
    void ClearCurrentCamera();
    void SetNextAttackAsCritical();
    void QueryCommandAction(Actor &, VATSCommand &, TESActionData &);

    __declspec(align(8)) uint8_t CommandsA[0x18];   // BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocat, 0x28
    int eMode;   // 0x40
    __declspec(align(8)) uint8_t rCameraContext[0x8];   // VATSCameraContext &, 0x48
    float fCastingAfterKillDelay;   // 0x50
    NiPointer<Projectile> spFirstProjectile;   // 0x58
    NiPointer<Projectile> spLastProjectile;   // 0x60
    float fFakeShotCounter;   // 0x68
    TESIdleForm *pMeleeAttack;   // 0x70
    NiPointer<BSLight> spVATSLight;   // 0x78
    int iKillCount;   // 0x80
    float fMagicTimeSlowdown;   // 0x84
    float fPlayerMagicTimeSlowdown;   // 0x88
    NiPointer<TESObjectREFR> spVATSTarget;   // 0x90
    NiPointer<Actor> spVATSAttacker;   // 0x98
    NiPointer<Actor> spStranger;   // 0xa0
    NiPointer<Projectile> spPredictionProjectile;   // 0xa8
    __declspec(align(8)) uint8_t spReloadCommand[0x8];   // BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>, 0xb0
    __declspec(align(8)) uint8_t spSightedCommand[0x8];   // BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>, 0xb8
    float fVATSPlaybackTimer;   // 0xc0
    float fVATSCommandTimer;   // 0xc4
    bool bProjectileNearTarget;   // 0xc8
    bool bApplyCritical;   // 0xc9
    bool bFirstAttackExecuted;   // 0xca
    bool bFirstAttackFired;   // 0xcb
    bool bReadyForShutdown;   // 0xcc
    bool bWantsStranger;   // 0xcd
    BSSpinLock kSpinLock;   // 0xd0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    float QPlaybackTimer() const;
    void RemoveLastCommand();
    float GetCurrentCameraTimer() const;
    float GetCurrentCameraMinTimer() const;
    void IncrementKillCount();
    bool ApplyCritical();
    void CreateVATSLight();
    void SaveGame(BGSSaveGameBuffer *);
    void LoadGame(BGSLoadGameBuffer *);
    bool CanPlayerStartVATS() const;
    void ExecuteCommandAction(Actor &, VATSCommand &, TESActionData &);
};   // 0xd8
