#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include <float.h>
#include <intrin.h>
#include <math.h>
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/HandleManager.h"
#include "SEX.h"
#include "types/BGSWorldLocation.h"

// src: PC_PDB_2019 0x1410ce5f0 (function name and parameters)
// src: PDB 1.10.155 (class, struct, member, method, enumeration and parameter names and the layouts of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class BGSProjectile;
class CombatController;
class CombatInventory;
class CombatPath;
class TESAmmo;
class TESBoundObject;
class TESObjectWEAP;
class TESRace;

template <class TElement>
class BSScrapArray;

// src: PDB 1.10.155 (enumeration ACQUIRE_RESULT, the enumerators)
enum ACQUIRE_RESULT
{
    ACQUIRE_RESULT_DESTROYED = 0,
    ACQUIRE_RESULT_NO_AMMO = 10,
    ACQUIRE_RESULT_VALID = 13
};



// src: PDB 1.10.155 (Acquire and Release with their parameter): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(apPtr)->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, from its instance BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> (the parameter names are ours), the constructors, the destructor, members at their offsets, the size, 0x8)
template <class TPointerTarget, template <class> class TRefPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(TPointerTarget* apPtr);
    BSTSmartPointer(const BSTSmartPointer& arPtr);
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { TRefPolicy<TPointerTarget>::Release(pPtr); }

    TPointerTarget* pPtr;
};

// src: PDB 1.10.155 (base, virtual slots 0 to 18, the destructor, the size, 0x10)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (base, the constructors, the destructor, members at their offsets, the size, 0x10)
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData = 0);
    BGSObjectInstance(const BGSObjectInstance& arCopy);
    BGSObjectInstance& operator=(const BGSObjectInstance& arCopy);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

extern float real_bf800000;

// src: PDB 1.10.155 (the constructors, members at their offsets, the size, 0x30)
class CombatAcquireObject
{
public:
    CombatAcquireObject(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, const BGSObjectInstance& arObject, float afRadius, const NiPoint3& arLocation, float afAngle)
        : hRef(ahRef), Object(arObject), fRadius(afRadius), Location(arLocation), fAngle(afAngle)
    {
    }
    CombatAcquireObject()
        : Object(0, 0), fRadius(real_bf800000), Location(NiPoint3::ZERO), fAngle(-FLT_MAX)
    {
    }

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
    BGSObjectInstance Object;
    float fRadius;
    NiPoint3 Location;
    float fAngle;
};

// src: PDB 1.10.155 (class template, from its instances NiPointer<Actor>, NiPointer<TESObjectREFR> and NiPointer<NiAVObject> (the parameter names are ours), the destructor, the constructors, members at their offsets, the size, 0x8)
// src: PDB 1.10.155 (members at their offsets)
class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x160];
    TESForm* unknown180;
};

// src: PDB 1.10.155 (base)
class TESAmmo : public TESBoundObject
{
};

// src: PDB 1.10.155 (base, members at their offsets, the nested InstanceData and its pointer member, the weapon method)
class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        unsigned char unknown010[0x58];
        TESAmmo* pAmmo;
        unsigned char unknown070[0xc8];
    };

    struct Data
    {
        unsigned char unknown000[0x68];
        TESAmmo* pAmmo;
    };

    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apInstanceData) const;

    unsigned char unknown188[0x10];
    Data WeaponData;
};

// src: PDB 1.10.155 (base, the constructors, the destructor, the copy assignment, the accessors)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData)
        : BGSObjectInstance(apObject, apInstanceData)
    {
    }

    T* QObject() const { return static_cast<T*>(pObject); }
    // Q14: the instance data read as the caller's instance-data type (a stand-in accessor; the engine's QInstanceData names T::InstanceData, which TESAmmo and TESBoundObject lack here).
    template <class U> const U* QInstanceDataAs() const
    {
        return reinterpret_cast<const U*>(spInstanceData.pPtr);
    }
};

// src: PDB 1.10.155 (struct OBJ_REFR at its offset, the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    bool GetMarkerUsed(unsigned int uiIndex, bool bShared);
    unsigned int GetInventoryObjectCount(const TESBoundObject* apObject) const;

    unsigned char unknown030[0x90];
    OBJ_REFR data;
    unsigned char unknown0f0[0x20];
};

// TESObjectREFR::GetModelBoundXYSize: no name in the shared map at this address, so the placeholder name is kept.
float TESObjectREFR_GetModelBoundXYSize(TESObjectREFR* apRef);

// src: PDB 1.10.155 (base, the member at its offset, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    SEX GetSex() const;
    // Q14: stand-in inline accessor for bit 26 of the actor's flag word at 0x2d0 (the byte-wide negation in the caller needs a bool).
    bool IsPlayerTeammate() const { return (m_uFlags_Flags >> 26) & 1; }

    unsigned char unknown110[0x1c0];
    unsigned int m_uFlags_Flags;
    unsigned char unknown2d4[0x144];
    TESRace* pRace;
};

template <class TElement, class TAllocator> class BSTArray;

// src: PDB 1.10.155 (explicit specialization over the scrap allocator, from its instances BSScrapArray<InteractionUtils::MarkerData> and BSScrapArray<FindObjectIterator::ObjectData> (the parameter names are ours), the destructor, Clear, DestructItems and InitialReserve as the PDB names them, members at their offsets, the size, 0x20)
template <class TElement>
class BSTArray<TElement, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSTArray() { Clear(true); }

    void DestructItems(unsigned int auiStartIndex, unsigned int auiCount)
    {
        TElement* pItems = static_cast<TElement*>(this->QBuffer()) + auiStartIndex;
        for (unsigned int i = 0; i < auiCount; ++i)
            pItems[i].~TElement();
    }

    void Clear(bool abFreeMemory)
    {
        if (this->QBuffer())
        {
            DestructItems(0, this->size);
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }

    void InitialReserve(unsigned int auiCount)
    {
        BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(TElement));
    }

    TElement& operator[](unsigned int uiIndex) { return static_cast<TElement*>(this->QBuffer())[uiIndex]; }
};

// src: PDB 1.10.155 (class template, members at their offsets, the size, 0x18)
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int uiIndex) { return this->data[uiIndex]; }

    template <class TFirstObject, class TSecondObject, class TScoreValue> unsigned int Add(TFirstObject aFirst, TSecondObject aSecond, TScoreValue fThird);
};

// src: PDB 1.10.155 (class template, from its instance BSScrapArray<InteractionUtils::MarkerData> (the parameter names are ours), base, the size, 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (struct, members at their offsets, the size, 0x30)
namespace InteractionUtils
{
    struct EntryPoint
    {
        NiPoint3 Position;
        unsigned char unknown00c[0x4];
        const void* unknown010;
        unsigned char unknown018[0x8];
        float fRotation;
        unsigned char unknown024[0xc];
    };

    struct MarkerData
    {
        unsigned int iMarkerId;
        unsigned char unknown004[0x4];
        BSScrapArray<EntryPoint> EntriesA;
    };
}


// src: PDB 1.10.155 (class template, from its instance BSScrapArray<FindObjectIterator::ObjectData>, the constructors, members at their offsets, the size, 0x50)
class FindObjectIterator
{
public:
    struct ObjectData
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
        unsigned char unknown004[0x4];
        BGSObjectInstance Object;
        float fDistanceSquared;
        unsigned char unknown01c[0x4];
    };

    FindObjectIterator(TESBoundObject* apObject, TESObjectREFR* apActivatingRef, const NiPoint3& arSearchCenter, float afSearchRadius);

    unsigned int eFormType;
    unsigned char unknown004[0x4];
    TESBoundObject* pObject;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivatingRef;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentRef;
    float fCurrentDistanceSquared;
    BSScrapArray<ObjectData> ObjectArray;
    NiPoint3 SearchCenter;
    float fSearchRadius;
};

// src: PDB 1.10.155 (the method)
class BGSLoadedReferenceCollection
{
public:
    void GatherObjects(FindObjectIterator& arIterator, unsigned int uiFlags);
};

extern BGSLoadedReferenceCollection* pLoadedReferenceCollection;

template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// src: PDB 1.10.155 (the static method; the second template parameter is ours)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;

    // Q14: stand-in body, the const-handle look-up whose Actor instance is byte-equal to its kept copy; not verified at this instance's own address, so it is declared shaping (its visible body keeps the out-pointer's value in a saved register across the later calls).
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class template, from its instance BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> > (the parameter name is ours), base, the size, 0x8)
template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
};

namespace InteractionUtils
{
    bool GetAllAvailableEntryPoints(TESObjectREFR& arRef, const TESRace& arRace, SEX eSex, bool bFirstUnused, bool bSecondUnused, TESObjectREFR& arOtherRef, BSScrapArray<MarkerData>& arMarkers);
}

// src: PDB 1.10.155 (members at their offsets, the size, 0xc0)
class CombatState
{
public:
    unsigned char unknown000[0x3c];
    NiPoint3 TargetLastVisibleLocation;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x190)
class CombatController
{
public:
    unsigned char unknown000[0x48];
    // Q14: stand-in inline accessor; reading the inventory through it gives the receiver loads of the original.
    CombatInventory* GetCombatInventory() const { return pCombatInventory; }

    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
};

// src: PDB 1.10.155 (the member at its offset)
class CombatBehaviorController
{
public:
    unsigned char unknown000[0x68];
    CombatController* pCombatController;
};

// src: PDB 1.10.155 (the member at its offset)
class CombatBehaviorThread
{
public:
    unsigned char unknown000[0x158];
    CombatBehaviorController* pController;
};

// The current thread's combat behaviour thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155 (the methods)
class CombatInventory
{
public:
    bool HasItem(const BGSObjectInstance& arItem) const;
    float CalculateItemScore(const BGSObjectInstance& arItem, TESForm* apForm) const;
};

// src: PDB 1.10.155 (the static methods)
class CombatUtilities
{
public:
    static float CalculateItemMaxRange(Actor* apAttacker, const BGSObjectInstance& arItem, TESForm* apForm);
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint);
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x3)
class ActorStance
{
public:
    // Q14: stand-in member-wise zeroing constructor (the stores then use the zero register, as in the original).
    ActorStance() : ucStance(0), ucStanceModifier(0), bMirrored(false) {}
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// src: PDB 1.10.155 (the nested enumeration PRIORITY and its enumerators, the destructor, the virtual slot of the exact-aim check, the size, 0x40)
class CombatAimController
{
public:
    enum PRIORITY
    {
        NONE = 0
    };

    virtual ~CombatAimController();
};

// src: PDB 1.10.155 (base, the constructor, members at their offsets, the size, 0xd0)
class CombatProjectileAimController : public CombatAimController
{
public:
    CombatProjectileAimController(CombatController* apController, BGSProjectile* apProjectile, const BGSObjectInstance& arItem, NiAVObject* apObject, float fMaxRange, PRIORITY ePriority);
    virtual bool CheckExactAim(const ActorStance& arStance, const NiPoint3& arFirst, const NiPoint3& arSecond, const NiPoint3& arThird);

    unsigned char unknown008[0xb0];
    NiPointer<NiAVObject> spFireNode;
    unsigned char unknown0c0[0x8];
    BSFixedString FireNodeName;
};

// src: PDB 1.10.155 (class, members at their offsets, the size, 0x60, the nested ObjectData and SearchData; the ObjectArray member is at the start)
class CombatRange
{
public:
    float Interpolate(float afFraction) const { return fMinRange + afFraction * (fMaxRange - fMinRange); }

    float fMinRange;
    float fMaxRange;
};

class CombatBehaviorFindObject
{
public:
    class ObjectData
    {
    public:
        CombatAcquireObject Object;
        CombatAcquireObject SecondaryObject;
        float fScore;
    };

    class SearchData
    {
    public:
        ACQUIRE_RESULT CheckLocation(const BGSWorldLocation& arLocation, float fDistanceSquared) const;

        CombatController* pCombatController;
        Actor* pAttacker;
        unsigned char unknown010[0x38];
        float fCurrentOffensiveScore;
        float fCurrentDefensiveScore;
        CombatRange AcquireRange;
        bool bTargetUnreachable;
        unsigned char unknown059[0x7];
    };

    BSTArray<ObjectData, BSTArrayHeapAllocator> ObjectArray;
    NiPointer<CombatPath> spPath;

protected:
    void EvaluateTurret(TESObjectREFR* apTurret, float afDistanceSquared, const SearchData& arSearchData);
};

float GetAngleDelta(float fFirst, float fSecond);

extern float fCombatAcquireTurretTargetAngleThreshold_uValue_str;
extern float DEG_1_CombatBehaviorAcquire;
extern float fCombatAcquireTurretFindAmmoDistance_uValue_str;
extern float real_3f800000;
extern float fCombatAcquireObjectPickupSecondaryItemScoreMult_uValue_str;
extern float fCombatAcquireObjectMinimumOffensiveScoreMult_uValue_str;
extern float real_7f7fffff;
extern float fCombatAcquireObjectScoreRatioMax_uValue_str;

// src: PC_PDB_2019 0x1410ce5f0
struct __declspec(align(8)) NiPoint3A8 : public NiPoint3A {};
static __forceinline NiPoint3A8 SubPoint3A(float fx, float fy, float fz) { NiPoint3A8 r; r.x = fx; r.y = fy; r.z = fz; return r; }
void CombatBehaviorFindObject::EvaluateTurret(TESObjectREFR* apTurret, float afDistanceSquared, const SearchData& arSearchData)
{
    CombatAcquireObject ammoItem;
    TESForm* pWeaponForm = apTurret->data.pObjectReference->unknown180;
    BGSObjectInstanceT<TESObjectWEAP> turretWeapon(pWeaponForm && pWeaponForm->cFormType == 0x2b ? static_cast<TESObjectWEAP*>(pWeaponForm) : 0, 0);

    if (arSearchData.CheckLocation(apTurret->GetWorldLocation(), afDistanceSquared) != ACQUIRE_RESULT_VALID)
        return;

    const TESObjectWEAP::InstanceData* pInstanceData = turretWeapon.QInstanceDataAs<TESObjectWEAP::InstanceData>();
    const NiPoint3& rTargetLocation = CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->TargetLastVisibleLocation;
    TESAmmo* pAmmo = pInstanceData ? pInstanceData->pAmmo : turretWeapon.QObject()->WeaponData.pAmmo;
    BGSProjectile* pProjectile = turretWeapon.QObject()->GetProjectile(pAmmo, pInstanceData);
    float fMaxRange = pProjectile ? CombatUtilities::CalculateItemMaxRange(arSearchData.pAttacker, turretWeapon, pAmmo) : 0.0f;

    if (CombatUtilities::CalculateDistanceSquared(apTurret, rTargetLocation) > fMaxRange * fMaxRange)
        return;

    if (fabsf(GetAngleDelta(SubPoint3A(rTargetLocation.x - apTurret->data.Location.x, rTargetLocation.y - apTurret->data.Location.y, rTargetLocation.z - apTurret->data.Location.z).GetZAngleFromVector(), apTurret->data.Angle.z)) > DEG_1_CombatBehaviorAcquire * fCombatAcquireTurretTargetAngleThreshold_uValue_str)
        return;

    BSScrapArray<InteractionUtils::MarkerData> markerArray;
    const TESRace* pRace = arSearchData.pAttacker->pRace;
    if (!InteractionUtils::GetAllAvailableEntryPoints(*arSearchData.pAttacker, *pRace, arSearchData.pAttacker->GetSex(), false, false, *apTurret, markerArray)) return;
    if (apTurret->GetMarkerUsed(markerArray[0].iMarkerId, false)) return;
    ACQUIRE_RESULT eResult = ACQUIRE_RESULT_VALID;
    if (pAmmo && apTurret->GetInventoryObjectCount(pAmmo) == 0 && !arSearchData.pCombatController->GetCombatInventory()->HasItem(pAmmo))
    {
        FindObjectIterator ammoIterator(pAmmo, arSearchData.pAttacker, apTurret->data.Location, fCombatAcquireTurretFindAmmoDistance_uValue_str);
        pLoadedReferenceCollection->GatherObjects(ammoIterator, 3 | (!arSearchData.pAttacker->IsPlayerTeammate() << 3));

        for (unsigned int uiIndex = 0; uiIndex < ammoIterator.ObjectArray.size; ++uiIndex)
        {
            if (ammoItem.hRef.iBits != 0)
                break;

            NiPointer<TESObjectREFR> spammoRef;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ammoIterator.ObjectArray[uiIndex].hRef, spammoRef);
            if (!spammoRef)
                continue;
            if (arSearchData.CheckLocation(spammoRef->GetWorldLocation(), ammoIterator.ObjectArray[uiIndex].fDistanceSquared) == ACQUIRE_RESULT_DESTROYED)
                continue;
            ammoItem = CombatAcquireObject(spammoRef->GetHandle(), BGSObjectInstanceT<TESAmmo>(pAmmo, 0), TESObjectREFR_GetModelBoundXYSize(spammoRef), NiPoint3::ZERO, -FLT_MAX);
        }

        eResult = ammoItem.hRef.iBits != 0 ? ACQUIRE_RESULT_VALID : ACQUIRE_RESULT_NO_AMMO;
    }
    if (eResult == ACQUIRE_RESULT_VALID) {
    float fScore = arSearchData.pCombatController->GetCombatInventory()->CalculateItemScore(turretWeapon, pAmmo);
    fScore *= ammoItem.hRef.iBits != 0 ? fCombatAcquireObjectPickupSecondaryItemScoreMult_uValue_str : real_3f800000;
    if (fScore <= fCombatAcquireObjectMinimumOffensiveScoreMult_uValue_str * arSearchData.fCurrentOffensiveScore) return;
    float fAdjustedRange = arSearchData.AcquireRange.fMaxRange;
    float fRatio = arSearchData.fCurrentDefensiveScore > 0.0f ? fScore / arSearchData.fCurrentDefensiveScore : real_7f7fffff;
    if (fRatio < fCombatAcquireObjectScoreRatioMax_uValue_str)
        fAdjustedRange = arSearchData.AcquireRange.Interpolate((fRatio - real_3f800000) / (fCombatAcquireObjectScoreRatioMax_uValue_str - real_3f800000));
    if (afDistanceSquared > fAdjustedRange * fAdjustedRange) return;
    const InteractionUtils::EntryPoint& rEntry = markerArray[0].EntriesA[0];
    CombatProjectileAimController aimController(CombatBehaviorController_pCurrentThread->pController->pCombatController, pProjectile, turretWeapon, 0, fMaxRange, CombatAimController::NONE);
    if (aimController.CheckExactAim(ActorStance(), rEntry.Position, apTurret->data.Angle, rTargetLocation)) {
        CombatAcquireObject turretObject(apTurret->GetHandle(), BGSObjectInstanceT<TESBoundObject>(apTurret->data.pObjectReference, 0), 0.0f, rEntry.Position, rEntry.fRotation);
        ObjectArray.Add(turretObject, ammoItem, fScore);
    }
    }
}
