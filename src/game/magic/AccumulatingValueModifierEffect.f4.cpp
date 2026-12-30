// Functions of game/magic/AccumulatingValueModifierEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "types/EffectItem.h"

// @f4 0x140c4d0d0  game/magic/AccumulatingValueModifierEffect.cpp:44
namespace ns_AccumulatingValueModifierEffect_ctor {
// src: PC_PDB_2019 0x140c4d0d0
class ActorValueInfo
{
public:
    char pad[0x170];
    int eType; // +0x170
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
};

class Actor
{
public:
    char pad[0x58];
    ActorValueOwner kActorValueOwner; // +0x58
};

class MagicItem;


class EffectSetting
{
public:
    char pad[0x80];
    ActorValueInfo* pActorValue; // +0x80
};

class MagicFormulas
{
public:
    static float CalcAccumulatingModifierEffectRate(const ActorValueInfo& arInfo, float afMagnitude, float afCurrent);
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    EffectSetting* QEffectSetting() const;
    char pad08[0x78];
    float fMagnitude;          // +0x80
    char pad84[0x14];
    ActorValueInfo* pActorValue; // +0x98
    char padA0[0x8];
};

class ValueModifierEffect : public ActiveEffect
{
public:
    ValueModifierEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    virtual ~ValueModifierEffect();
};

class AccumulatingValueModifierEffect : public ValueModifierEffect
{
public:
    AccumulatingValueModifierEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect);
    virtual ~AccumulatingValueModifierEffect();
    float fAccumulated;   // +0xa8
    float fMaxMagnitude;  // +0xac
    float fTimer;         // +0xb0
};

AccumulatingValueModifierEffect::AccumulatingValueModifierEffect(Actor* apCaster, MagicItem* apSpell, EffectItem* apEffect)
    : ValueModifierEffect(apCaster, apSpell, apEffect), fAccumulated(0.0f), fTimer(0.0f)
{
    fMaxMagnitude = apEffect->GetMagnitude();
    ActorValueInfo* pInfo = QEffectSetting()->pActorValue;
    float fCurrent = (apCaster && pInfo && pInfo->eType == 2) ? apCaster->kActorValueOwner.GetActorValue(*pInfo) : 0.0f;
    fMagnitude = MagicFormulas::CalcAccumulatingModifierEffectRate(*pActorValue, fMaxMagnitude, fCurrent);
}
}   // namespace ns_AccumulatingValueModifierEffect_ctor

// @f4 0x140c4d180  game/magic/AccumulatingValueModifierEffect.cpp:63
// AccumulatingValueModifierEffect_Instantiate: 173 bytes.
// Allocates a 0xb8-byte object through the memory manager, constructs it with
// the three given arguments, and returns it.  The allocation runs under the
// engine's 0x5c memory context.

extern __declspec(thread) int etMemContextS;

extern MemoryManager MemoryManager_Instance_cbuffer;      // MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;           // MemoryManager::FlagsMemoryManager
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* flags);
extern void* AccumulatingValueModifierEffect_ctor(void* object, void* owner, void* value, void* extra);

// Allocation context scope: stores the previous tag and restores it on exit.
struct AllocationTagScope
{
    int previous;

    AllocationTagScope(int tag)
    {
        previous = etMemContextS;
        etMemContextS = tag;
    }

    ~AllocationTagScope()
    {
        etMemContextS = previous;
    }
};

void* AccumulatingValueModifierEffect_Instantiate(void* owner, void* value, void* extra)
{
    AllocationTagScope scope(0x5c);

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* memory = MemoryManager_Instance_cbuffer.Allocate(0xb8, 0, false);
    if (memory) {
        memory = AccumulatingValueModifierEffect_ctor(memory, owner, value, extra);
    }

    return memory;
}

// @f4 0x140c4d4b0  game/magic/AccumulatingValueModifierEffect.cpp:196
namespace ns_AccumulatingValueModifierEffect_Finish {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 1,
        kStop = 0
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apCurrent) { pCurrent[0] = apCurrent; }
        T& operator*() const { return *pCurrent[0]; }
        iterator& operator++()
        {
            ++pCurrent[0];
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pCurrent[0] != arOther.pCurrent[0]; }

        T* pCurrent[1];

    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& arVisitor)
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arVisitor(*it) != BSContainer::kContinue)
            {
                return BSContainer::kStop;
            }
        }
        return BSContainer::kContinue;
    }
};

class ActiveEffect;
class EffectSetting;
class ActorValueInfo;

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
        {
            pObject->IncRef();
        }
    }
    ~BSTSmartPointer()
    {
        if (pObject && pObject->DecRef() == 0)
        {
            pObject->DeleteThis(1);
        }
    }

    T* pObject;
};

class TESFileArray;
class TESBoundObject;
class TESEffectShader;
class EffectSetting
{
public:
    int GetArchetype() const { return iArchetype; }

    void* pVtable;                        // 000
    TESFileArray* pSourceFiles;                   // 008
    unsigned int uiFormFlags;             // 010
    unsigned int uiFormID;                // 014
    unsigned short sInGameFormFlags;      // 018
    unsigned char cFormType;              // 01a
    void* pFullNameVtable;                // 020
    const char* pFullName;                // 028
    void* pMenuDisplayVtable;             // 030
    TESBoundObject* pMenuDisplayObject;             // 038
    void* pKeywordFormVtable;             // 040
    void* pKeywords;                      // 048
    unsigned int uiNumKeywords;           // 050
    void* pFilterValidationFunction;      // 058
    void* pFilterValidationItem;          // 060
    unsigned int uiEffectFlags;           // 068
    float fBaseCost;                      // 06c
    void* pAssociatedForm;                // 070
    ActorValueInfo* pAssociatedSkill;     // 078
    ActorValueInfo* pResistVariable;      // 080
    unsigned short sNumCounterEffects;    // 088
    void* pLight;                         // 090
    float fTaperWeight;                   // 098
    void* pHitShader;                     // 0a0
    TESEffectShader* pEnchantShader;                 // 0a8
    unsigned int uiMinimumSkill;          // 0b0
    unsigned int uiSpellmakingArea;       // 0b4
    float fSpellmakingChargeTime;         // 0b8
    float fTaperCurve;                    // 0bc
    float fTaperDuration;                 // 0c0
    float fSecondaryAVWeight;             // 0c4
    unsigned int uiFlags2;                // 0c8
    unsigned int uiCastingType;           // 0cc
    int iArchetype;                       // 0d0
};

typedef BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> ActiveEffectArray;

// The target's active effects, with a count of the visits in progress.
struct ActiveEffectList
{
    ActiveEffectArray Effects;  // 00
    char cIterating;            // 18
};

class Actor;

class MagicTarget
{
public:
    virtual ~MagicTarget();                                  // 00
    virtual bool AddTarget(void* arData);                    // 08
    virtual Actor* GetTargetStatsObject();                   // 10
    virtual bool IsActor() const;                            // 18
    virtual bool IsInvulnerable() const;                     // 20
    virtual void InvalidateCommandedActorEffect(void* apEffect);  // 28
    virtual bool CanAddActiveEffect() const;                 // 30
    virtual ActiveEffectList* GetActiveEffectList();         // 38

    Actor* GetTargetAsActor();
};

class NiNode;
class MagicItem;
class ActiveEffect
{
public:
    virtual void DeleteThis(unsigned int auiFlags);   // 00: the deleting destructor
    virtual void Finish();

    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }

    EffectSetting* QEffectSetting() const;

    volatile long uiRefCount;           // 08
    void* pCasterHandle;                // 10
    ActiveEffect* pSourceNode;                  // 18
    void* pSpell;                       // 20
    void* pEffect;                      // 28
    void* pSourceItem;                  // 30
    void* pHitEffects;                  // 38
    NiNode* pDisplacementSpell;           // 40
    float fElapsedSeconds;              // 48
    float fDuration;                    // 4c
    float fMagnitude;                   // 50
    unsigned int uiFlags;               // 54
    MagicTarget* pTarget;               // 58
    TESBoundObject* pSourceEffect;                // 60
    void* pCastingSource;               // 68
    MagicItem* pUsageHistory;                // 70
    void* pDisplacementEffect;          // 78
    float fTaperDuration;               // 80
    float fTaperWeight;                 // 84
    float fTaperCurve;                  // 88
    unsigned int uiActiveEffectFlags;   // 8c
    void* pModelRefHandle;              // 90
};

class ValueModifierEffect : public ActiveEffect
{
protected:
    virtual void Finish();

public:

    ActorValueInfo* actorValue;   // 98
    float fValue;                 // a0
    unsigned int eModifier;       // a4
};

class AccumulatingValueModifierEffect : public ValueModifierEffect
{
public:
    virtual void Finish();

    float fAccumulatedMagnitude;   // a8
    float fMaximumMagnitude;       // ac
    float fHoldTimer;              // b0
};

enum ACTOR_VALUE_MODIFIER
{
    ACTOR_VALUE_MODIFIER_PERMANENT = 0,
    ACTOR_VALUE_MODIFIER_TEMPORARY = 1,
    ACTOR_VALUE_MODIFIER_DAMAGE = 2
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();                                                                      // 00
    virtual float GetActorValue(const ActorValueInfo& arInfo);                                       // 08
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo);                              // 10
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);                                   // 18
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);                     // 20
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afDelta);                     // 28
    virtual void RestoreActorValue(ACTOR_VALUE_MODIFIER eModifier, const ActorValueInfo& arInfo, float afDelta);  // 30
    virtual float GetModifier(ACTOR_VALUE_MODIFIER eModifier, const ActorValueInfo& arInfo);         // 38
};

// The parts of the reference that come before its actor value owner.
class ActorReferencePrefix
{
public:
    virtual ~ActorReferencePrefix();

    void* pSourceFiles;     // 08
    unsigned int uiFlags;   // 10
    unsigned int uiFormID;  // 14
    unsigned short sInGameFormFlags;  // 18
    unsigned char cFormType;          // 1a
    void* pHandleRefObjectVtable;     // 20
    unsigned int uiHandleRefCount;    // 28
    void* pAnimationEventSinkVtable;  // 30
    void* pGraphManagerHolderVtable;  // 38
    void* pKeywordFormBaseVtable;     // 40
    void* pMagicTargetVtable;         // 48
    void* pMagicTargetList;           // 50
};

class Actor : public ActorReferencePrefix, public ActorValueOwner
{
};

void Actor_SetMaxWardPower(Actor* apActor, float afMaxWardPower);

struct ActorValue
{
    ActorValueInfo* pIndexedAVs[78];   // 000
    ActorValueInfo* pWardPower;        // 270
};

ActorValue& BSTSingletonImplicit_ActorValue_QInstance();

// Finds whether another effect still holds the same actor value.
struct FinishActiveEffectVisitor
{
    FinishActiveEffectVisitor(ActiveEffect* apEffect) : spEffect(apEffect), bFoundOther(false) {}

    BSTSmartPointer<ActiveEffect> spEffect;   // 00
    bool bFoundOther;                         // 08
};

BSContainer::ForEachResult BSTArray_ForEach_FinishActiveEffectVisitor(ActiveEffectArray* apArray, FinishActiveEffectVisitor& arVisitor);

// Finds the largest maximum ward magnitude among the target's other accumulating ward effects.
struct MaxWardMagnitudeVisitor
{
    MaxWardMagnitudeVisitor(ActiveEffect* apEffect, float afStart) : spEffect(apEffect), fMaxMagnitude(afStart) {}

    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect>& arEffect)
    {
        ActiveEffect* pOther = arEffect.pObject;
        if (pOther && pOther != spEffect.pObject && pOther->QEffectSetting()->GetArchetype() == 0x20)
        {
            AccumulatingValueModifierEffect* pAccumulating = static_cast<AccumulatingValueModifierEffect*>(arEffect.pObject);
            if (pAccumulating->actorValue == BSTSingletonImplicit_ActorValue_QInstance().pWardPower &&
                pAccumulating->fMaximumMagnitude > fMaxMagnitude)
            {
                fMaxMagnitude = pAccumulating->fMaximumMagnitude;
            }
        }
        return BSContainer::kContinue;
    }

    BSTSmartPointer<ActiveEffect> spEffect;   // 00
    float fMaxMagnitude;                      // 08
};

// src: PC_PDB_2019 0x140c4d4b0
void AccumulatingValueModifierEffect::Finish()
{
    ValueModifierEffect::Finish();
    if (pTarget)
    {
        Actor* pActor = pTarget->GetTargetAsActor();
        if (pActor)
        {
            FinishActiveEffectVisitor visitor(this);
            bool bFoundOther = false;
            ActiveEffectList* pList = pTarget->GetActiveEffectList();
            if (pList)
            {
                ++pList->cIterating;
                BSTArray_ForEach_FinishActiveEffectVisitor(&pList->Effects, visitor);
                --pList->cIterating;
                bFoundOther = visitor.bFoundOther;
            }
            if (!bFoundOther)
            {
                float fDamage = pActor->GetModifier(ACTOR_VALUE_MODIFIER_DAMAGE, *actorValue);
                if (fDamage > 0.0f)
                {
                    pActor->RestoreActorValue(ACTOR_VALUE_MODIFIER_DAMAGE, *actorValue, -(fDamage + 1.0f));
                }
            }

            if (actorValue == BSTSingletonImplicit_ActorValue_QInstance().pWardPower)
            {
                MaxWardMagnitudeVisitor visitor2(this, -1.0f);
                ActiveEffectList* pWardList = pTarget->GetActiveEffectList();
                if (pWardList)
                {
                    ++pWardList->cIterating;
                    for (ActiveEffectArray::iterator it = pWardList->Effects.begin(), itEnd = pWardList->Effects.end(); it != itEnd; ++it)
                    {
                        visitor2(*it);
                    }
                    --pWardList->cIterating;
                }
                Actor_SetMaxWardPower(pActor, visitor2.fMaxMagnitude);
            }
        }
    }
}
}   // namespace ns_AccumulatingValueModifierEffect_Finish
