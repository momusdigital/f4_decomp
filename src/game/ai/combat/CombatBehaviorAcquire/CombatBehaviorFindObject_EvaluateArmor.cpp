#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

#include "Actor.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "Setting.h"

#include <float.h>
#include <intrin.h>
#include <string.h>
#include "SEX.h"
#include "NiPointer.h"
#include "BSExtraData.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatController.h"
#include "types/TESContainer.h"


class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;
};

inline void ReleaseInstance(TBO_InstanceData* apData)
{
    if (apData && _InterlockedDecrement(&apData->uiRefCount) == 0)
        delete apData;
}

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apData);
    BGSObjectInstance(const BGSObjectInstance& arOther);
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    ~BGSObjectInstance()
    {
        ReleaseInstance(pInstanceData);
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESObjectARMO
{
    unsigned char UnusedArmorFields[0x2A4];

public:
    struct InstanceData : TBO_InstanceData
    {
        unsigned char UnusedInstanceFields[0x44];
        unsigned short usArmorRating;
    };

    unsigned short usBaseArmorRating;
};

template<>
class BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    ~BSTSmartPointer()
    {
        ReleaseInstance(pPtr);
    }

    TBO_InstanceData* pPtr;
};

typedef BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> ArmorInstancePtr;

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    T* QBuffer() { return static_cast<T*>(this->data); }

private:
    struct IndexCursor
    {
        T* Buffer;
        uint32_t Index;

        bool IsBefore(const IndexCursor& other) const { return Index < other.Index; }
        T& operator*() const { return Buffer[Index]; }
        IndexCursor& operator++() { ++Index; return *this; }
    };

public:
    void DestructItems(uint32_t start, uint32_t count)
    {
        T* buffer = QBuffer() + start;
        IndexCursor item = {buffer, 0};
        const IndexCursor end = {buffer, count};
        for (; item.IsBefore(end); ++item)
            (*item).~T();
    }

    ~BSScrapArray()
    {
        if (this->data)
        {
            DestructItems(0, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }
};

namespace InteractionUtils
{
struct MarkerNode
{
    NiPoint3 Position;
    unsigned char UnusedNodeFields[0x14];
    float fHeading;
};

struct MarkerData
{
    uint32_t uiIndex;
    BSScrapArray<MarkerNode> EntryPoints;
};

}


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

extern const float real_bf800000;
extern const NiPoint3 NiPoint3_ZERO;
extern SettingT<GameSettingCollection> fCombatAcquireArmorFindBatteryDistance;
extern const float real_3f800000;
extern const float real_7f7fffff;
extern SettingT<GameSettingCollection> fCombatAcquireObjectPickupSecondaryItemScoreMult;
extern SettingT<GameSettingCollection> fCombatAcquireObjectMinimumDefensiveScoreMult;
extern SettingT<GameSettingCollection> fCombatAcquireObjectScoreRatioMax;

inline ObjectRefHandle EmptyObjectRefHandle()
{
    ObjectRefHandle handle;
    handle.iBits = 0;
    return handle;
}

class CombatAcquireObject
{
public:
    CombatAcquireObject()
        : hObject(EmptyObjectRefHandle()), Object(nullptr, nullptr), fRadius(real_bf800000),
          Position(NiPoint3_ZERO), fHeading(-FLT_MAX)
    {
    }
    CombatAcquireObject(const ObjectRefHandle& arHandle, const BGSObjectInstance& arObject,
                        float afRadius, const NiPoint3& arPosition, float afHeading = -FLT_MAX)
        : hObject(arHandle), Object(arObject), fRadius(afRadius), Position(arPosition), fHeading(afHeading)
    {
    }

    ObjectRefHandle hObject;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Position;
    float fHeading;
};

struct CombatRange
{
    float FractionOf(float value) const
    {
        return (value - fMin) / (fMax - fMin);
    }

    float Interpolate(float fraction) const
    {
        return (fMax - fMin) * fraction + fMin;
    }

    float MapTo(float value, const CombatRange& output) const
    {
        return output.Interpolate(FractionOf(value));
    }

    float fMin;
    float fMax;
};

enum ACQUIRE_RESULT
{
    kRejected = 0,
    kNeedsBattery = 10,
    kAvailable = 13
};

class CombatPath;


class CombatBehaviorFindObject
{
public:
    class SearchData
    {
    public:
        ACQUIRE_RESULT CheckLocation(const BGSWorldLocation& arLocation, float afDistanceSquared) const;

        CombatController* pCombatController;
        Actor* pAttacker;
        float fAttackerRadius;
        float fAttackerSpeed;
        BGSWorldLocation AttackerWorldLocation;
        BGSWorldLocation TargetWorldLocation;
        float fCurrentOffensiveScore;
        float fCurrentDefensiveScore;
        CombatRange AcquireRange;
        bool bTargetUnreachable;
    };

    class ObjectData;
    typedef BSTArray<ObjectData, BSTArrayHeapAllocator> ObjectArrayStorage;

protected:
    void EvaluateArmor(TESObjectREFR* apArmorRef, float afDistanceSquared, const SearchData& arSearchData);

private:
    ObjectArrayStorage ObjectArray;
    NiPointer<CombatPath> spPath;
};

extern bool TESObjectREFR_IsAnOwner(const TESObjectREFR*, const Actor*, bool, bool);
extern SEX Actor_GetAnimationSex(const Actor*);
namespace InteractionUtils
{
bool GetAllAvailableEntryPoints(TESObjectREFR&, const TESRace&, SEX, bool, bool,
                                TESObjectREFR&, BSScrapArray<MarkerData>&);
}
extern bool TESObjectREFR_GetMarkerUsed(TESObjectREFR*, uint32_t, bool);
extern const ActorHandle& Actor_GetActorHandle(Actor*, ActorHandle&);
extern const ActorHandle& TESObjectREFR_GetMarkerUser(const TESObjectREFR*, ActorHandle&, uint32_t, bool);
extern const ObjectRefHandle& TESObjectREFR_GetHandle(TESObjectREFR*, ObjectRefHandle&);
extern const BGSWorldLocation& TESObjectREFR_GetWorldLocation(const TESObjectREFR*, BGSWorldLocation&);
extern float TESObjectREFR_GetModelBoundXYSize(const TESObjectREFR*);

namespace PowerArmor
{
bool ReferenceHasBattery(TESObjectREFR& arReference);
bool IsPowerArmorBattery(const TESBoundObject* apObject);
TESObjectARMO* GetPowerArmorArmorObject(Actor& arActor, bool abForFirstPerson);
}

struct ReferencePtr
{
    explicit ReferencePtr(TESObjectREFR* apRetainedReference) : pRef(apRetainedReference) {}
    ~ReferencePtr()
    {
        if (pRef)
            pRef->DecRefCount();
    }

    TESObjectREFR* pRef;
};

class ReferenceLookupResult
{
public:
    ReferenceLookupResult() : pRef(nullptr) {}
    ~ReferenceLookupResult() { pRef = nullptr; }
    TESObjectREFR* Get() const { return pRef; }
    void Clear() { pRef = nullptr; }

    void Assign(TESObjectREFR* pointer)
    {
        TESObjectREFR* previous = pRef;
        if (previous != pointer)
        {
            if (pointer)
                pointer->IncRefCount();
            pRef = pointer;
            if (previous)
                previous->DecRefCount();
        }
    }

private:
    TESObjectREFR* pRef;
};
static_assert(sizeof(ReferenceLookupResult) == sizeof(TESObjectREFR*), "lookup output layout");

struct HandleEntry
{
    uint32_t Flags;
    uint32_t UnusedWord;
    BSHandleRefObject* Reference;
};
static_assert(sizeof(HandleEntry) == 0x10, "handle entry layout");
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle&, ReferenceLookupResult&);

extern void BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_dtor(void*);

const ENUM_FORM_ID kAmmoForm = AMMO_ID;

class FindObjectIterator
{
public:
    struct ObjectData
    {
        ObjectRefHandle hReference;
        BGSObjectInstance Object;
        float fDistanceSquared;
    };

    struct Results : BSScrapArrayAllocator
    {
        uint32_t size;
        ~Results() { BSTArray_FindObjectIterator_ObjectData_BSScrapArrayAllocator_dtor(this); }
        ObjectData* QBuffer() { return static_cast<ObjectData*>(data); }
    };

    FindObjectIterator(ENUM_FORM_ID aeType, TESObjectREFR* apAttacker,
                       const NiPoint3& arOrigin, float afSearchRadius);

    ENUM_FORM_ID eFormType;
    const TESBoundObject* pBaseFilter;
    ObjectRefHandle hSearchReference;
    unsigned char SearchState[4];
    float fSearchScore;
    Results Objects;
    NiPoint3 Origin;
    float fSearchRadius;
};

static_assert(sizeof(FindObjectIterator) == 0x50, "find-object iterator layout");
static_assert(offsetof(FindObjectIterator, Objects) == 0x20, "find-object array offset");
static_assert(offsetof(FindObjectIterator, Origin) == 0x40, "find-object origin offset");

class BGSLoadedReferenceCollection
{
public:
    void GatherObjects(FindObjectIterator& arIterator, uint32_t auiFlags);
};

extern BGSLoadedReferenceCollection* pLoadedReferenceCollection;

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    void* pStack;
};

class InventoryItemIterator
{
public:
    explicit InventoryItemIterator(const BGSInventoryItem* apItem) : pItem(apItem) {}
    bool operator!=(const InventoryItemIterator& arOther) const { return pItem != arOther.pItem; }
    const BGSInventoryItem& operator*() const { return *pItem; }
    void operator++() { ++pItem; }

private:
    const BGSInventoryItem* pItem;
};

class InventoryItems : public BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>
{
public:
    InventoryItemIterator begin() const
    {
        return InventoryItemIterator(size == 0 ? nullptr : static_cast<const BGSInventoryItem*>(data));
    }
    InventoryItemIterator end() const
    {
        return InventoryItemIterator(size == 0 ? nullptr : static_cast<const BGSInventoryItem*>(data) + size);
    }
};

class BGSInventoryList
{
public:
    unsigned char UnusedInventoryFields[0x58];
    InventoryItems Items;
    float fCachedWeight;
    ObjectRefHandle hOwner;
    BSReadWriteLock InventoryLock;
};

namespace BSContainer
{
enum ForEachResult { kStop, kContinue };
}

namespace ActorUtils
{
class ArmorRatingVisitorBase
{
public:
    ArmorRatingVisitorBase(const Actor& arActor, bool abApplyPerks);
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem, uint32_t auiStack);
    virtual void VisitArmor();

    const Actor* pActor;
    float fArmorRating;
    unsigned char UnusedVisitorBaseFields[0xC];
};

struct ArmorRatingEntry
{
    unsigned char UnusedArmorEntryFields[0x8];
};

class __declspec(align(16)) ArmorRatingVisitor : public ArmorRatingVisitorBase
{
public:
    ArmorRatingVisitor(const Actor& arActor, bool abApplyPerks)
        : ArmorRatingVisitorBase(arActor, abApplyPerks)
    {
        const BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&Ratings);
        Ratings.size = 0;
        Ratings.InitialReserve(allocator, 44, sizeof(ArmorRatingEntry));
    }

    void VisitArmor() override;

    BSScrapArray<ArmorRatingEntry> Ratings;
};
}

struct ContainerArmorVisitor
{
    BGSInventoryItem& ScratchItem;
    ActorUtils::ArmorRatingVisitor& Visitor;
};

extern TESContainer* TESObjectREFR_HasContainer(const TESObjectREFR*);
extern BSContainer::ForEachResult TESContainer_ForEachContainerObject_lambda_0fdc3fe5(TESContainer*, const ContainerArmorVisitor&);
extern BSExtraData* ExtraDataList_GetExtraData(ExtraDataList*, unsigned char);
extern void DispatchIfValid(const void*, void*, void*);
extern void BSReadWriteLock_LockForRead(BSReadWriteLock*);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock*);

template <class T>
struct InventoryReadLockPolicy
{
    static void Lock(T& arLock) { BSReadWriteLock_LockForRead(&arLock); }
    static void Unlock(T& arLock) { BSReadWriteLock_UnlockRead(&arLock); }
};

static_assert(sizeof(BGSWorldLocation) == 0x18, "World location size");
static_assert(sizeof(BGSObjectInstance) == 0x10, "Object instance size");
static_assert(sizeof(CombatAcquireObject) == 0x30, "Acquired object size");
static_assert(sizeof(InteractionUtils::MarkerData) == 0x28, "Marker size");
static_assert(sizeof(FindObjectIterator::ObjectData) == 0x20, "Found object size");
static_assert(sizeof(FindObjectIterator) == 0x50, "Search iterator size");
static_assert(sizeof(BGSInventoryList) == 0x80, "Inventory list size");
static_assert(sizeof(ActorUtils::ArmorRatingVisitorBase) == 0x20, "Armor visitor base size");

extern uint32_t BSTArray_Add_CombatBehaviorFindObject(CombatBehaviorFindObject::ObjectArrayStorage*, CombatAcquireObject,
                              CombatAcquireObject, float);

static_assert(sizeof(CombatBehaviorFindObject::ObjectArrayStorage) == 0x18, "object array layout");
static_assert(sizeof(CombatBehaviorFindObject) == 0x20, "find-object behavior layout");
static_assert(sizeof(CombatBehaviorFindObject::SearchData) == 0x60, "search data layout");

inline bool UsesRestrictedOwnership(const Actor& arActor)
{
    uint32_t flags;
    memcpy(&flags, arActor.m_uFlags, sizeof(flags));
    return ((flags >> 26) & 1) != 0;
}

__forceinline CombatAcquireObject MakeArmorObject(TESObjectREFR& arArmor,
                                                  const InteractionUtils::MarkerNode& arMarker)
{
    const BGSObjectInstance item(reinterpret_cast<TESForm*>(arArmor.data.pObjectReference), nullptr);
    const float fHeading = arMarker.fHeading;
    ObjectRefHandle armorHandle;
    return CombatAcquireObject(TESObjectREFR_GetHandle(&arArmor, armorHandle), item,
                               0.0f, arMarker.Position, fHeading);
}

// src: PC_PDB_2019 0x1410ceed0
void CombatBehaviorFindObject::EvaluateArmor(TESObjectREFR* apArmorRef, float afDistanceSquared,
                                            const SearchData& arSearchData)
{
    CombatAcquireObject batteryItem;
    BGSWorldLocation armorLocation;
    if (arSearchData.CheckLocation(TESObjectREFR_GetWorldLocation(apArmorRef, armorLocation), afDistanceSquared) != kAvailable ||
        !TESObjectREFR_IsAnOwner(apArmorRef, arSearchData.pAttacker, true, UsesRestrictedOwnership(*arSearchData.pAttacker)))
        return;

    BSScrapArray<InteractionUtils::MarkerData> markerArray;
    TESRace* pRace = arSearchData.pAttacker->pRace;
    if (!InteractionUtils::GetAllAvailableEntryPoints(
            *arSearchData.pAttacker, *pRace, Actor_GetAnimationSex(arSearchData.pAttacker), false, false, *apArmorRef, markerArray))
        return;

    if (TESObjectREFR_GetMarkerUsed(apArmorRef, markerArray.QBuffer()->uiIndex, false))
    {
        InteractionUtils::MarkerData* pMarker = markerArray.QBuffer();
        ActorHandle attackerHandle;
        const ActorHandle& attacker = Actor_GetActorHandle(arSearchData.pAttacker, attackerHandle);
        ActorHandle markerHandle;
        if (TESObjectREFR_GetMarkerUser(apArmorRef, markerHandle, pMarker->uiIndex, false).iBits != attacker.iBits)
            return;
    }

    if (!PowerArmor::ReferenceHasBattery(*apArmorRef) && !PowerArmor::ReferenceHasBattery(*arSearchData.pAttacker))
    {
        ACQUIRE_RESULT eResult;
        {
            FindObjectIterator batteryIterator(kAmmoForm, arSearchData.pAttacker, apArmorRef->data.Location, fCombatAcquireArmorFindBatteryDistance.uValue.f);
            uint32_t uiGatherFlags = 3 | (static_cast<uint32_t>(!UsesRestrictedOwnership(*arSearchData.pAttacker)) << 3);
            pLoadedReferenceCollection->GatherObjects(batteryIterator, uiGatherFlags);
            ReferenceLookupResult spbatteryRef;
            for (uint32_t uiIndex = 0; uiIndex < batteryIterator.Objects.size && !batteryItem.hObject.iBits; ++uiIndex)
            {
                const TESBoundObject* pCandidate = reinterpret_cast<const TESBoundObject*>(
                    batteryIterator.Objects.QBuffer()[uiIndex].Object.pObject);
                if (PowerArmor::IsPowerArmorBattery(pCandidate))
                {
                    spbatteryRef.Clear();
                    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(batteryIterator.Objects.QBuffer()[uiIndex].hReference, spbatteryRef);
                    if (TESObjectREFR* pBatteryRef = spbatteryRef.Get())
                    {
                        const ReferencePtr retained(pBatteryRef);
                        BGSWorldLocation batteryLocation;
                        if (arSearchData.CheckLocation(TESObjectREFR_GetWorldLocation(pBatteryRef, batteryLocation),
                                batteryIterator.Objects.QBuffer()[uiIndex].fDistanceSquared) != kRejected)
                        {
                            const FindObjectIterator::ObjectData* pBatteryList = batteryIterator.Objects.QBuffer();
                            float fRadius = TESObjectREFR_GetModelBoundXYSize(pBatteryRef);
                            ObjectRefHandle batteryHandle;
                            const ObjectRefHandle handle = TESObjectREFR_GetHandle(pBatteryRef, batteryHandle);
                            batteryItem = CombatAcquireObject(handle, pBatteryList[uiIndex].Object, fRadius, NiPoint3_ZERO);
                        }
                    }
                }
            }
            eResult = batteryItem.hObject.iBits ? kAvailable : kNeedsBattery;
        }
        if (eResult != kAvailable)
            return;
    }

    TESObjectARMO* pArmor = PowerArmor::GetPowerArmorArmorObject(*arSearchData.pAttacker, false);
    ArmorInstancePtr spinstanceData;
    BSExtraData* pInstanceExtra = ExtraDataList_GetExtraData(apArmorRef->spExtraList.pPtr, 0x35);
    if (pInstanceExtra)
        DispatchIfValid(pInstanceExtra, pArmor, &spinstanceData);
    const auto* pArmorInstance = static_cast<const TESObjectARMO::InstanceData*>(spinstanceData.pPtr);
    float fScore = pArmorInstance ? pArmorInstance->usArmorRating : pArmor->usBaseArmorRating;

    ActorUtils::ArmorRatingVisitor visitor(*arSearchData.pAttacker, false);
    if (BGSInventoryList* pInventory = apArmorRef->pInventoryList)
    {
        BSAutoLock<BSReadWriteLock, InventoryReadLockPolicy> lock(pInventory->InventoryLock);
        auto item = pInventory->Items.begin();
        const auto last = pInventory->Items.end();
        for (; item != last; ++item)
        {
            if (visitor(*item, 0xFFFFFFFFu) != BSContainer::kContinue)
                break;
        }
    }
    else if (TESContainer* pContainer = TESObjectREFR_HasContainer(apArmorRef))
    {
        const ContainerArmorVisitor containerVisitor = {BGSInventoryItem::GetScratchItem(), visitor};
        TESContainer_ForEachContainerObject_lambda_0fdc3fe5(pContainer, containerVisitor);
    }

    fScore += visitor.fArmorRating;
    const float fOne = real_3f800000;
    fScore *= batteryItem.hObject.iBits
        ? fCombatAcquireObjectPickupSecondaryItemScoreMult.uValue.f
        : fOne;
    float fCurrent = arSearchData.fCurrentDefensiveScore;
    if (fScore > fCurrent * fCombatAcquireObjectMinimumDefensiveScoreMult.uValue.f)
    {
        float fRange = arSearchData.AcquireRange.fMax;
        float fRatio = fCurrent > 0.0f ? fScore / fCurrent : real_7f7fffff;
        const float fFullRangeScoreRatio = fCombatAcquireObjectScoreRatioMax.uValue.f;
        if (fRatio < fFullRangeScoreRatio)
        {
            const CombatRange scoreRange = {fOne, fFullRangeScoreRatio};
            fRange = scoreRange.MapTo(fRatio, arSearchData.AcquireRange);
        }

        if (afDistanceSquared <= fRange * fRange)
        {
            InteractionUtils::MarkerNode* pEntry = markerArray.QBuffer()->EntryPoints.QBuffer();
            const CombatAcquireObject armorObject = MakeArmorObject(*apArmorRef, *pEntry);
            BSTArray_Add_CombatBehaviorFindObject(&ObjectArray, armorObject, batteryItem, fScore);
        }
    }
}

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const ObjectRefHandle& handle, ReferenceLookupResult& result)
{
    const uint32_t bits = handle.iBits;
    if (bits)
    {
        const uint32_t index = bits & 0x1fffff;
        const uint32_t generation = bits & 0x3e00000;
        const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        result.Assign(static_cast<TESObjectREFR*>(entry.Reference));

        const uint32_t flags = entry.Flags;
        if (!(flags & 0x4000000) || (flags & 0x3e00000) != generation ||
            result.Get()->m_uiRefCount >> 11 != index)
        {
            result.Assign(nullptr);
        }
    }
    else
    {
        result.Assign(nullptr);
    }
    return result.Get() != nullptr;
}
