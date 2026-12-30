// Functions of game/magic/ActorMagicCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "havok_base.h"
#include <bitset>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "shared/ReferenceEffectController.h"
#include "MagicTarget.h"
#include "TESForm.h"
#include "NiPointer.h"
#include "types/EffectItem.h"
#include "types/WeaponEnchantmentController.h"

// @f4 0x140c52c60  game/magic/ActorMagicCaster.cpp:809
namespace ns_ActorMagicCaster_Update {
class Actor;
class ActorMagicCaster;
class ActorValueInfo;
class MagicItemTraversalFunctor;
class TESObjectCELL;

namespace MagicSystem {
enum CastingSource : int;
enum CastingType { kConcentration = 2 };
enum Delivery { kAimed = 2 };
}

namespace BSContainer {
enum ForEachResult : int;
}

typedef void (*VirtualSlot)();

class MagicItem {
public:
    struct SkillUsageData {
        EffectItem* effect;
        const ActorValueInfo* skill;
        float magnitude;
        bool customSkillUse;
    };

    MagicSystem::CastingType GetCastingType() const { return vtable->GetCastingType(this); }
    MagicSystem::Delivery GetDelivery() const { return vtable->GetDelivery(this); }
    bool GetSkillUsageData(SkillUsageData& data) const { return vtable->GetSkillUsageData(this, data); }
    float GetChargeTime() const { return vtable->GetChargeTime(this); }
    void Traverse(MagicItemTraversalFunctor& functor) const;

private:
    struct VTable {
        VirtualSlot prefix[0x348 / 8];
        MagicSystem::CastingType (*GetCastingType)(const MagicItem*);
        VirtualSlot hasFixedDelivery;
        MagicSystem::Delivery (*GetDelivery)(const MagicItem*);
        VirtualSlot restBeforeSkillUsage[8];
        bool (*GetSkillUsageData)(const MagicItem*, SkillUsageData&);
        VirtualSlot restBeforeChargeTime[3];
        float (*GetChargeTime)(const MagicItem*);
    };
    const VTable* vtable;
};

class ActorValueOwner {
public:
    enum Modifier { kDamage = 2 };

    float GetActorValue(const ActorValueInfo& value) const { return vtable->GetActorValue(this, value); }
    void ModActorValue(Modifier modifier, const ActorValueInfo& value, float amount) {
        vtable->ModActorValue(this, modifier, value, amount);
    }

private:
    struct VTable {
        VirtualSlot destructor;
        float (*GetActorValue)(const ActorValueOwner*, const ActorValueInfo&);
        VirtualSlot otherAccessors[4];
        void (*ModActorValue)(ActorValueOwner*, Modifier, const ActorValueInfo&, float);
    };
    const VTable* vtable;
};

class Actor {
public:
    void UseSkill(const ActorValueInfo* skill, float magnitude, TESForm* source) {
        vtable->UseSkill(this, skill, magnitude, source);
    }

    const struct VTable {
        VirtualSlot prefix[0x840 / 8];
        void (*UseSkill)(Actor*, const ActorValueInfo*, float, TESForm*);
    }* vtable;
    unsigned char otherComponents[0x50];
    ActorValueOwner actorValues;
};

class PlayerCharacter {
public:
    static bool IsGodMode();
};

class VATS {
public:
    void ProcessSpell(ActorMagicCaster& caster);
};

namespace MagicUtilities {
const ActorValueInfo* GetAssociatedResource(const MagicItem* spell, MagicSystem::CastingSource source);
bool UsesResourceWhileCasting(const MagicItem* spell, MagicSystem::CastingSource source);
bool UsesResourceWhileCharging(const MagicItem* spell, MagicSystem::CastingSource source);
}

class __declspec(align(16)) bhkPickData {
public:
    bhkPickData();
    ~bhkPickData() {
        if (shape) {
            shape->removeReference();
        }
    }
    bool HasHit() const;

    unsigned char queryAndHit[0xC0];
    hkReferencedObject* shape;
    unsigned char collectorsAndFlags[0x16];
    bool invalidPlacement;
};

extern "C" void BSTArrayBase_dtor(BSTArrayBase*);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    T operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
};

class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
    virtual BSContainer::ForEachResult operator()(EffectItem*) = 0;

private:
    void* traversalContext;
};

class MagicItemDataCollector : public MagicItemTraversalFunctor {
public:
    enum CollectionFlag { kSkipCostliest = 0, kSkipArea = 2 };

    void GatherPlacementEffects(const MagicItem& spell) {
        collectionFlags.set(kSkipCostliest).set(kSkipArea);
        spell.Traverse(*this);
    }

    explicit MagicItemDataCollector(MagicItem& spell);
    virtual ~MagicItemDataCollector() {}
    virtual BSContainer::ForEachResult operator()(EffectItem*);

    BSTArray<EffectItem*, BSTArrayHeapAllocator> placementEffects;
    EffectItem* costliestEffect;
    int costliestEffectIndex;
    EffectItem* largestAreaEffect;
    float largestArea;
    std::bitset<32> collectionFlags;
    bool hasTerrainEffect;
};

struct BSAnimationUpdateData {
    float deltaTime;
    void* updateContext;
    void* visitor;
    bool updateBounds;
    bool isVisible;
    bool forceUpdate;
    bool updateAnimation;
    bool updateTransforms;
    bool updateAttachments;
};

class IAnimationGraphManagerHolder {
public:
    bool UpdateAnimationGraphManager(const BSAnimationUpdateData& updateData);

private:
    const VirtualSlot* vtable;
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
    void* graphManager;
    void* graphContext;
};

class MagicCaster {
public:
    virtual void Update(float deltaTime);
    float GetCurrentSpellCost();
    void InterruptCast(bool refund);

protected:
    MagicTarget* FindPickTarget(NiPoint3& position, TESObjectCELL** cell, bhkPickData& pick);
    static bool TestProjectilePlacement(const EffectItem& effect, const bhkPickData& pick);

    enum State { kCharging = 2, kCasting = 6 };
    unsigned char castingSounds[0x20];
    MagicItem* currentSpell;
    State state;
    float castingTime;
    float currentSpellCost;
    float effectDuration;
    float targetUpdateTime;
    float projectileTimer;
};

class ActorMagicCaster : public MagicCaster, public SimpleAnimationGraphManagerHolder {
public:
    virtual void Update(float deltaTime);

private:
    void CheckAttachCastingArt();

    enum CastingFlagBit { kSkipResourceUse = 1 };

    bool SkipsResourceUse() const {
        return (static_cast<uint8_t>(flags >> kSkipResourceUse) & 1) != 0;
    }

    unsigned char eventSinkAndCastingNodes[0x58];
    Actor* actor;
    unsigned char castingArtState[0x20];
    void* castingArt;
    void* castingLight;
    float consumedCharge;
    MagicSystem::CastingSource castingSource;
    uint32_t flags;
};

struct PlacementSources {
    uint32_t capacity;
    union {
        MagicSystem::CastingSource local[2];
        MagicSystem::CastingSource* heap;
    } storage;
    uint32_t count;

    const MagicSystem::CastingSource* data() const {
        return capacity & 0x80000000 ? storage.local : storage.heap;
    }
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern PlacementSources reticuleController;
extern uint64_t reticuleController_uiNextUpdate;
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// src: PC_PDB_2019 0x140c52c60
void ActorMagicCaster::Update(float afDelta) {
    CheckAttachCastingArt();
    MagicItem* spell = currentSpell;
    if (spell && actor) {
        bool isPlayer = actor == TESObjectREFR_pPlayerRefr;
        if (spell->GetCastingType() == MagicSystem::kConcentration && state == kCasting) {
            if (spell->GetDelivery() == MagicSystem::kAimed) {
                if (!(projectileTimer - afDelta > 0.0f) && isPlayer) {
                    BSTSingletonSDMBase_pinstanceS_VATS->ProcessSpell(*this);
                }
            } else {
                MagicItem::SkillUsageData use = { 0, 0, 0.0f, false };
                if (spell->GetSkillUsageData(use) && !use.customSkillUse) {
                    use.magnitude *= afDelta;
                    actor->UseSkill(use.skill, use.magnitude, 0);
                }
            }
        }

        const ActorValueInfo* resource = MagicUtilities::GetAssociatedResource(spell, castingSource);
        if (resource && (!isPlayer || !PlayerCharacter::IsGodMode()) && !SkipsResourceUse()) {
            const bool usesResourceWhileCasting = MagicUtilities::UsesResourceWhileCasting(spell, castingSource);
            float drain = 0.0f;
            if (usesResourceWhileCasting && state == kCasting) {
                drain = GetCurrentSpellCost() * afDelta;
                const float available = actor->actorValues.GetActorValue(*resource);
                if (drain >= available) {
                    drain = available;
                }
            } else if (MagicUtilities::UsesResourceWhileCharging(spell, castingSource) && state == kCharging) {
                const float cost = GetCurrentSpellCost();
                drain = cost * afDelta;
                if (!usesResourceWhileCasting) {
                    drain /= spell->GetChargeTime();
                }
                consumedCharge += drain;
                if (!usesResourceWhileCasting && consumedCharge > cost) {
                    const float excess = consumedCharge - cost;
                    consumedCharge -= excess;
                    drain -= excess;
                }
                const float available = actor->actorValues.GetActorValue(*resource);
                if (cost - consumedCharge > available) {
                    InterruptCast(false);
                    drain = 0.0f;
                }
            }
            if (drain > 0.0f) {
                actor->actorValues.ModActorValue(ActorValueOwner::kDamage, *resource, -drain);
            }
        }

        if (isPlayer) {
            const MagicSystem::CastingSource source = castingSource;
            if (reticuleController.count && reticuleController.data()[0] == source &&
                GetTickCount64() >= reticuleController_uiNextUpdate) {
                reticuleController_uiNextUpdate = GetTickCount64() + 200;
                bhkPickData pickData;
                NiPoint3 targetLocation;
                TESObjectCELL* ptargetCell;
                FindPickTarget(targetLocation, &ptargetCell, pickData);
                MagicItemDataCollector dc(*spell);
                dc.GatherPlacementEffects(*spell);
                bool canPlace = !pickData.invalidPlacement && pickData.HasHit();
                for (uint32_t i = 0; canPlace && i < dc.placementEffects.size; ++i) {
                    canPlace = TestProjectilePlacement(*dc.placementEffects[i], pickData);
                }
            }
        }
    }

    if (!castingArt) {
        BSAnimationUpdateData updateData = { afDelta, 0, 0, false, false, false, true, true, true };
        UpdateAnimationGraphManager(updateData);
    }
    MagicCaster::Update(afDelta);
}
}   // namespace ns_ActorMagicCaster_Update

// @f4 0x140c53c20  game/magic/ActorMagicCaster.cpp:599
namespace ns_ActorMagicCaster_DetachEnchantmentVisuals {
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class NiRTTI
{
public:
    const NiRTTI* GetBaseRTTI() const { return m_pkBaseRTTI; }

    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;

    static bool IsKindOf(const NiRTTI* pkRTTI, const NiObject* pkObject)
    {
        if (!pkObject)
            return false;
        return pkObject->IsKindOf(pkRTTI);
    }
    bool IsKindOf(const NiRTTI* pkRTTI) const
    {
        const NiRTTI* pkTmp = GetRTTI();
        while (pkTmp)
        {
            if (pkTmp == pkRTTI)
                return true;
            pkTmp = pkTmp->GetBaseRTTI();
        }
        return false;
    }
};

extern const NiRTTI ReferenceEffect_ms_RTTI;   // ReferenceEffect::ms_RTTI (no map name; ReferenceEffect::GetRTTI 0x140c7cdc0 returns it)


// src: PC_PDB_2019 (class BSTempEffect, 48 bytes); only what is used here is declared
class BSTempEffect : public NiObject
{
public:
    char cPad10[0x30 - 0x10];   // fLifetime, pCell, fAge, bInitialized, uiEffectID
};

// src: PC_PDB_2019 (class ReferenceEffect, 72 bytes); only what is used here is declared
class ReferenceEffect : public BSTempEffect
{
public:
    ReferenceEffectController* pController;   // 30
};


template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<const T> const_iterator;

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : (const T*)data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : (const T*)data + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ProcessLists); only what is used here is declared
class ProcessLists
{
public:
    // src: PC_PDB_2019 (ForEachMagicTempEffect<ClearControllerEnchantmentEffectsVisitor>, kept at 0x140c55970)
    template <class F>
    void ForEachMagicTempEffect(F& arFunctor) const
    {
        BSAutoLock<BSSpinLock> lock(MagicEffectsLock);
        MagicEffectA.ForEach(arFunctor);
    }

    char cPad00[0x118];
    BSTArray<NiPointer<BSTempEffect> > MagicEffectA;   // 118
    mutable BSSpinLock MagicEffectsLock;               // 130
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;   // ProcessLists::pinstanceS

namespace
{
// src: PC_PDB_2019 (ClearControllerEnchantmentEffectsVisitor, operator() kept at 0x140c55e70)
class ClearControllerEnchantmentEffectsVisitor
{
public:
    explicit ClearControllerEnchantmentEffectsVisitor(ReferenceEffectController* apController) : pController(apController) {}

    BSContainer::ForEachResult operator()(BSTempEffect* apEffect)
    {
        if (NiObject::IsKindOf(&ReferenceEffect_ms_RTTI, apEffect))
        {
            ReferenceEffect* pEffect = static_cast<ReferenceEffect*>(apEffect);
            if (pEffect->pController == pController)
                pEffect->pController = 0;
        }
        return BSContainer::kContinue;
    }

    ReferenceEffectController* pController;
};
}

// src: PC_PDB_2019 (class ActorMagicCaster, 256 bytes); only what is used here is declared
class ActorMagicCaster
{
public:
    void DetachEnchantmentVisuals();

    char cPad00[0xe8];   // MagicCaster, SimpleAnimationGraphManagerHolder, BSTEventSink, CastingArtData ... pWaitingForCastingArt
    WeaponEnchantmentController* pWeaponEnchantmentController;   // E8
};

// src: PC_PDB_2019 0x140c53c20
void ActorMagicCaster::DetachEnchantmentVisuals()
{
    if (pWeaponEnchantmentController)
    {
        ClearControllerEnchantmentEffectsVisitor kVisitor(pWeaponEnchantmentController);
        BSTSingletonSDMBase_pinstanceS_ProcessLists->ForEachMagicTempEffect(kVisitor);
        delete pWeaponEnchantmentController;
        pWeaponEnchantmentController = 0;
    }
}
}   // namespace ns_ActorMagicCaster_DetachEnchantmentVisuals

// @f4 0x140c55970  game/ai/ProcessLists.h:486
// Takes the owner's spin lock, forwards the argument to the member at 0x118, then releases the lock.

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);
void BSTArray_ForEach_ClearControllerEnchantmentEffectsVisitor(void* member, void* arg);

struct LockScope {
    BSSpinLock* lock;
    explicit LockScope(BSSpinLock* a_lock) : lock(a_lock) { BSSpinLock_Lock(lock, 0); }
    ~LockScope()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, (long)next, (long)count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
};

void ProcessLists_ForEachMagicTempEffect_ClearControllerEnchantmentEffectsVisitor(char* self, void* arg)
{
    LockScope guard((BSSpinLock*)(self + 0x130));
    BSTArray_ForEach_ClearControllerEnchantmentEffectsVisitor(self + 0x118, arg);
}
