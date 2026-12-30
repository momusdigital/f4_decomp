// Projectile: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "TESObjectREFR.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/QueuedFile.h"
#include "shared/TESObjectWEAP.h"

class Actor;
class ActorCause;
class BGSDecalGroup;
class BGSExplosion;
class BGSImpactData;
class BGSImpactDataSet;
class BGSLoadFormBuffer;
class BGSMaterialType;
class BGSProjectile;
class BGSSaveFormBuffer;
class BSMagicShaderParticles;
class CFilter;
class EffectSetting;
class Explosion;
class MagicCaster;
class MagicItem;
class NiAVObject;
class NiLight;
class NiMatrix3;
class NiNode;
class NiPoint3;
class NiPoint3A;
class ProjectileLaunchData;
class TESAmmo;
class TESBoundObject;
class TESFaction;
class TESObjectREFR;
class bhkNPCollisionObject;
class bhkPickData;
class bhkWorld;
class hknpAllHitsCollector;
struct hknpBodyId;
struct hknpCollisionResult;
class hknpShape;

class BGSEquipIndex;
class Projectile : public TESObjectREFR
{
public:
    virtual ~Projectile();
    virtual bool IsMissileProjectile() const;
    virtual bool IsGrenadeProjectile() const;
    virtual bool IsFlameProjectile() const;
    virtual bool IsBeamProjectile() const;
    virtual bool IsFogProjectile() const;
    virtual bool IsBarrierProjectile() const;
    virtual void OnKill();
    virtual void Process3D();
    virtual void PostLoad3D(NiAVObject *);
    virtual void UpdateImpl(float);
    virtual bool ProcessImpacts();
    virtual void Update3D();
    virtual bool IsMine() const;
    virtual float GetPowerSpeedMult() const;
    virtual float GetWeaponSpeedMult() const;
    virtual bool GetStopMainSoundAfterImpact() const;
    virtual void ReportHavokDeactivation();
    virtual bool TurnOff(Actor *, bool);
    virtual bool IsPermanent();
    virtual float GetGravity() const;
    virtual void CleanUpPointersOnDisable();
    virtual bool RunTargetPick();
    virtual bool GetKillOnCollision() const;
    virtual bool ShouldBeLimited() const;
    virtual bool TargetsWholeBody() const;
    virtual bool GetAllowMovement() const;
    virtual unsigned int GetCollisionGroup() const;
    virtual hknpShape *GetCollisionShape();
    virtual void InitializeImpl();
    virtual void Relaunch();
    virtual void AddImpact();
    virtual bool HandleHits(const hknpAllHitsCollector &, const NiPoint3 &, const NiPoint3 &);
    virtual void OnEnterTrigger();
    virtual void AddInitialVelocity();
    virtual void Handle3DLoaded();
    virtual bool ShouldUseDesiredTarget();
    static Projectile *SpawnProjectileInInventory(BGSProjectile *, TESObjectREFR *, TESObjectREFR *, const BGSObjectInstanceT<TESObjectWEAP> &);
    static bool SetOriginAndDirection(ProjectileLaunchData &);
    void Kill();
    void Initialize();
    void Init3D();
    virtual void InitHavok();
    virtual NiAVObject *Load3D(bool);
    virtual void Set3D(NiAVObject *, bool);
    bool HavokDetached() const;
    void UpdateInstant();
    void UpdateInInventory();
    bool IsRune() const;
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void FinishLoadGame(BGSLoadFormBuffer *);
    virtual void Revert(BGSLoadFormBuffer *);
    BGSProjectile *GetProjectileBase() const;
    void SetProjectileOrientation(const NiMatrix3 &);
    float GetDistanceDamageMult(TESObjectREFR *) const;
    float GetTotalDamage() const;
    void GetDesiredTargetWorldLoc(Actor *, NiPoint3 &);
    float GetExplosionTimer() const;
    float GetSpeed() const;
    virtual void SetActorCause(ActorCause *);
    void *GetImpactData() const;
    void *GetImpactData(TESObjectREFR *);
    bool IsFlagSet(unsigned __int64) const;
    void SetFlag(unsigned __int64, bool);
    bool GetImpactProcessed() const;
    void AttachLight();
    void TurnOffTracer();
    void TurnOffParticles(bool);
    static void GetConeEndpoints(NiPoint3 *, int, const NiPoint3 &, float, float, float, float, float);
    static NiAVObject *PickSceneGraph(NiAVObject *, const NiPoint3 &, const NiPoint3 &, float &, bool);
    static bool PickSceneGraph(bhkPickData &, NiAVObject *, bool, bool);
    bool TestProjectileInTriggerZone();
    bool FindBlastNodes(NiAVObject *, NiPoint3 &);
    bool GetMineReactsToTarget(Actor *, Actor *, TESFaction *);
    static bool ProcessTargetPick(bhkPickData &, Projectile *);
    int QCastingSource() const;
    MagicCaster *DetermineMagicCaster() const;
    void SetPosition(const NiPoint3 &);
    void SetHeading(float);
    void SetLooking(float);
    bool ApplyGravity(const NiPoint3 &, float);
    void RemoveImpacts();
    void CalcVelocityVector();
    NiAVObject *GetFireNode() const;
    bool GetFireNodePos(NiPoint3 &) const;
    void ApplyDecals(const NiPoint3 &, const NiPoint3 &, unsigned int, bool, BGSImpactData *, BGSDecalGroup *, bool, void *);
    BGSImpactDataSet *GetImpactDataSet();
    BGSMaterialType *GetMaterialAtImpact(TESObjectREFR *, const NiPoint3 &, CFilter, hknpBodyId, unsigned int, NiNode *, int);
    BGSMaterialType *GetMaterialAtImpact(TESObjectREFR *, const NiPoint3 &, const hknpCollisionResult &, NiNode *, int);
    static void PreCacheCollisionShapes();
    static void FreeCachedCollisionShapes();
    void GetCollisionFilter(CFilter &) const;
    int GetCollisionLayer() const;
    void Move(const NiPoint3 &, const NiPoint3 &);
    void Move(const NiPoint3 &);
    void Move(float);
    void AimProjectile();
    void AimAtPoint(const NiPoint3 &);
    void Do3DLoaded();
    void InitializeFromLaunch(const ProjectileLaunchData &);
    TESBoundObject *HandleAmmoRefLaunch(const ProjectileLaunchData &);
    void DropRef();
    static bool IsValidImpact(TESObjectREFR *, const CFilter, Projectile *, hknpBodyId);
    bool HandleSpellCollision(TESObjectREFR *, const NiPoint3 &, const NiPoint3 &, const int, const unsigned int);
    void CastSpell(TESObjectREFR *, const NiPoint3 &, float, float);
    bool CheckTriggerBox(TESObjectREFR *, int);
    void Sync3DWithReference(bool, bool, NiAVObject *);
    void GetRotation(NiMatrix3 &, NiAVObject *);
    void SpawnCollisionEffects(TESObjectREFR *, const NiPoint3 &, const NiPoint3 &, unsigned int, bool, void *);
    void ApplyImpactForce(const NiPoint3 &, const NiPoint3 &, hknpBodyId);
    Explosion *CheckExplosion(float);
    bool CheckExplosionProximity();
    void ComputeCastInfo(const bhkWorld &, NiPoint3A &, NiPoint3A &, CFilter &) const;
    void StartCountdownSound();
    BGSExplosion *QExplosion() const;
    bool Check3DLoaded();
    bool GetProjectileArtReady();
    void RequestArt();

    __declspec(align(8)) uint8_t ImpactsA[0x18];   // BSTArray<Projectile::ImpactData,BSTArrayHeapAllocator>, 0x110
    NiTransform kFollowOffset;   // 0x130
    NiPointer<bhkNPCollisionObject> spCollisionObject;   // 0x170
    NiPointer<TESObjectREFR> spDroppedRefr;   // 0x178
    NiPoint3 MovementDirection;   // 0x180
    NiPoint3 Velocity;   // 0x18c
    NiPointer<NiLight> spLight;   // 0x198
    NiPointer<ActorCause> spActorCause;   // 0x1a0
    __declspec(align(4)) uint8_t hShooter[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x1a8
    __declspec(align(4)) uint8_t hDesiredTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x1ac
    BSSoundHandle hSndHandle;   // 0x1b0
    BSSoundHandle hSndCountdown;   // 0x1b8
    BGSExplosion *pExplosion;   // 0x1c0
    MagicItem *pSpell;   // 0x1c8
    int eCastingSource;   // 0x1d0
    EffectSetting *pAVEffect;   // 0x1d8
    NiPointer<QueuedFile> spProjectileDBFiles;   // 0x1e0
    __declspec(align(8)) uint8_t hMuzzleFlashDBHandle[0x8];   // BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo, 0x1e8
    NiPointer<NiNode> spMuzzleFlashArt;   // 0x1f0
    BSMagicShaderParticles *pParticles;   // 0x1f8
    int eTargetLimb;   // 0x200
    NiPointer<NiAVObject> spTargetLimbObj;   // 0x208
    NiAVObject *pClonePoolKey;   // 0x210
    float fPower;   // 0x218
    float fSpeedMult;   // 0x21c
    float fRange;   // 0x220
    float fAge;   // 0x224
    float fDamage;   // 0x228
    float fAlpha;   // 0x22c
    float fExplosionTimer;   // 0x230
    float fBlinkTimer;   // 0x234
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;   // 0x238
    TESAmmo *pAmmoSource;   // 0x248
    BGSEquipIndex EquipIndex;   // 0x250
    float fDistanceMoved;   // 0x254
    float fMovementDelta;   // 0x258
    float fScale;   // 0x25c
    unsigned __int64 uiFlags;   // 0x260
    bool bArtRequested;   // 0x268
    bool bAnimationsLoaded;   // 0x269

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Reset();
    TESAmmo *QAmmoSource() const;
    BGSEquipIndex QEquipIndex() const;
    void SetCollisionController(bhkNPCollisionObject *);
    bhkNPCollisionObject *QCollisionController() const;
    void DetachLight();
    bool IsEditorCreated() const;
    MagicItem *QSpell() const;
    void GetPosition(NiPoint3A &);
    void HandleNew3D(NiAVObject *);
    bool ShouldBeRemoved() const;
    void SetClonePoolKey(NiAVObject *);
    void CombatHit(Actor *);
    void SetMovementDelta(const NiPoint3 &, bool);
    void SpawnMuzzleFlash();
    bool HasMuzzleFlash() const;
    bool GetMuzzleFlashReady();
    static void AnimationsLoadedCallback(void *);
};   // 0x270
