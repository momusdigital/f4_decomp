// Functions of game/ai/combat/CombatTacticalUtilities in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "Setting.h"
#include <float.h>
#include <math.h>
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSUntypedPointerHandle_21_5.h"
#include <new>
#include "shared/CombatRange.h"
#include "BSTSingletonImplicit.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "types/BGSExplosionData.h"
#include "types/DestructibleObjectData.h"
#include "types/CombatBehaviorThread.h"
#include "types/CombatBlackboard.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatEventSource.h"

// @f4 0x1409b6040  game/ai/combat/CombatTacticalUtilities.cpp:410
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatTacticalUtilities_CalculateAlternateTargetDPS {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern float DEG_45_CombatTacticalUtilities;

class Actor;
class BGSKeyword;
class CombatController;
class CombatGroup;
class ActorValueInfo;
class TESBoundObject : public TESForm
{
};

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR : public TESForm
{
public:
    uint8_t unknown020[0xc0 - 0x20];
    OBJ_REFR data;
    uint8_t unknown0e8[0x110 - 0xe8];
    const BGSKeyword* CheckKeywordAttraction(const TESObjectREFR& arOther) const;
    bool IsAnOwner(const Actor* apActor, bool abFlag1, bool abFlag2) const;
};

class CombatGroup
{
public:
    uint8_t unknown000[0x30];
    uint32_t MemberArray_iSize;
};

class CombatController
{
public:
    uint8_t unknown000[0x40];
    CombatGroup* pCombatGroup;
};

class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x328 - 0x110];
    CombatController* pCombatController;
    uint8_t unknown330[0x490 - 0x330];
    bool CanAimAtPoint(const NiPoint3& arPoint, float afTolerance) const;
    float GetDamagePerSecond(Actor* apTarget);
    float GetArmorRating() const;
};



class BGSExplosion : public TESForm
{
public:
    uint8_t unknown020[0xd8 - 0x20];
    BGSExplosionData Data;
};

class BGSAttractionRule
{
public:
    uint8_t unknown000[0x2d];
    uint8_t Data_bCombatTarget;
};

class BGSKeyword
{
public:
    static BGSAttractionRule* GetAttractionRuleForKeyword(const BGSKeyword* apKeyword);
};

template <class A, class B>
struct BSTTuple
{
    A First;
    B Second;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    ~BSScrapArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }
    struct Iter
    {
        T* p;
        explicit Iter(T* q) : p(q) {}
        T& operator*() const { return *p; }
        T* operator->() const { return p; }
        Iter& operator++() { ++p; return *this; }
        bool operator!=(const Iter& o) const { return p != o.p; }
    };
    Iter begin() { T* first = static_cast<T*>(this->data); if (!this->size) first = 0; return Iter(first); }
    Iter end() { T* last; if (!this->size) last = 0; else last = static_cast<T*>(this->data) + this->size; return Iter(last); }
};


class BGSDestructibleObjectForm
{
public:
    uint8_t unknown000[8];
    DestructibleObjectData* pData;
    static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);
    static bool CalculateDangerousExplosionResults(TESObjectREFR& arReference, float afDPS, float afTime, BSScrapArray<BSTTuple<BGSExplosion*, float> >& arArray);
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apReference, const NiPoint3& arPoint);
    static float CalculateBoundDistanceSquared(const TESObjectREFR& arReference, const NiPoint3& arPoint);
};

class CombatFormulas
{
public:
    static float CalcExplosionPower(float afInnerRadius, float afOuterRadius, float afDistance);
    static float CalcResistedPercentage(const ActorValueInfo& arInfo, float afDamage, float afArmorRating);
};


class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t unknown000[0xa8];
    ActorValueInfo* pDAMAGE_RESISTANCE;
};

extern SettingT<GameSettingCollection> fCombatAlternateTargetSearchDistance;
extern SettingT<GameSettingCollection> fCombatAlternateTargetSearchBoundDistance;
extern SettingT<GameSettingCollection> fCombatAlternateTargetDPSMult;
extern SettingT<GameSettingCollection> fCombatAlternateTargetAttackTime;
extern SettingT<GameSettingCollection> fCombatAlternateTargetAttractionMaximumRange;
extern SettingT<GameSettingCollection> iCombatAlternateTargetAttractionMinGroupCount;

class CombatTacticalUtilities
{
public:
    static float CalculateAlternateTargetDPS(Actor& arActor, Actor& arTarget, TESObjectREFR& arAlternateTarget, const CombatRange& arRange);
};

// src: PC_PDB_2019 0x1409b6040
float CombatTacticalUtilities::CalculateAlternateTargetDPS(Actor& arActor, Actor& arTarget, TESObjectREFR& arAlternateTarget, const CombatRange& arRange)
{
    float fResult = -FLT_MAX;
    Actor* pAlternateActor = arAlternateTarget.cFormType == 0x41 ? reinterpret_cast<Actor*>(&arAlternateTarget) : 0; // kFormType // Q14: the alternate target viewed as an actor, kept for the bytes (the PDB lists no such local)
    if (pAlternateActor != 0)
        goto Done;
    bool bFormFlag023 = ((arAlternateTarget.iFormFlags >> 23) & 1) != 0; // Q14: form flag bit 23, kept for the bytes (the PDB lists no such local)
    if (bFormFlag023)
        goto Done;
    bool bFormFlag011 = ((arAlternateTarget.iFormFlags >> 11) & 1) != 0; // Q14: form flag bit 11, kept for the bytes (the PDB lists no such local)
    if (bFormFlag011)
        goto Done;
    bool bFormFlag005 = ((arAlternateTarget.iFormFlags >> 5) & 1) != 0; // Q14: form flag bit 5, kept for the bytes (the PDB lists no such local)
    if (bFormFlag005)
        goto Done;

    float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(&arActor, arAlternateTarget.data.Location);
    if (fDistanceSquared >= arRange.fMinRange * arRange.fMinRange && fDistanceSquared <= arRange.fMaxRange * arRange.fMaxRange)
    {
        BGSDestructibleObjectForm* pDestructionForm = BGSDestructibleObjectForm::GetDestructionForm(arAlternateTarget.data.pObjectReference);
        if (pDestructionForm->pData != 0 && (pDestructionForm->pData->cFlags & 0x80) > 0)
        {
            float fTargetDistanceSquared = CombatUtilities::CalculateDistanceSquared(&arTarget, arAlternateTarget.data.Location);
            if (fTargetDistanceSquared < fCombatAlternateTargetSearchDistance.Float() * fCombatAlternateTargetSearchDistance.Float())
            {
                if (arActor.CanAimAtPoint(arAlternateTarget.data.Location, DEG_45_CombatTacticalUtilities))
                {
                    float fSearchBoundDistance = fCombatAlternateTargetSearchBoundDistance.Float(); // Q14: the search bound distance, kept for the bytes (the PDB lists no such local)
                    float fBoundDistanceSquared = CombatUtilities::CalculateBoundDistanceSquared(arAlternateTarget, arTarget.data.Location);
                    if (fBoundDistanceSquared < fSearchBoundDistance * fSearchBoundDistance)
                    {
                        BSScrapArray<BSTTuple<BGSExplosion*, float> > explosionArray;
                        float fDPS = arActor.GetDamagePerSecond(0);
                        if (BGSDestructibleObjectForm::CalculateDangerousExplosionResults(arAlternateTarget, fDPS, fCombatAlternateTargetAttackTime.Float(), explosionArray))
                        {
                            float fDistance = sqrtf(fTargetDistanceSquared);
                            float fExplosionDamage = 0.0f;
                            float fTargetDPS = arActor.GetDamagePerSecond(&arTarget);
                            for (auto& arTuple : explosionArray)
                            {
                                BGSExplosion* pExplosion = arTuple.First;
                                float fBaseDamage = pExplosion->Data.fDamage; // Q14: the explosion base damage, kept for the bytes (the PDB lists no such local)
                                float fDamage = CombatFormulas::CalcExplosionPower(pExplosion->Data.fInnerRadius, pExplosion->Data.fOuterRadius, fDistance) * fBaseDamage;
                                float fResistedDamage;
                                if (fDamage > 0.0f)
                                {
                                    ActorValueInfo* pDamageResistance = ActorValue::QInstance().pDAMAGE_RESISTANCE; // Q14: the damage resistance info, kept for the bytes (the PDB lists no such local)
                                    fResistedDamage = CombatFormulas::CalcResistedPercentage(*pDamageResistance, fDamage, arTarget.GetArmorRating()) * fDamage;
                                }
                                else
                                    fResistedDamage = 0.0f;
                                fExplosionDamage += fResistedDamage;
                                float fCandidate = fExplosionDamage / arTuple.Second - fCombatAlternateTargetDPSMult.Float() * fTargetDPS;
                                if (fResult <= fCandidate)
                                    fResult = fCandidate;
                            }
                        }
                    }
                }
            }
        }
    }
    if (fResult > 0.0f)
        goto Done;

    bool bActorInGameFlag = ((arActor.sInGameFormFlags >> 5) & 1) != 0; // Q14: the actor in-game flag bit, kept for the bytes (the PDB lists no such local)
    bool bAlternateInGameFlag = ((arAlternateTarget.sInGameFormFlags >> 5) & 1) != 0; // Q14: the alternate target in-game flag bit, kept for the bytes (the PDB lists no such local)
    if (bActorInGameFlag && bAlternateInGameFlag &&
        fDistanceSquared < fCombatAlternateTargetAttractionMaximumRange.Float() * fCombatAlternateTargetAttractionMaximumRange.Float() &&
        arActor.pCombatController != 0 &&
        arActor.pCombatController->pCombatGroup->MemberArray_iSize >= static_cast<uint32_t>(iCombatAlternateTargetAttractionMinGroupCount.uValue.i) &&
        fDistanceSquared >= arRange.fMinRange * arRange.fMinRange &&
        fDistanceSquared <= arRange.fMaxRange * arRange.fMaxRange &&
        arActor.CanAimAtPoint(arAlternateTarget.data.Location, DEG_45_CombatTacticalUtilities))
    {
        const BGSKeyword* pKeyword = arActor.CheckKeywordAttraction(arAlternateTarget);
        if (pKeyword != 0)
        {
            BGSAttractionRule* pRule = BGSKeyword::GetAttractionRuleForKeyword(pKeyword);
            if (pRule != 0 && pRule->Data_bCombatTarget != 0 && arAlternateTarget.IsAnOwner(&arTarget, true, true))
                fResult = 1.0f - fDistanceSquared / (fCombatAlternateTargetAttractionMaximumRange.Float() * fCombatAlternateTargetAttractionMaximumRange.Float());
        }
    }
Done:
    return fResult;
}
}   // namespace ns_CombatTacticalUtilities_CalculateAlternateTargetDPS
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1409b6a50  game/ai/combat/CombatTacticalUtilities.cpp:482
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_CombatTacticalUtilities_lambda_be87cff8_operator_call {
// src: PDB 1.10.155 0x1409b6a50
// src: PDB 1.10.155 (class, members, methods, layouts and parameter names of the stand-in types; untouched ranges are gaps named by their offset)

#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class template over the kit's untyped handle: the copy constructor)
template <class T, class THandle>
class BSPointerHandle : public THandle
{
public:
    BSPointerHandle(const BSPointerHandle& ahThat) : THandle(ahThat) {}
};

class CombatBehaviorResource;
class CombatController;
class CombatBehaviorController;
class Actor;


// src: PDB 1.10.155 (the struct template, its members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const TFirst& arFirst, const TSecond& arSecond) : First(arFirst), Second(arSecond) {}
    BSTTuple(const BSTTuple& arOtherPair) : First(arOtherPair.First), Second(arOtherPair.Second) {}

    TFirst First;
    TSecond Second;
};

// src: PDB 1.10.155 (class over the kit's allocator and base, operator[], InsertUninitialized, Insert and ConstructItems)
template <class TElement, class TArrayAllocator>
class BSTArray : public TArrayAllocator, public BSTArrayBase
{
public:
    TElement& operator[](unsigned int auiIndex) { return TArrayAllocator::data[auiIndex]; }
    const TElement& operator[](unsigned int auiIndex) const { return static_cast<const TElement*>(TArrayAllocator::data)[auiIndex]; }

    bool InsertUninitialized(unsigned int auiIndex)
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<TArrayAllocator>(this), TArrayAllocator::QBuffer(), TArrayAllocator::QAllocSize(), auiIndex, sizeof(TElement));
    }

    template <class TConstructArg>
    void ConstructItems(unsigned int auiStartIndex, unsigned int auiCount, TConstructArg aArg)
    {
        TElement* pItem = static_cast<TElement*>(TArrayAllocator::QBuffer()) + auiStartIndex;
        for (unsigned int uiIndex = 0; uiIndex < auiCount; ++uiIndex)
        {
            new (pItem) TElement(aArg);
            ++pItem;
        }
    }

    bool Insert(unsigned int auiIndex, const TElement& arValue)
    {
        bool bInserted = InsertUninitialized(auiIndex);
        if (bInserted)
            ConstructItems<const TElement&>(auiIndex, 1, arValue);
        return bInserted;
    }
};


// src: PDB 1.10.155 (enumeration)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}



// src: PDB 1.10.155 (class, GetResource with its parameters; the size, 0x78)
class CombatBehaviorController
{
public:
    bool GetResource(const BSFixedString& arResourceID, NiPointer<CombatBehaviorResource>& arspResource);

    uint8_t unknown000[0x78];
};

// src: PDB 1.10.155 (base, member; the size, 0x58)
class CombatBehaviorResource : public NiRefObject
{
public:
    uint8_t unknown010[0x30];
    BSTArray<BSTTuple<unsigned int, CombatBehaviorThread*>, BSTArrayHeapAllocator> ThreadArray;    // 0x40
};

// src: PDB 1.10.155 (base, member; the size, 0x190)
class CombatController : public CombatEventSource
{
public:
    uint8_t unknown040[0x18];
    CombatBlackboard* pCombatBlackboard;            // 0x58
    CombatBehaviorController* pBehaviorController;  // 0x60
    uint8_t unknown068[0x128];
};

// src: PDB 1.10.155 (class template, member; the size, 0x4)
template <class T>
class CombatFlagsT
{
};

// src: PDB 1.10.155 (explicit specialization, the Flags member, its constructor and its conversion)
template <>
class CombatFlagsT<int>
{
public:
    CombatFlagsT(int aiFlags) : Flags(aiFlags) {}
    operator int() const { return Flags; }

    int Flags;    // 0x00
};



// src: PDB 1.10.155 (base, members, the methods used; the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorHandle();
    // Actor::IsPathing (src: PDB 1.10.155): the shared map has no name at this address.
    bool IsPathing() const;

    uint8_t unknown110[0x218];
    CombatController* pCombatController;    // 0x328
    uint8_t unknown330[0x160];
};

class lambda_be87cff8af2b271e3c28f2b28210baab;

// src: PDB 1.10.155 (class, the static methods used)
class CombatTacticalUtilities
{
    friend class lambda_be87cff8af2b271e3c28f2b28210baab;

protected:
    static bool CheckPartner(Actor& arActor, Actor& arPartner, CombatFlagsT<int> aFlags);
};

// src: PDB 1.10.155 (class, the static method used)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

namespace CombatCoverActorUtilities
{
    bool IsActorUsingCover(const Actor& arActor);
}

namespace TupleUtils
{
    // src: PDB 1.10.155 (struct template, its call operator)
    template <class TFirst, class TSecond>
    struct SecondObjectReverseSortingFunctor
    {
        int operator()(const BSTTuple<TFirst, TSecond>& a, const BSTTuple<TFirst, TSecond>& b) const
        {
            int r = 0;
            if (a.Second > b.Second)
                r = 1;
            else if (b.Second > a.Second)
                r = -1;
            return -r;
        }
    };
}

// src: PDB 1.10.155 (class over the kit's allocator and base; the size, 0x20)
template <class TElement>
class BSScrapArray : public BSTArray<TElement, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (the sorted-array range search over the array, the key and the comparison)
template <class TSearchArray, class TSearchKey, class TSearchCompare>
static inline int SearchRange(const TSearchArray& array, const TSearchKey& key, const TSearchCompare& compare, int low, int high, unsigned int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != (unsigned int)-1)
            return low;
        int mid = low + ((high - low) >> 1);
        int result = compare(key, array[mid]);
        if (result > 0)
            low = mid + 1;
        else if (result < 0)
            high = mid - 1;
        else
        {
            found = mid;
            foundExact = true;
        }
    }
    return low;
}

template <class TElement, class TCompare, class TArrayAllocator, class TSearchKey>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<TElement, TArrayAllocator>& arArray, const TSearchKey& arKey, const TCompare& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiResult = (unsigned int)-1;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else
    {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, uiResult, arbFoundExact);
        if (uiResult == (unsigned int)-1)
            uiResult = iLow;
    }
    return uiResult;
}

template <class TElement, class TCompare, class TArrayAllocator, class TSearchKey>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<TElement, TArrayAllocator>& arArray, const TSearchKey& arKey, const TCompare& arFunctor)
{
    bool bFoundExact;
    return FindFirstGreaterEqualSorted(arArray, arKey, arFunctor, bFoundExact);
}

template <class TElement, class TCompare, class TArrayAllocator>
unsigned int SortedInsert(BSTArray<TElement, TArrayAllocator>& arArray, const TElement& arValue, const TCompare& arFunctor)
{
    unsigned int uiIndex = FindFirstGreaterEqualSorted(arArray, arValue, arFunctor);
    if (uiIndex != (unsigned int)-1)
        arArray.Insert(uiIndex, arValue);
    return uiIndex;
}

extern const float fCombatFindPartnerUsingCoverScoreMult_uValue_str;    // fCombatFindPartnerUsingCoverScoreMult's value
extern const float fCombatFindPartnerPathingScoreMult_uValue_str;    // fCombatFindPartnerPathingScoreMult's value

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the class, its capture members in the compiler's order and the call operator)
class lambda_be87cff8af2b271e3c28f2b28210baab
{
public:
    BSContainer::ForEachResult operator()(Actor* apMember) const;

    Actor& arActor;                                                                                 // 0x00
    float& fmaxDistanceSquared;                                                                     // 0x08
    CombatFlagsT<int>& aFlags;                                                                      // 0x10
    BSScrapArray<BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float> >& partnerScoreArray;    // 0x18
};

BSContainer::ForEachResult lambda_be87cff8af2b271e3c28f2b28210baab::operator()(Actor* apMember) const
{
    CombatController* pCombatController = apMember->pCombatController;  // Q14: taken before the distance, kept for the bytes (the PDB lists no such local); 492 B with it (exact), 492 B without it, 23 bytes differ
    float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(&arActor, apMember);
    if (pCombatController && fDistanceSquared < fmaxDistanceSquared)
    {
        BSAutoLock<BSSpinLock> guard(pCombatController->Lock);
        if (CombatTacticalUtilities::CheckPartner(arActor, *apMember, aFlags))
        {
            float fScore = fmaxDistanceSquared / fDistanceSquared;
            fScore *= CombatCoverActorUtilities::IsActorUsingCover(*apMember) ? fCombatFindPartnerUsingCoverScoreMult_uValue_str : 1.0f;
            float fWeight = 1.0f;
            if (apMember->IsPathing())
                fWeight = fCombatFindPartnerPathingScoreMult_uValue_str;
            SortedInsert(partnerScoreArray, BSTTuple<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>(apMember->GetActorHandle(), fWeight * fScore), TupleUtils::SecondObjectReverseSortingFunctor<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, float>());
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatTacticalUtilities_lambda_be87cff8_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
