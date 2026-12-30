// MagicCaster: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class ActiveEffect;
class Actor;
class BGSLoadFormBuffer;
class BGSProjectile;
class BGSSaveFormBuffer;
class CombatController;
class EffectItem;
class Explosion;
class MagicItem;
class MagicTarget;
class NiNode;
class NiPoint3;
class Projectile;
class TESBoundObject;
class TESObjectCELL;
class TESObjectREFR;
class bhkPickData;
class bhkWorld;
struct hknpCollisionResult;

class BSSoundHandle;
class MagicCaster
{
public:
    // src: PC_PDB_2019
    enum State
    {
        NO_SPELL,
        REQUEST,
        CHARGE,
        READY,
        CAST,
        RELEASE,
        FIND_TARGETS,
        ERR_SPELL_DISABLED,
        ERR_ALREADY_CASTING,
        ERR_CANNOT_CAST,
    };

    virtual ~MagicCaster();
    virtual void Update(float);
    virtual void CastSpellImmediate(MagicItem *, bool, TESObjectREFR *, float, bool, float, Actor *);
    virtual MagicTarget *FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem *);
    virtual bool CheckCast(MagicItem *, bool, float *, int *, bool);
    virtual TESObjectREFR *GetCasterStatsObject() const;
    virtual Actor *GetCasterAsActor() const;
    virtual TESObjectREFR *GetCasterObjectReference(Actor **) const;
    virtual NiNode *GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem *);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual int GetCastingSource() const;
    virtual bool GetIsDualCasting() const;
    virtual void SetDualCasting(bool);
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *);
    virtual void FinishLoadGame(BGSLoadFormBuffer *);
    virtual void PrepareSound(int, MagicItem *);
    virtual void AdjustActiveEffect(ActiveEffect *, float, bool);
    bool CastSpell(MagicItem *, TESObjectREFR *, bool);
    void CastAbility(MagicItem *, bool);
    void CastAddiction(MagicItem *, bool);
    void CastWornEnchantment(MagicItem *, TESBoundObject *, bool);
    bool ReleaseCast(TESBoundObject *, bool);
    void InterruptCast(bool);
    void FindTargets(const NiPoint3 &, Projectile *, TESObjectREFR *, float, float, bool, bool);
    void FindTargets(Explosion *, Projectile *);
    bool FindTargets(float, unsigned int &, TESBoundObject *, bool, bool);
    void ExplodeActor(Actor *, NiPoint3, EffectItem *);
    void ExplodeHitBody(const hknpCollisionResult *, bhkWorld *, NiPoint3, EffectItem *, float);
    bool CheckWillKill(TESObjectREFR *, MagicItem *);
    void SetCurrentSpell(MagicItem *);
    float GetCurrentSpellCost();
    void SetDesiredTarget(TESObjectREFR *);
    void SelectSpell();
    void DeselectSpell();
    void SetNextTargetUpdate();
    void FinishCast();
    void PrepareCastingSounds(MagicItem *);
    void PlaySound(int);
    void StartReady();
    void StartCast();
    static bool RunExplosionLOSPick(const NiPoint3 &, Actor *);
    void GetDefaultProjectileOrigin(NiPoint3 &, TESObjectREFR *);
    void SendCastingDetectionEvent(MagicItem *);
    BGSProjectile *FireProjectileFromSource();
    bool FireProjectile(BGSProjectile *, TESObjectREFR *, CombatController *, const NiPoint3 &, float, float, int, const bhkPickData *);
    bool FireProjectile(EffectItem *, const NiPoint3 &, const bhkPickData *);
    static bool TestProjectilePlacement(const EffectItem &, const bhkPickData &);
    void PlayReleaseSound(MagicItem *);
    MagicTarget *FindPickTarget(NiPoint3 &, TESObjectCELL **, bhkPickData &);
    void CheckPotentialTouchTarget(Actor *, Actor **, float *);

    BSTArray<BSSoundHandle,BSTArrayHeapAllocator> hSounds;   // 0x8
    __declspec(align(4)) uint8_t hDesiredTarget[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x20
    MagicItem *pCurrentSpell;   // 0x28
    int eState;   // 0x30
    float fCastingTimer;   // 0x34
    float fCurrentSpellCost;   // 0x38
    float fMagnitudeOverride;   // 0x3c
    float fNextTargetUpdate;   // 0x40
    float fProjectileTimer;   // 0x44

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int QMagicCasterState() const;
    unsigned int GetMagicCasterFormID();
    static MagicCaster *GetMagicCasterByNumericID(unsigned int);
    bool GetIsReRelease() const;
    bool QIsCasting() const;
    BSSoundHandle &GetSoundHandle(int);
    void StopCastingSounds();
    void ReleaseSound(int);
    void StartCharge();
};   // 0x48
