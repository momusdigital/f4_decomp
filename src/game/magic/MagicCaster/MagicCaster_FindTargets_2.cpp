#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "Actor.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "types/EffectItem.h"
#include "types/EffectSetting.h"

class ActorValueInfo;
class BGSProjectile;
class MagicItem;
class Projectile;

namespace BSContainer {
enum ForEachResult { Stop = 0, Continue = 1 };
}

namespace MagicSystem {
enum CastingType { ConstantEffect = 0, FireAndForget = 1, Concentration = 2 };
enum CastingSource { LeftHand = 0 };
}



template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  public:
    typedef BSTArrayIterator<T> iterator;

    ~BSScrapArray() {
        if (data) {
            Clear();
            Deallocate();
            size = 0;
        }
    }
    void Clear() {
        if (const uint32_t uiCount = size) {
            T *pItem = static_cast<T *>(data);
            unsigned __int64 uiLeft = uiCount;
            do {
                pItem->~T();
                ++pItem;
            } while (--uiLeft);
        }
    }
    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : static_cast<T *>(data)); }
    iterator end() { return iterator(size ? static_cast<T *>(data) + size : 0); }
    template <class Functor> void ForEach(Functor &arFunctor) {
        for (iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter) {
            if (arFunctor(*kIter) != BSContainer::Continue)
                break;
        }
    }
};

template <class T> class NiPointer {
  public:
    NiPointer() : m_pObject(0) {}
    explicit NiPointer(T *p) : m_pObject(p) {
        if (p)
            p->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *apObject) {
        if (m_pObject != apObject) {
            T *pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }

    T *m_pObject;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

template <class H> class BSPointerHandleManager {
  public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = nullptr;
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
  public:
    BSPointerHandleSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> aHandle) {
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(aHandle, *this);
    }
};

// The indirect calls use primary virtual slots absent from the shared declarations.
struct ReferenceDispatch {
    void *formAndReferenceMethods[125];
    MagicTarget *(*GetMagicTarget)(TESObjectREFR *);
    void *referenceMethods[14];
    class NiAVObject *(*Get3D)(const Actor *);
    void *actorMethods[123];
    void (*UseSkill)(Actor *, ActorValueInfo *, float, TESForm *);
};



class MagicItemTraversalFunctor {
  public:
    virtual ~MagicItemTraversalFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem *apEffect) = 0;

    int eTraversalType;
};

class MagicItem : public TESForm {
  public:
    struct SkillUsageData {
        EffectItem *pEffect;
        ActorValueInfo *pSkill;
        float fMagnitude;
        bool bCustom;
    };

    virtual void BoundObjectVirtual074();
    virtual void BoundObjectVirtual075();
    virtual void BoundObjectVirtual076();
    virtual void BoundObjectVirtual077();
    virtual void BoundObjectVirtual078();
    virtual void BoundObjectVirtual079();
    virtual void BoundObjectVirtual080();
    virtual void BoundObjectVirtual081();
    virtual void BoundObjectVirtual082();
    virtual void BoundObjectVirtual083();
    virtual void BoundObjectVirtual084();
    virtual void BoundObjectVirtual085();
    virtual void BoundObjectVirtual086();
    virtual void BoundObjectVirtual087();
    virtual void BoundObjectVirtual088();
    virtual void BoundObjectVirtual089();
    virtual void BoundObjectVirtual090();
    virtual void BoundObjectVirtual091();
    virtual void BoundObjectVirtual092();
    virtual void BoundObjectVirtual093();
    virtual void BoundObjectVirtual094();
    virtual void BoundObjectVirtual095();
    virtual void BoundObjectVirtual096();
    virtual void BoundObjectVirtual097();
    virtual void BoundObjectVirtual098();
    virtual void BoundObjectVirtual099();
    virtual void BoundObjectVirtual100();
    virtual void BoundObjectVirtual101();
    virtual void BoundObjectVirtual102();
    virtual void BoundObjectVirtual103();
    virtual void BoundObjectVirtual104();
    virtual MagicSystem::CastingType GetCastingType() const;
    virtual void SetDelivery(int aeDelivery);
    virtual int GetDelivery() const;
    virtual bool IsValidDelivery(int aeDelivery);
    virtual float GetFixedCastDuration() const;
    virtual float GetRange() const;
    virtual bool IgnoreResistance() const;
    virtual bool IgnoreLOS() const;
    virtual bool IsFood() const;
    virtual bool GetNoAbsorb() const;
    virtual bool GetNoDualCastModifications() const;
    virtual bool GetSkillUsageData(SkillUsageData &arData) const;

    void Traverse(MagicItemTraversalFunctor &arFunctor) const;
    EffectItem *GetEffect(unsigned int auiIndex) {
        return static_cast<EffectItem **>(listOfEffects.data)[auiIndex];
    }

    unsigned char boundObjectData[0x98 - sizeof(TESForm)];
    BSTArray<EffectItem *, BSTArrayHeapAllocator> listOfEffects;
};

class MagicItemDataCollector : public MagicItemTraversalFunctor {
  public:
    MagicItemDataCollector(MagicItem &arItem);
    virtual ~MagicItemDataCollector() {
        if (ProjectileEffectList.data) {
            ProjectileEffectList.Deallocate();
            ProjectileEffectList.size = 0;
        }
    }
    virtual BSContainer::ForEachResult operator()(EffectItem *apEffect);

    BSTArray<EffectItem *, BSTArrayHeapAllocator> ProjectileEffectList;
    EffectItem *pCostliestEffect;
    int iHighestCost;
    EffectItem *pLargestAreaEffect;
    float fHighestArea;
    unsigned int uiFlags;
    bool bSummonsExtraLargeCreature;
};

class BGSProjectile {
  public:
    unsigned char projectileData[0x12c];
    float fSkillUseMult;
};

class Projectile {
  public:
    BGSProjectile *GetProjectileBase() const;

    unsigned char referenceData[0x1a8];
    ObjectRefHandle hShooter;
    unsigned char projectileData[0x1c8 - 0x1ac];
    MagicItem *pSpell;
    unsigned char movementData[0x218 - 0x1d0];
    float fPower;
    unsigned char rangeData[0x260 - 0x21c];
    unsigned __int64 uiFlags;
};

class ProcessLists {
  public:
    class GetActorsFilter {
      public:
        virtual bool IsValid(Actor *apActor) = 0;
    };
    void GetActorsWithinRangeOfPointFilter(const NiPoint3 &arCenter, float afRadius,
                                           BSScrapArray<NiPointer<TESObjectREFR>> &aRetArray,
                                           GetActorsFilter &arFilter) const;
};

extern ProcessLists *BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern float fMagicUnitsPerFoot_uValue_str;

inline float GetWorldUnitsPerFoot() { return fMagicUnitsPerFoot_uValue_str; }

class ActorTargetCheck : public ProcessLists::GetActorsFilter {
  public:
    ActorTargetCheck(const NiPoint3 &arOrigin, Actor *apCaster, bool abIgnoreLOS)
        : pOrigin(&arOrigin), pCaster(apCaster), bIgnoreLOS(abIgnoreLOS) {}
    virtual bool IsValid(Actor *apActor);

    const NiPoint3 *pOrigin;
    Actor *pCaster;
    bool bIgnoreLOS;
};

extern NiPoint3 NiPoint3_ZERO;

// The destructor and ReportResults take the object alone. Both nested types are absent from MagicTarget.
struct IPostCreationModification;
class ResultsCollector;
extern void MagicTarget_IPostCreationModification_dtor(IPostCreationModification *callback);
extern void MagicTarget_ResultsCollector_ReportResults(ResultsCollector *collector);

// The abstract base delegates destruction without replacing the callback table.
struct __declspec(novtable) IPostCreationModification {
    virtual ~IPostCreationModification() { MagicTarget_IPostCreationModification_dtor(this); }
    virtual void ModifyActiveEffect(ActiveEffect *) = 0;
};
class ResultsCollector {
  public:
    ResultsCollector(MagicTarget *apTarget, Actor *apCaster, MagicItem *apSpell)
        : pTarget(apTarget), pCaster(apCaster), pSpell(apSpell), usImmunities(0), usNonTrivials(0) {}
    void ReportResults() { MagicTarget_ResultsCollector_ReportResults(this); }

    MagicTarget *pTarget;
    Actor *pCaster;
    MagicItem *pSpell;
    unsigned short usImmunities;
    unsigned short usNonTrivials;
};
struct MagicTarget::AddTargetData {
    AddTargetData(Actor *apCaster, MagicSystem::CastingSource aeCastingSource, MagicItem *apSpell,
                  EffectItem *apEffectItem, TESBoundObject *apSource, ResultsCollector *apResultsCollector = 0)
        : pCaster(apCaster), pSpell(apSpell), pEffectItem(apEffectItem), pSource(apSource), pCallback(0),
          pResultsCollector(apResultsCollector), ExplosionLocation(NiPoint3_ZERO), fMagnitude(1.0f),
          eCastingSource(aeCastingSource), bAreaTarget(false), bDualCast(false) {}

    Actor *pCaster;
    MagicItem *pSpell;
    EffectItem *pEffectItem;
    TESBoundObject *pSource;
    IPostCreationModification *pCallback;
    ResultsCollector *pResultsCollector;
    NiPoint3 ExplosionLocation;
    float fMagnitude;
    MagicSystem::CastingSource eCastingSource;
    bool bAreaTarget;
    bool bDualCast;
};

class MagicCaster {
  public:
    struct PostCreationCallback;
    struct FindTargetsInAreaFunctor;

    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem *apSpell, bool abLoadCast, TESObjectREFR *apDesiredTarget,
                                    float afEffectivenessMult, bool abAdjustOnlyHostileEffectiveness,
                                    float afMagnitudeOverride, Actor *apBlameActor);
    virtual MagicTarget *FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool abRefund);
    virtual void SpellCast(bool abSuccess, unsigned int auiTargetCount, MagicItem *apSpell);
    virtual bool CheckCast(MagicItem *apSpell, bool abDualCast, float *apfEffectStrength, int *apReason,
                           bool abUseBaseValueForCost);
    virtual TESObjectREFR *GetCasterStatsObject() const;
    virtual Actor *GetCasterAsActor() const;
    virtual TESObjectREFR *GetCasterObjectReference(Actor **appCasterActor) const;
    virtual void *GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl(MagicItem *apSpell);
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting() const;
    virtual void SetDualCasting(bool abDualCasting);

    bool CheckWillKill(TESObjectREFR *, MagicItem *);
    void ExplodeActor(Actor *, NiPoint3, EffectItem *);
    void FindTargets(const NiPoint3 &arLocation, Projectile *apProjectile, TESObjectREFR *apCollidee,
                     float afPowerScale, float afAreaOverride, bool abAreaOverrideInWorldUnits, bool abApplyAll);

    BSTArray<unsigned __int64, BSTArrayHeapAllocator> hSounds;
    ObjectRefHandle hDesiredTarget;
    MagicItem *pCurrentSpell;
    int eState;
    float fCastingTimer;
    float fCurrentSpellCost;
    float fMagnitudeOverride;
    float fNextTargetUpdate;
    float fProjectileTimer;
};

struct MagicCaster::PostCreationCallback : public IPostCreationModification {
    virtual void ModifyActiveEffect(ActiveEffect *);
    PostCreationCallback(MagicCaster &arCaster, bool abLoadCast, EffectItem *apEffectItem,
                         EffectItem *apDominantEffect, float afEffectivenessMult,
                         bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster,
                         const NiPoint3 &arLocation, Projectile *apProjectile)
        : rCaster(arCaster), pEffectItem(apEffectItem), pDominantEffect(apDominantEffect),
          pProjectile(apProjectile), fEffectivenessMult(afEffectivenessMult), rLocation(arLocation),
          bLoadCast(abLoadCast), bAdjustOnlyHostileEffectiveness(abAdjustOnlyHostileEffectiveness),
          bTargetLocationEffectAppliedToCaster(abTargetLocationEffectAppliedToCaster),
          bProjectileCollision(false), bDualCasting(false) {
        pActorCaster = rCaster.GetCasterAsActor();
    }

    MagicCaster &rCaster;
    EffectItem *pEffectItem;
    EffectItem *pDominantEffect;
    Actor *pActorCaster;
    Projectile *pProjectile;
    float fEffectivenessMult;
    const NiPoint3 &rLocation;
    bool bLoadCast;
    bool bAdjustOnlyHostileEffectiveness;
    bool bTargetLocationEffectAppliedToCaster;
    bool bProjectileCollision;
    bool bDualCasting;
};

struct MagicCaster::FindTargetsInAreaFunctor {
  public:
    FindTargetsInAreaFunctor(MagicCaster &arCaster, MagicTarget *apTarget, bool abLoadCast,
                             EffectItem *apEffectItem, EffectItem *apDominantEffect, MagicItem *apSpell,
                             TESBoundObject *apSource, float afEffectivenessMult,
                             bool abAdjustOnlyHostileEffectiveness, bool abTargetLocationEffectAppliedToCaster,
                             const NiPoint3 &arLocation, bool abSkipAreaCheck, Projectile *apProjectile)
        : rCaster(arCaster), pTarget(apTarget), pEffectItem(apEffectItem), pDominantEffect(apDominantEffect),
          pSpell(apSpell), pSource(apSource), fEffectivenessMult(afEffectivenessMult), rLocation(arLocation),
          pProjectile(apProjectile), uiTargetCount(0), bLoadCast(abLoadCast),
          bAdjustOnlyHostileEffectiveness(abAdjustOnlyHostileEffectiveness),
          bTargetLocationEffectAppliedToCaster(abTargetLocationEffectAppliedToCaster),
          bSkipAreaCheck(abSkipAreaCheck), bProjectileCollision(false) {
        float fArea = GetWorldUnitsPerFoot() * static_cast<float>(pEffectItem->GetArea());
        fAreaSq = fArea * fArea;
        pActorCaster = arCaster.GetCasterAsActor();
    }
    BSContainer::ForEachResult operator()(TESObjectREFR *apObject);

    MagicCaster &rCaster;
    MagicTarget *pTarget;
    EffectItem *pEffectItem;
    EffectItem *pDominantEffect;
    MagicItem *pSpell;
    TESBoundObject *pSource;
    Actor *pActorCaster;
    float fEffectivenessMult;
    const NiPoint3 &rLocation;
    float fAreaSq;
    Projectile *pProjectile;
    unsigned int uiTargetCount;
    bool bLoadCast;
    bool bAdjustOnlyHostileEffectiveness;
    bool bTargetLocationEffectAppliedToCaster;
    bool bSkipAreaCheck;
    bool bProjectileCollision;
};

// These calls take the object in the first argument register.
extern float TESObjectREFR_GetDistanceSqFromPoint(const TESObjectREFR *self, const NiPoint3 &aPt);
extern bool Actor_GetGhost(const Actor *self);

// The visitor occupies the implicit object register and apObject is the second argument.
// @f4-second-body 0x140c68790
BSContainer::ForEachResult MagicCaster_FindTargetsInAreaFunctor_operator_call(MagicCaster::FindTargetsInAreaFunctor &visitor,
                                         TESObjectREFR *apObject) {
    NiPointer<Actor> actor(apObject->cFormType == 0x41 ? static_cast<Actor *>(apObject) : 0);
    MagicTarget *target = (*reinterpret_cast<ReferenceDispatch **>(apObject))->GetMagicTarget(apObject);
    const bool isCaster = actor && actor.m_pObject == visitor.pActorCaster;
    if (target && !isCaster && target != visitor.pTarget &&
        (!actor ||
         ((*reinterpret_cast<ReferenceDispatch **>(actor.m_pObject))->Get3D(actor) && !Actor_GetGhost(actor))) &&
        (visitor.bSkipAreaCheck || !(TESObjectREFR_GetDistanceSqFromPoint(apObject, visitor.rLocation) > visitor.fAreaSq))) {
        float magnitude = visitor.pEffectItem->GetMagnitude();
        if (visitor.rCaster.fMagnitudeOverride != 0.0f)
            magnitude = visitor.rCaster.fMagnitudeOverride;
        MagicCaster::PostCreationCallback callback(
            visitor.rCaster, visitor.bLoadCast, visitor.pEffectItem, visitor.pDominantEffect,
            visitor.fEffectivenessMult, visitor.bAdjustOnlyHostileEffectiveness,
            visitor.bTargetLocationEffectAppliedToCaster, visitor.rLocation, visitor.pProjectile);
        MagicTarget::AddTargetData data(visitor.pActorCaster, visitor.rCaster.GetCastingSource(), visitor.pSpell,
                                        visitor.pEffectItem, visitor.pSource);
        data.fMagnitude = magnitude;
        data.bAreaTarget = true;
        data.pCallback = &callback;
        data.ExplosionLocation = visitor.rLocation;
        data.bDualCast = visitor.rCaster.GetIsDualCasting();
        if (target->AddTarget(data))
            ++visitor.uiTargetCount;
        if (visitor.pEffectItem->GetArea() > 0 && visitor.rCaster.CheckWillKill(apObject, visitor.pSpell) &&
            actor)
            visitor.rCaster.ExplodeActor(actor, actor->data.Location, visitor.pEffectItem);
    }
    return BSContainer::Continue;
}

inline BSContainer::ForEachResult MagicCaster::FindTargetsInAreaFunctor::operator()(TESObjectREFR *apObject) {
    return MagicCaster_FindTargetsInAreaFunctor_operator_call(*this, apObject);
}

// src: PC_PDB_2019 0x140c64a80
void MagicCaster::FindTargets(const NiPoint3 &arLocation, Projectile *apProjectile, TESObjectREFR *apCollidee,
                              float afPowerScale, float afAreaOverride, bool abAreaOverrideInWorldUnits,
                              bool abApplyAll) {
    if (!apProjectile)
        return;

    SetDualCasting(((apProjectile->uiFlags >> 28) & 1) != 0);

    BSScrapArray<NiPointer<TESObjectREFR>> TargetList;
    MagicItem *pSpell = apProjectile->pSpell;
    bool bAreaOverride = afAreaOverride > -1.0f;

    BSPointerHandleSmartPointer<TESObjectREFR> spshooter(apProjectile->hShooter);

    Actor *pCasterActor = 0;
    if (spshooter)
        pCasterActor = spshooter->cFormType == 0x41 ? static_cast<Actor *>(spshooter.m_pObject) : 0;
    if (!pCasterActor)
        pCasterActor = GetCasterAsActor();

    MagicTarget *pTarget;
    if (apCollidee)
        pTarget = (*reinterpret_cast<ReferenceDispatch **>(apCollidee))->GetMagicTarget(apCollidee);
    else
        pTarget = 0;

    if (afPowerScale == -1.0f)
        afPowerScale = apProjectile->fPower;

    unsigned int uiCollectFlags = 2;
    if (bAreaOverride)
        uiCollectFlags |= 4;
    MagicItemDataCollector dc(*pSpell);
    dc.uiFlags |= uiCollectFlags;
    pSpell->Traverse(dc);

    float fArea = afAreaOverride;
    bool bAreaInWorldUnits;
    if (bAreaOverride) {
        bAreaInWorldUnits = abAreaOverrideInWorldUnits;
    } else {
        fArea = dc.fHighestArea;
        bAreaInWorldUnits = false;
    }

    if (!dc.pLargestAreaEffect || !dc.pLargestAreaEffect->pEffectSetting->DoesExplosionHandleMagicFindTargets()) {
        bool bIgnoreLOS = pSpell->IgnoreLOS();
        if (fArea != 0.0f) {
            float fRadius = fArea;
            if (!bAreaInWorldUnits)
                fRadius = GetWorldUnitsPerFoot() * fArea;
            ActorTargetCheck filter(arLocation, GetCasterAsActor(), bIgnoreLOS);
            BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorsWithinRangeOfPointFilter(arLocation, fRadius, TargetList, filter);
        }
    }

    ResultsCollector collector(pTarget, pCasterActor, pSpell);
    for (unsigned int i = 0; i < pSpell->listOfEffects.size; ++i) {
        if (!pSpell->GetEffect(i))
            continue;

        if (pTarget && apCollidee != GetCasterStatsObject()) {
            PostCreationCallback callback(*this, false, pSpell->GetEffect(i), dc.pCostliestEffect, afPowerScale,
                                          false, false, arLocation, apProjectile);
            float fMagnitude = pSpell->GetEffect(i)->GetMagnitude();
            if (fMagnitudeOverride != 0.0f)
                fMagnitude = fMagnitudeOverride;

            MagicTarget::AddTargetData data(pCasterActor, GetCastingSource(), pSpell, pSpell->GetEffect(i), 0,
                                            &collector);
            data.fMagnitude = fMagnitude;
            data.ExplosionLocation = arLocation;
            data.pCallback = &callback;
            data.bAreaTarget = true;
            data.bDualCast = GetIsDualCasting();
            pTarget->AddTarget(data);
        }

        if (!pSpell->GetEffect(i)->pEffectSetting->DoesExplosionHandleMagicFindTargets()) {
            FindTargetsInAreaFunctor visitor(*this, pTarget, false, pSpell->GetEffect(i), dc.pCostliestEffect,
                                             pSpell, 0, afPowerScale, false, false, arLocation, abApplyAll,
                                             apProjectile);
            TargetList.ForEach(visitor);
        }
    }
    collector.ReportResults();

    if (!pTarget && TargetList.empty() && dc.pCostliestEffect &&
        dc.pCostliestEffect->pEffectSetting->RewardsSkillUseWithoutTarget()) {
        MagicItem::SkillUsageData skillData;
        skillData.pEffect = dc.pCostliestEffect;
        skillData.pSkill = 0;
        skillData.fMagnitude = 0.0f;
        skillData.bCustom = false;
        if (pSpell->GetSkillUsageData(skillData) && !skillData.bCustom) {
            if (pSpell->GetCastingType() == MagicSystem::Concentration)
                skillData.fMagnitude *= apProjectile->GetProjectileBase()->fSkillUseMult;
            (*reinterpret_cast<ReferenceDispatch **>(pCasterActor))
                ->UseSkill(pCasterActor, skillData.pSkill, skillData.fMagnitude, pSpell);
        }
    }
}
