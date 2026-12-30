// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "Setting.h"
#include <float.h>
#include "MemoryManager.h"
#include "BSHandleRefObject.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include <DirectXMath.h>
#include <new>
#include <intrin.h>
#include "TESForm.h"
#include "OBJ_REFR.h"
#include <math.h>
#include "NiRefObject.h"
#include "AITimeStamp.h"
#include "BSScrapArray.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "shared/BSAutoLockWriteLockPolicy.h"
#include "shared/CombatTarget.h"
#include "shared/CombatMember.h"
#include "shared/HandleManager.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/CombatBlackboard.h"
#include "types/CombatSearchLocation.h"
#include "types/CombatSearchDoor.h"
#include "types/BSPathingLOSGridMap.h"
#include "types/BGSWorldLocation.h"
#include "types/BSPathingCell.h"
#include "types/BSNavmeshInfo.h"
#include "types/ScrapHeap.h"
#include "types/ClusterMember.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/CombatGroupDetectionListener.h"

// @f4 0x141025c00  game/ai/combat/CombatGroup.cpp:682
namespace ns_CombatGroup_Update {


extern float AITimer_fTimer;  // current AI time

// AI timer: start time and duration; a duration of -FLT_MAX means not started (field names inferred).
class AITimer
{
public:
    float fStartTime;   // name inferred
    float fDuration;    // name inferred

    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fDuration; }

    void Start(float afDuration)
    {
        fStartTime = AITimer_fTimer;
        fDuration = afDuration;
    }
};


class CombatCluster;
class CombatGroupDetectionListener;




extern SettingT<GameSettingCollection> fCombatGroupUpdateTime;
extern SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioTimer;
extern SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMin;
extern SettingT<GameSettingCollection> fCombatMusicGroupThreatRatioMax;

// src: PC_PDB_2019 (class CombatGroup, 296 bytes)
class CombatGroup
{
public:
    void Update();
    void UpdateClusters();
    void UpdateCombatStrength();
    void UpdateSearch();

private:
    void UpdateCounts();
    void UpdateAttackerCounts();
    void UpdateTargets();
    void UpdateMembers();
    void UpdateStealthPoints();

    uint32_t uiGroupID;                  // +00
    uint32_t uiGroupNum;                 // +04
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;               // +08
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;               // +20
    NiPointer<CombatGroupDetectionListener> spDetectionListener;            // +38
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;  // +40
    AITimer CombatStrengthTimer;         // +58
    AITimer UpdateTimer;                 // +60
    AITimer CombatMusicUpdateTimer;      // +68
    AITimer StealthPointUpdateTimer;     // +70
    CombatBlackboard* pCombatBlackboard; // +78
    float fMemberTotalHealth;            // +80
    float fMemberWeightedDPS;            // +84
    float fMemberCombatStrength;         // +88
    float fTargetTotalHealth;            // +8C
    float fTargetWeightedDPS;            // +90
    float fTargetCombatStrength;         // +94
    uint32_t uiSearchCount;              // +98
    BSPathingLOSGridMap* spPathingLOSGridMap;  // +A0 BSTSmartPointer (not used here)
    AITimer SearchUpdateTimer;           // +A8
    AITimer SearchAreaUpdateTimer;       // +B0
    AITimeStamp fSearchStartedTimeStamp; // +B8
    uint32_t hSearchingMember;           // +BC BSPointerHandle<Actor> (handle bits; not used here)
    BGSWorldLocation SearchCenter;       // +C0
    float fSearchRadius;                 // +D8
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;   // +E0
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;  // +F8
    uint32_t uiInitializedMemberCount;   // +110
    uint32_t uiFleeingMemberCount;       // +114
    uint32_t uiNonFleeingMemberCount;    // +118
    char cCombatMusicState;              // +11C
    BSReadWriteLock Lock;                // +120
};

// src: PC_PDB_2019 0x141025c00
void CombatGroup::Update()
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(Lock);

    UpdateCounts();

    if (UpdateTimer.IsExpired())
    {
        UpdateAttackerCounts();
        UpdateTargets();
        UpdateMembers();
        UpdateClusters();
        UpdateTimer.fDuration = fCombatGroupUpdateTime.uValue.f + AITimer_fTimer - UpdateTimer.fStartTime;
    }

    UpdateStealthPoints();
    UpdateSearch();

    if (CombatStrengthTimer.fDuration <= -FLT_MAX)
    {
        UpdateCombatStrength();
    }

    if (cCombatMusicState == -1)
    {
        if (CombatMusicUpdateTimer.fDuration <= -FLT_MAX)
        {
            // Written as <= 0: == 0 compiles to a different branch than the game's.
            if (uiSearchCount <= 0)
            {
                CombatMusicUpdateTimer.Start(fCombatMusicGroupThreatRatioTimer.uValue.f);
            }
        }
        else if (CombatMusicUpdateTimer.IsExpired())
        {
            cCombatMusicState = 0;
            UpdateCombatStrength();
            if (fTargetCombatStrength > 0.0f)
            {
                float fRatio = fMemberCombatStrength / fTargetCombatStrength;
                if (fRatio > fCombatMusicGroupThreatRatioMin.uValue.f && fRatio < fCombatMusicGroupThreatRatioMax.uValue.f)
                {
                    cCombatMusicState = 1;
                }
            }
        }
    }
}
}   // namespace ns_CombatGroup_Update

// @f4 0x141029750  game/ai/combat/CombatGroup.cpp:2411
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NDEBUG")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatGroup_CreateMovementAvoidNodeArray {
#define NDEBUG
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

extern SettingT<GameSettingCollection> fMovementTargetAvoidRadiusMult;
extern SettingT<GameSettingCollection> fMovementTargetAvoidRadius;
extern SettingT<GameSettingCollection> fMovementTargetAvoidCost;

namespace Private {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    unsigned char pad_000c[0x4];
};
}



struct HandleEntry
{
    uint32_t uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3e00000) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


class CombatUtilities {
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint);
};

class BSPathingAvoidNode {
public:
    NiPoint3 Position;
    NiPoint3 Direction;
    float fRadius;
    float fCost;
    unsigned int uiFlags;
};

namespace Private {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Add(const T& arItem)
    {
        unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        T* pItem = static_cast<T*>(this->data) + uiIndex;
        if (pItem)
            new (pItem) T(arItem);
        return uiIndex;
    }
    T& operator[](unsigned int i) const { return static_cast<T*>(this->data)[i]; }
};
}

class BSPathingAvoidNodeArray : public Private::BSTArray<BSPathingAvoidNode, BSTArrayHeapAllocator> {
public:
    BSPathingAvoidNodeArray() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void*) {}

    unsigned int uiRefCount;
};

class CombatTarget {
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
    char pad_0004[0xd0 - 4];
};

template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spPtr);
        pPtr = spPtr;
    }
    operator T*() const { return pPtr; }
    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatGroup {
public:
    BSPathingAvoidNodeArray* CreateMovementAvoidNodeArray(Actor* apActor, const NiPoint3& arDestination, float afExtraRadius,
                                                          BSPathingAvoidNodeArray* apExistingAvoidNodeArray, Actor* apIgnoreActor) const;

    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    Private::BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
};

// src: PC_PDB_2019 0x141029750
BSPathingAvoidNodeArray* CombatGroup::CreateMovementAvoidNodeArray(Actor* apActor, const NiPoint3& arDestination, float afExtraRadius,
                                                                   BSPathingAvoidNodeArray* apExistingAvoidNodeArray, Actor* apIgnoreActor) const
{
    Private::NiPoint3A destination;
    destination.x = arDestination.x;
    destination.y = arDestination.y;
    destination.z = arDestination.z;
    Private::NiPoint3A sum;
    _mm_store_ps(&sum.x, DirectX::XMVectorAdd(_mm_load_ps(&apActor->data.Location.x), _mm_load_ps(&destination.x)));
    Private::NiPoint3A half;
    _mm_store_ps(&half.x, DirectX::XMVectorMultiply(DirectX::XMVectorReciprocal(DirectX::XMVectorReplicate(2.0f)), _mm_load_ps(&sum.x)));
    NiPoint3 center = half;

    float fX = arDestination.x - center.x;
    float fZ = arDestination.z - center.z;
    float fY = arDestination.y - center.y;
    float fRadiusMult = fMovementTargetAvoidRadiusMult.uValue.f;
    float fRadiusSquared = (fY * fY + fX * fX + fZ * fZ + afExtraRadius * afExtraRadius) * (fRadiusMult * fRadiusMult);

    BSPathingAvoidNodeArray* pArray = apExistingAvoidNodeArray;
    unsigned int uiCount = TargetArray.size;
    for (unsigned int i = 0; i < uiCount; ++i) {
        CombatHandlePtr<Actor> sptarget(TargetArray[i].hTarget);
        if (sptarget && sptarget != apIgnoreActor &&
            CombatUtilities::CalculateDistanceSquared(sptarget, center) < fRadiusSquared) {
            if (!pArray)
                pArray = new BSPathingAvoidNodeArray;
            BSPathingAvoidNode node;
            node.Position = static_cast<Actor*>(sptarget)->data.Location;
            node.fRadius = fMovementTargetAvoidRadius.uValue.f;
            node.fCost = fMovementTargetAvoidCost.uValue.f;
            node.uiFlags = 0;
            pArray->Add(node);
        }
    }
    return pArray;
}
}   // namespace ns_CombatGroup_CreateMovementAvoidNodeArray
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NDEBUG")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141029d90  game/ai/combat/CombatGroup.cpp:2503
namespace ns_CombatGroup_FindMemberNearLocation {

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : private Handle {};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCountAndHandle) & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCountAndHandle;
};

class TESForm {
protected:
    virtual ~TESForm();

private:
    uint8_t formData[0x18];
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BGSWorldLocation GetWorldLocation() const;
};

class Actor : public TESObjectREFR {
public:
    bool IsInActiveCombat() const;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(BSPointerHandle<T> handle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, smartPointer);
        object = smartPointer.get();
    }

    T* get() const { return object; }

private:
    NiPointer<T> smartPointer;
    T* object;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

class CombatMember {
public:
    BSPointerHandle<Actor> handle;
    uint8_t memberData[0x14];
};

class CombatGroup {
public:
    Actor* FindMemberNearLocation(const BGSWorldLocation& arWorldLoc, float afRadius,
                                  Actor* apIgnoreMember) const;

private:
    uint8_t precedingMembers[0x20];
    BSTArray<CombatMember> MemberArray;
};

// src: PC_PDB_2019 0x141029d90
Actor* CombatGroup::FindMemberNearLocation(const BGSWorldLocation& arWorldLoc, float afRadius,
                                          Actor* apIgnoreMember) const
{
    const float radiusSquared = afRadius * afRadius;
    const uint32_t memberCount = MemberArray.size;
    for (uint32_t index = 0; index < memberCount; ++index) {
        CombatHandlePtr<Actor> spmember(MemberArray[index].handle);
        Actor* member = spmember.get();
        if (member && member != apIgnoreMember && member->IsInActiveCombat()) {
            const BGSWorldLocation memberWorldLoc = member->GetWorldLocation();
            if (arWorldLoc.GetDistanceSquared(memberWorldLoc) < radiusSquared)
                return member;
        }
    }
    return nullptr;
}
}   // namespace ns_CombatGroup_FindMemberNearLocation

// @f4 0x14102a3e0  game/ai/combat/CombatGroup.cpp:2673
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatGroup_CheckMemberTargetIntersection {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14102a3e0 (function name and the locals)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts and template arguments of the stand-in
// types; untouched ranges are gaps named by their offset)




// src: PDB 1.10.155 (member, the default and copy constructors, the destructor, the assignment from a pointer, the
// dereference, getPtr and the conversion); the bodies as the game's own copies have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: reasoned layout (an entry of the HandleManager table: handle bits, then the object), as in the verified 0x14000aef0
class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

// src: PDB 1.10.155 (the interface: GetSmartPointer with its parameters, the non-const handle overload)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge
                || (arSmartPointer->NiRefObject::GetRefCount() >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: PDB 1.10.155 (members, the constructor from a handle with its parameter, the conversion and the dereference,
// the destructor compiler-generated over the NiPointer member; the size, 0x10)
template <class TObject>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > ahObject)
    {
        BSPointerHandleManagerInterface<TObject, HandleManager>::GetSmartPointer(ahObject, spObject);
        pObject = spObject.getPtr();
    }

    operator TObject*() const { return pObject; }
    TObject* operator->() const { return pObject; }

    NiPointer<TObject> spObject;
    TObject* pObject;
};

// src: PDB 1.10.155 (the array over the kit's allocator and base: operator[] with its parameter)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int aiIndex) { return this->QBuffer()[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }
};

// src: PDB 1.10.155 (member, QActor; the size, 0x10)
class CombatActor
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() const { return hActor; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    uint8_t unknown004[0xC];
};

// src: PDB 1.10.155 (base; the size, 0x18)
class CombatMember : public CombatActor
{
public:
    uint8_t unknown010[0x8];
};

// src: PDB 1.10.155 (base; the size, 0xd0)
class CombatTarget : public CombatActor
{
public:
    uint8_t unknown010[0xC0];
};

// src: PDB 1.10.155 (members, the arrays at their offsets; the size, 0x128)
class CombatGroup
{
public:
    uint8_t unknown000[0x8];
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;  // 08
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;  // 20
    uint8_t unknown038[0xF0];

    bool CheckMemberTargetIntersection() const;
};

// src: PC_PDB_2019 0x14102a3e0
bool CombatGroup::CheckMemberTargetIntersection() const
{
    // Q14: both sizes are read into locals before the tests (the game loads both sizes before its first test).
    const unsigned int uiMembers = MemberArray.size;
    const unsigned int uiTargets = TargetArray.size;
    if (uiMembers == 0 || uiTargets == 0 || (uiMembers == 1 && uiTargets == uiMembers))
        return false;

    MemoryManager::AutoScrapBuffer memberLocationBuffer(MemberArray.size * sizeof(NiPoint3), 8);
    MemoryManager::AutoScrapBuffer targetLocationBuffer(TargetArray.size * sizeof(NiPoint3), 8);
    NiPoint3* memberLocations = static_cast<NiPoint3*>(memberLocationBuffer.pPtr);
    NiPoint3* targetLocations = static_cast<NiPoint3*>(targetLocationBuffer.pPtr);

    NiPoint3 memberCenter = NiPoint3::ZERO;
    NiPoint3 targetCenter = NiPoint3::ZERO;
    unsigned int uiMemberCount = 0;

    for (unsigned int i = 0; i < MemberArray.size; ++i)
    {
        CombatHandlePtr<Actor> spmember(MemberArray[i].QActor());
        if (spmember)
        {
            memberLocations[uiMemberCount] = spmember->data.Location;
            memberCenter += memberLocations[uiMemberCount];
            ++uiMemberCount;
        }
    }

    unsigned int uiTargetCount = 0;
    for (unsigned int i = 0; i < TargetArray.size; ++i)
    {
        CombatHandlePtr<Actor> sptarget(TargetArray[i].QActor());
        if (sptarget)
        {
            targetLocations[uiTargetCount] = sptarget->data.Location;
            targetCenter += targetLocations[uiTargetCount];
            ++uiTargetCount;
        }
    }

    float fMemberScale = 1.0f / uiMemberCount;
    float fTargetScale = 1.0f / uiTargetCount;
    NiPoint3 center = memberCenter + targetCenter;
    center *= 1.0f / (uiMemberCount + uiTargetCount);
    memberCenter *= fMemberScale;
    targetCenter *= fTargetScale;

    NiPoint3 direction = targetCenter - memberCenter;
    float fScale = sqrtf((center - memberCenter).Dot(direction));
    NiPoint3 splitPoint = memberCenter + direction * fScale;
    NiPoint3 normal = memberCenter - splitPoint;

    unsigned int uiMemberFrontCount = 0;
    for (unsigned int i = 0; i < uiMemberCount; ++i)
    {
        if ((memberLocations[i] - splitPoint).Dot(normal) < 0.0f)
            ++uiMemberFrontCount;
    }

    unsigned int uiTargetFrontCount = 0;
    for (unsigned int i = 0; i < uiTargetCount; ++i)
    {
        if ((targetLocations[i] - splitPoint).Dot(normal) < 0.0f)
            ++uiTargetFrontCount;
    }

    float fMemberFrontFraction = uiMemberFrontCount * fMemberScale;
    float fTargetFrontFraction = uiTargetFrontCount * fTargetScale;

    if (fMemberFrontFraction > 0.33f && fTargetFrontFraction > 0.33f)
        return true;
    if (fMemberFrontFraction < 0.67f && fTargetFrontFraction < 0.67f)
        return true;
    return false;
}
}   // namespace ns_CombatGroup_CheckMemberTargetIntersection
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14102adb0  game/ai/combat/CombatGroup.cpp:2809
namespace ns_CombatGroup_ComputeMemberBoundingBox {
extern "C" {
extern const float real_7f7fffff;
extern const float real_ff7fffff;
extern const bool BoundingBoxCoordinateHigh[8][3];
}

typedef void (*ReleaseFunc)(void* object);

struct BSHandleRefObject {
    void** vtable;
    long refCount;
};

class Actor {
public:
    uint8_t pad00[0x20];
    BSHandleRefObject ref;
    uint8_t pad2c[0xa0];
    NiPoint3 position;

    const NiPoint3& GetLocation() const { return position; }
    void DecRefCount()
    {
        BSHandleRefObject* self = &ref;
        long newCount = _InterlockedDecrement(&self->refCount);
        if ((newCount & 0x3ff) == 0) {
            ReleaseFunc release = reinterpret_cast<ReleaseFunc>(self->vtable[1]);
            release(self);
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* p, int) : m_pObject(p) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator bool() const { return m_pObject != 0; }

    T* m_pObject;
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

static inline NiPointer<Actor> GetActor(ActorHandle handle)
{
    Actor* p = 0;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, reinterpret_cast<NiPointer<Actor>&>(p));
    return NiPointer<Actor>(p, 0);
}

struct CombatMember {
    ActorHandle handle;
    uint8_t unk04[0x14];
};

struct CombatGroup {
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArrayHeapAllocator TargetAllocator;
    BSTArrayBase TargetBase;
    BSTArrayHeapAllocator MemberAllocator;
    BSTArrayBase MemberBase;

    void ComputeMemberBoundingBox(NiPoint3* apCorners, bool abAlreadyInitialized) const;
};

struct ActorHolder {
    NiPointer<Actor> spActor;
    Actor* pActor;
};

// Inferred inline helper (name invented): the per-member body is a separate inline
// function in the original, shown by the lookup target being set up as an inlinee local.
static inline void ExpandBoundsForMember(const CombatMember& arMember, NiPoint3* apCorners)
{
    ActorHolder member;
    ActorHandle hmember = arMember.handle;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hmember, member.spActor);
    member.pActor = member.spActor.m_pObject;
    if (member.pActor) {
        NiPoint3 loc = member.pActor->GetLocation();
        const float* pLoc = &loc.x;
        unsigned int i = 0;
        do {
            for (int j = 0; j < 3; ++j) {
                if (BoundingBoxCoordinateHigh[i][j]) {
                    if (pLoc[j] > (&apCorners[i].x)[j])
                        (&apCorners[i].x)[j] = pLoc[j];
                } else {
                    if (pLoc[j] < (&apCorners[i].x)[j])
                        (&apCorners[i].x)[j] = pLoc[j];
                }
            }
        } while (++i < 8);
    }
}

// src: PC_PDB_2019 0x14102adb0
void CombatGroup::ComputeMemberBoundingBox(NiPoint3* apCorners, bool abAlreadyInitialized) const
{
    if (!abAlreadyInitialized) {
        float lower = real_7f7fffff;
        float upper = real_ff7fffff;
        unsigned int i = 0;
        do {
            apCorners[i].x = BoundingBoxCoordinateHigh[i][0] ? upper : lower;
            apCorners[i].y = BoundingBoxCoordinateHigh[i][1] ? upper : lower;
            apCorners[i].z = BoundingBoxCoordinateHigh[i][2] ? upper : lower;
        } while (++i < 8);
    }

    uint32_t count = MemberBase.size;
    for (uint32_t index = 0; index < count; ++index)
        ExpandBoundsForMember(static_cast<CombatMember*>(MemberAllocator.data)[index], apCorners);
}
}   // namespace ns_CombatGroup_ComputeMemberBoundingBox

// @f4 0x14102c0c0  game/ai/combat/CombatGroup.cpp:3162
namespace ns_CombatGroup_StartSearch {
class Actor;


class BSHandleRefObject : public NiRefObject {
public:
    void DecRefHandle()
    {
        long count = _InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1;
        if ((count & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BGSWorldLocation GetWorldLocation() const;
};

enum ACTOR_COMBAT_STATE {
    kSearching = 2
};

class Actor : public TESObjectREFR {
public:
    void NotifyCombatStateChanged(ACTOR_COMBAT_STATE state);
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : private Handle {};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}
    ~NiPointer()
    {
        if (object)
            object->DecRefHandle();
    }

    T* get() const { return object; }

private:
    T* object;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

template <class T>
struct SpTarget16 {
    NiPointer<T> sp;
    T* unused;
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(const BSPointerHandle<T>& handle)
    {
        BSPointerHandle<T> handleCopy = handle;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handleCopy, smartPointer);
        object = smartPointer.get();
    }

    T* get() const { return object; }

private:
    NiPointer<T> smartPointer;
    T* object;
};

class CombatTarget {
public:
    BSPointerHandle<Actor> hTarget;
    uint8_t targetData[0x14];
    BGSWorldLocation lastKnownLocation;
    uint8_t trackingData[0x48];
    BGSWorldLocation lastAttackLocation;
    BGSWorldLocation lastDetectionEventLocation;
    uint8_t detectionData[4];
    AITimeStamp lastDetectedTime;
    AITimeStamp lastKnownLocationTime;
    AITimeStamp lastAttackTime;
    AITimeStamp lastDetectionEventTime;
    uint8_t locationData[4];
    AITimeStamp lastLostTargetTime;
    uint8_t searchData[0xc];
};

struct CombatMember {
    BSPointerHandle<Actor> hMember;
    uint8_t memberData[0x14];
};

struct CombatSearchLocation {
    enum TYPE {
        kUnconfirmedLocation,
        kKnownLocation,
        kDetectionEvent,
        kAttackLocation
    };
};

class CombatDialogueManager {
public:
    bool StartDialogue(Actor* speaker, TESObjectREFR* target, int category,
                       int subtype, bool immediate, float delay) const;
    void SetDialogueTimer(CombatBlackboard* blackboard, int category, int subtype, float delay) const;
};

extern "C" float AITimer_fTimer;
extern "C" const float real_ff7fffff;

__forceinline AITimeStamp MakeTimeStamp(float f)
{
    AITimeStamp ts;
    ts.fTimeStamp = f;
    return ts;
}

__forceinline float GetElapsed(const AITimeStamp& ts)
{
    return AITimer_fTimer - ts.fTimeStamp;
}

__forceinline bool IsValidTimeStamp(const AITimeStamp& ts, float inv)
{
    return ts.fTimeStamp != inv;
}

struct AITimer {
    void Start(float interval)
    {
        startTime = AITimer_fTimer;
        duration = interval;
    }

    float startTime;
    float duration;
};

template <class T>
struct CombatArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](unsigned int index) const { return static_cast<T*>(data)[index]; }
};

class CombatGroup {
public:
    void StartSearch();
    void UpdateSearchLocations();
    void ComputeSearchArea();
    void BuildSearchTeleportDoorArray();
    void AddSearchLocation(Actor* target, const BGSWorldLocation& location,
                           CombatSearchLocation::TYPE type, float radius, float time);
    Actor* FindClosestMemberToLocation(const BGSWorldLocation& location, Actor* exclude, float radius) const;

private:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    CombatArray<CombatTarget> TargetArray;
    CombatArray<CombatMember> MemberArray;
    uint8_t groupUpdateData[0x40];
    CombatBlackboard* pCombatBlackboard;
    uint8_t combatStrengthData[0x18];
    unsigned int uiSearchCount;
    uint8_t searchGridData[0xc];
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
};

extern SettingT<GameSettingCollection> fCombatSearchStartAttackLocationTimeLimit;
extern SettingT<GameSettingCollection> fCombatSearchLocationAttackInitialRadius;
extern SettingT<GameSettingCollection> fCombatSearchStartKnownLocationTimeLimit;
extern SettingT<GameSettingCollection> fCombatSearchStartDetectionEventTimeLimit;
extern SettingT<GameSettingCollection> fCombatSearchLocationEventInitialRadius;
extern SettingT<GameSettingCollection> fCombatSearchAreaUpdateTime;
extern "C" CombatDialogueManager* BSTSingletonSDMBase_pinstanceS_CombatDialogueManager;

static_assert(sizeof(CombatTarget) == 0xd0, "Combat target stride");
static_assert(sizeof(CombatMember) == 0x18, "Combat member stride");
static_assert(sizeof(CombatArray<CombatTarget>) == 0x18, "Combat array size");

// src: PC_PDB_2019 0x14102c0c0
void CombatGroup::StartSearch()
{
    const unsigned int targetCount = TargetArray.size;
    UpdateSearchLocations();
    const float invalidTime = real_ff7fffff;

    for (unsigned int index = 0; index < targetCount; ++index) {
        const CombatTarget& target = TargetArray[index];
        CombatHandlePtr<Actor> sptarget(target.hTarget);
        if (Actor* actor = sptarget.get()) {
            if (GetElapsed(target.lastAttackTime) < fCombatSearchStartAttackLocationTimeLimit.uValue.f) {
                AddSearchLocation(actor, target.lastAttackLocation, CombatSearchLocation::kAttackLocation,
                                  fCombatSearchLocationAttackInitialRadius.uValue.f, invalidTime);
            } else if (GetElapsed(target.lastKnownLocationTime) < fCombatSearchStartKnownLocationTimeLimit.uValue.f) {
                int detected = (IsValidTimeStamp(target.lastDetectedTime, invalidTime) || IsValidTimeStamp(target.lastAttackTime, invalidTime)) ? 1 : 0;
                AddSearchLocation(actor, target.lastKnownLocation,
                                  static_cast<uint8_t>(detected) != 0 ? CombatSearchLocation::kKnownLocation : CombatSearchLocation::kUnconfirmedLocation,
                                  0.0f, invalidTime);
            }

            if (GetElapsed(target.lastDetectionEventTime) < fCombatSearchStartDetectionEventTimeLimit.uValue.f) {
                AddSearchLocation(actor, target.lastDetectionEventLocation, CombatSearchLocation::kDetectionEvent,
                                  fCombatSearchLocationEventInitialRadius.uValue.f, invalidTime);
            }
        }
    }

    ComputeSearchArea();
    BuildSearchTeleportDoorArray();
    uiSearchCount = 1;
    SearchUpdateTimer.duration = -1.0f;
    SearchAreaUpdateTimer.Start(fCombatSearchAreaUpdateTime.uValue.f);
    fSearchStartedTimeStamp = MakeTimeStamp(AITimer_fTimer);

    AITimeStamp flastLostTargetTimeStamp = MakeTimeStamp(invalidTime);
    const CombatTarget* lastLostTarget = nullptr;
    for (unsigned int index = 0; index < targetCount; ++index) {
        const CombatTarget& target = TargetArray[index];
        if (flastLostTargetTimeStamp.fTimeStamp < target.lastLostTargetTime.fTimeStamp) {
            flastLostTargetTimeStamp = target.lastLostTargetTime;
            lastLostTarget = &target;
        }
    }

    if (lastLostTarget && IsValidTimeStamp(lastLostTarget->lastDetectedTime, invalidTime)) {
        SpTarget16<Actor> sptarget;
        BSPointerHandle<Actor> handle = lastLostTarget->hTarget;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, sptarget.sp);
        if (Actor* target = sptarget.sp.get()) {
            Actor* member = FindClosestMemberToLocation(target->GetWorldLocation(), nullptr, 1000000.0f);
            if (member)
                BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->StartDialogue(member, target, 5, 0x47, true, -1.0f);
        }
    }

    for (unsigned int index = 0; index < MemberArray.size; ++index) {
        CombatHandlePtr<Actor> spmember(MemberArray[index].hMember);
        if (Actor* member = spmember.get())
            member->NotifyCombatStateChanged(kSearching);
    }

    BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->SetDialogueTimer(pCombatBlackboard, 5, 0x3f, -1.0f);
    BSTSingletonSDMBase_pinstanceS_CombatDialogueManager->SetDialogueTimer(pCombatBlackboard, 5, 0x40, -1.0f);
}
}   // namespace ns_CombatGroup_StartSearch

// @f4 0x14102c540  game/ai/combat/CombatGroup.cpp:3259
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatGroup_ComputeSearchArea {
class CombatGroup;
// src: PC_PDB_2019 0x14102c540 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS


// Private stand-ins until include/ has the types.

class TESObjectREFR;
class Actor;
class Pathing;

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;
class CombatBlackboard;
class CombatCluster;
class CombatGroupDetectionListener;
class CombatSearchDoor;

// The group's grid-map pointer: one pointer (layout only)
template <>
class BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingLOSGridMap* pPtr;
};



// src: PDB 1.10.155 (GetWorldLocation); the refcounted second base sits at +0x20
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BGSWorldLocation GetWorldLocation() const;
};

// src: PDB 1.10.155 (hCurrentCombatTarget at +0x380)
class Actor : public TESObjectREFR
{
public:
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t pParentCell;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t data_pObjectReference;
    uint64_t unk0E8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t pSinksA_pBuffer;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCurrentCombatTarget;
};

// The handle table's entries (the age and in-use bits beside the object's smart pointer)
template <class Handle> class BSPointerHandleManager;
template <>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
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

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // The game's body of this look-up; a stale handle is cleared.
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

// Q14: stand-in for the combat code's handle smart pointer: the owning pointer plus its cached object
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

// src: PDB 1.10.155 (members, QActor)
class CombatActor
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActor() const { return hActor; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    uint32_t Flags;
};

// src: PDB 1.10.155
class CombatMember : public CombatActor
{
public:
    NiPointer<CombatCluster> spCluster;
};


// The pair the search array stores: a weight and a world location
template <class T1, class T2>
struct BSTTuple
{
    // src: pair construction on the item loop in BSTArray::ConstructItems.
    BSTTuple(const T1& afirst, const T2& asecond) : first(afirst), second(asecond) {}

    T1 first;
    T2 second;
};

// The dynamic array over the shared allocator and base types: element access, the tuple Add the
// headers define (grow by one, then fill the new element), and the buffer release on destruction
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->QBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return this->QBuffer()[aiIndex]; }

    // Q14: stand-in for the array's add of a pair: grow by one, then build the pair in place from by-value halves
    template <class First, class Second>
    unsigned int Add(First afirst, Second asecond)
    {
        unsigned int uiIndex;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            uiIndex = AddUninitialized(functor, this->QAllocSize(), sizeof(T));
        }
        if (uiIndex != static_cast<unsigned int>(-1)) {
            ConstructItems(uiIndex, 1, afirst, asecond);
        }
        return uiIndex;
    }
private:
    // src: BSTArray::ConstructItems<float, BGSWorldLocation>, retained at 0x141033bb0.
    template <class First, class Second>
    void ConstructItems(unsigned int start, unsigned int count, First afirst, Second asecond)
    {
        T* p = &(*this)[start];
        for (unsigned int i = 0; i < count; ++i, ++p)
            new (p) T(afirst, asecond);
    }
};

// The search settings the scores are read through (names from the shared symbol map)
extern SettingT<GameSettingCollection> fCombatSearchExteriorRadiusMin;
extern SettingT<GameSettingCollection> fCombatSearchExteriorRadiusMax;
extern SettingT<GameSettingCollection> fCombatSearchInteriorRadiusMin;
extern SettingT<GameSettingCollection> fCombatSearchInteriorRadiusMax;
extern SettingT<GameSettingCollection> fCombatSearchRadiusBufferDistance;
extern SettingT<GameSettingCollection> fCombatSearchRadiusMemberDistance;
extern SettingT<GameSettingCollection> fCombatSearchLocationSearchCenterScore;

// The score settings by location type, and the priority thresholds
extern Setting* pCombatSearchLocationScoreArray_[];
extern Setting* pCombatSearchLocationPriorityScoreArray_[];

// The score ceiling the location score is measured against (no map name)
extern float AITimer_fTimer;


// The pathing singleton (no map name)
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;

// src: PDB 1.10.155 (GetBaseScore, GetScore, CalculatePriority, and the member offsets)
class CombatSearchLocation
{
public:
    enum TYPE {
        TYPE_ALERT_TARGET,
        TYPE_LOST_TARGET,
        TYPE_DETECTION_EVENT,
        TYPE_ATTACK_LOCATION
    };
    enum PRIORITY {
        PRIORITY_NONE,
        PRIORITY_STANDARD,
        PRIORITY_IMPORTANT,
        PRIORITY_CRITICAL
    };

    float GetBaseScore() const { return pCombatSearchLocationScoreArray_[eType]->uValue.f; }

    float GetScore() const
    {
        return GetBaseScore() - (AITimer_fTimer - fScore);
    }

    BGSWorldLocation location;
    uint32_t hActor_iBits;
    TYPE eType;
    float fScore;
    uint32_t fRadius;
    uint32_t Flags_Flags;
    uint32_t unk2C;

private:
    // Q14: stand-in member (name not in the pack); the location's base score is read at each threshold test, which
    // the compiler hoists out of the threshold loop after it has rewritten the outer loop's element address
    PRIORITY CalculatePriority() const
    {
        PRIORITY ePriority = PRIORITY_NONE;
        for (int iPriority = 3; iPriority > 0; --iPriority) {
            if (GetBaseScore() >= pCombatSearchLocationPriorityScoreArray_[iPriority]->uValue.f) {
                ePriority = static_cast<PRIORITY>(iPriority);
                break;
            }
        }
        return ePriority;
    }

    friend class CombatGroup;
};

// The pathing location the center resolves to (the PDB's layout; the kit header declares no methods)
class BSPathingLocation
{
public:
    bool ResolveToClosestNavmeshAndTriangle();
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

// src: PDB 1.10.155 (The sorting functor the search tuples are ordered by)
namespace TupleUtils {
template <class T1, class T2>
struct FirstObjectSortingFunctor {
};
}

// src: PDB 1.10.155 (MakePathingLocation)
class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const BGSWorldLocation& arLocation);
};

// src: PDB 1.10.155 (CalculateDistanceSquared)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apFirst, const TESObjectREFR* apSecond);
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiFirst, unsigned int aiLast);
template <class T, class Functor, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiFirst, unsigned int aiLast);

// src: PDB 1.10.155 (members at their offsets)
class CombatGroup
{
public:
    void ComputeSearchArea();

private:
    unsigned int uiGroupID;
    unsigned int uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    CombatBlackboard* pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    unsigned int uiSearchCount;
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spPathingLOSGridMap;
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSearchingMember;
    BGSWorldLocation SearchCenter;
    float fSearchRadius;
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;
    unsigned int uiInitializedMemberCount;
    unsigned int uiFleeingMemberCount;
    unsigned int uiNonFleeingMemberCount;
    char cCombatMusicState;
    BSReadWriteLock Lock;
};

// The largest time stamp a search location can hold
// Q14: a namespace-scope constant (read from memory at its compare) rather than the literal at the spot
static const float fMaxTimeStamp = FLT_MAX;

// Q14: The loop below advances one member at a time. A counted advance on
// the local index keeps the increment after smart-pointer cleanup. Plain
// ++uiIndex exchanges the index and location registers under MSVC 2012.
// This inline helper is inferred, without a separate symbol.
static inline unsigned int AdvanceMemberIndex(unsigned int index, unsigned int count)
{
    while (count > 0) {
        ++index;
        --count;
    }
    return index;
}

// src: PC_PDB_2019 0x14102c540
void CombatGroup::ComputeSearchArea()
{
    if (SearchLocations.size == 0 && SearchCenter.pSpace)
        return;

    BSTArray<BSTTuple<float, BGSWorldLocation>, BSScrapArrayAllocator> searchLocationArray;

    if (SearchLocations.size != 0) {
        int iMaxPriority = 0;
        for (unsigned int uiIndex = 0; uiIndex < SearchLocations.size;  ++uiIndex) {
            const int iPriority = SearchLocations[uiIndex].CalculatePriority();
            iMaxPriority = iMaxPriority > iPriority ? iMaxPriority : iPriority;
        }

        for (unsigned int uiIndex = 0; uiIndex < SearchLocations.size;  ++uiIndex) {
            const CombatSearchLocation& arLocation = SearchLocations[uiIndex];
            if (arLocation.fScore <= -FLT_MAX)
                continue;
            if (arLocation.fScore >= fMaxTimeStamp)
                continue;

            const int iPriority = arLocation.CalculatePriority();
            float fWeight;
            if (iPriority >= iMaxPriority) {
                fWeight = arLocation.GetScore();
                if (fWeight < 0.0f)
                    continue;
            } else {
                fWeight = 0.0f;
            }
            searchLocationArray.Add(fWeight, arLocation.location);
        }

        if (SearchCenter.pSpace)
            searchLocationArray.Add(fCombatSearchLocationSearchCenterScore.uValue.f, SearchCenter);
    }

    if (searchLocationArray.size == 0) {
        float fMaxDistanceSquared = fCombatSearchRadiusMemberDistance.uValue.f;
        fMaxDistanceSquared *= fMaxDistanceSquared;

        for (unsigned int uiIndex = 0; uiIndex < MemberArray.size; uiIndex = AdvanceMemberIndex(uiIndex, 1)) {
            CombatHandlePtr<Actor> spmember(MemberArray[uiIndex].QActor());
            // Q14: the member and target pointers named once, so later uses read the register copy
            Actor* pMember = spmember;
            if (pMember) {
                CombatHandlePtr<Actor> sptarget(pMember->hCurrentCombatTarget);
                Actor* pTarget = sptarget;
                float fDistanceSquared;
                if (pTarget) {
                    fDistanceSquared = CombatUtilities::CalculateDistanceSquared(pMember, pTarget);
                    fDistanceSquared = fDistanceSquared < fMaxDistanceSquared ? fDistanceSquared : fMaxDistanceSquared;
                } else {
                    fDistanceSquared = fMaxDistanceSquared;
                }

                float fWeight = (fMaxDistanceSquared - fDistanceSquared) / fMaxDistanceSquared;
                fWeight = fWeight > 0.01f ? fWeight : 0.01f;
                searchLocationArray.Add(fWeight, pMember->GetWorldLocation());
            }
        }
    }

    if (searchLocationArray.size > 0) {
        const TupleUtils::FirstObjectSortingFunctor<float, BGSWorldLocation> functor;
        if (searchLocationArray.size > 1) {
            const unsigned int uiLastIndex = searchLocationArray.size - 1;
            if (uiLastIndex != 0) {
                const unsigned int uiPivotIndex = ArrayPartitionRecursive(searchLocationArray, functor, 0, uiLastIndex);
                if (uiPivotIndex != 0)
                    ArrayQuickSortRecursive(searchLocationArray, functor, 0, uiPivotIndex - 1);
                if (uiPivotIndex < searchLocationArray.size - 1)
                    ArrayQuickSortRecursive(searchLocationArray, functor, uiPivotIndex + 1, uiLastIndex);
            }
        }

        float fTotalWeight = 0.0f;
        SearchCenter = searchLocationArray[searchLocationArray.size - 1].second;

        NiPoint3 weightedOffset = NiPoint3::ZERO;
        const unsigned int uiCount = searchLocationArray.size;
        for (unsigned int uiIndex = 0; uiIndex < uiCount;  ++uiIndex) {
            if (searchLocationArray[uiIndex].second.pSpace == SearchCenter.pSpace) {
                // Q14: the offset named before the weight is read
                const NiPoint3 offset = searchLocationArray[uiIndex].second.Point - SearchCenter.Point;
                const float fWeight = searchLocationArray[uiIndex].first;
                weightedOffset += offset * fWeight;
                fTotalWeight += fWeight;
            }
        }

        weightedOffset *= 1.0f / fTotalWeight;
        NiPoint3 weightedCenterPoint = weightedOffset + SearchCenter.Point;
        SearchCenter.Point = weightedCenterPoint;

        BSPathingLocation centerPathingLocation = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(SearchCenter);
        if (centerPathingLocation.ResolveToClosestNavmeshAndTriangle()) {
            weightedCenterPoint.z = centerPathingLocation.Location.z;
            SearchCenter.Point = weightedCenterPoint;
        }

        float fMaxDistanceSquared = 0.0f;
        for (unsigned int uiIndex = 0; uiIndex < searchLocationArray.size;  ++uiIndex) {
            // Q14: the element's space tested through the subscript before the element is named
            if (searchLocationArray[uiIndex].second.pSpace == SearchCenter.pSpace) {
                const BSTTuple<float, BGSWorldLocation>& arTuple = searchLocationArray[uiIndex];
                const float fDistanceSquared = SearchCenter.GetDistanceSquared(arTuple.second);
                fMaxDistanceSquared = fMaxDistanceSquared > fDistanceSquared ? fMaxDistanceSquared : fDistanceSquared;
            }
        }
        fSearchRadius = sqrtf(fMaxDistanceSquared) + fCombatSearchRadiusBufferDistance.uValue.f;

        float fRadiusMin;
        float fRadiusMax;
        if (SearchCenter.pSpace && SearchCenter.pSpace->cFormType == 0x3f) {
             fRadiusMin = fCombatSearchInteriorRadiusMin.uValue.f;
            fRadiusMax = fCombatSearchInteriorRadiusMax.uValue.f;
        } else {
             fRadiusMin = fCombatSearchExteriorRadiusMin.uValue.f;
            fRadiusMax = fCombatSearchExteriorRadiusMax.uValue.f;
        }
        if (fSearchRadius > fRadiusMax)
            fSearchRadius = fRadiusMax;
        else if (fSearchRadius < fRadiusMin)
            fSearchRadius = fRadiusMin;

        if (weightedOffset.x * weightedOffset.x + weightedOffset.y * weightedOffset.y + weightedOffset.z * weightedOffset.z > fSearchRadius * fSearchRadius) {
            weightedOffset.Unitize();
            weightedOffset *= fSearchRadius;
            SearchCenter.Point = weightedOffset + searchLocationArray[searchLocationArray.size - 1].second.Point;
        }
    }
}
}   // namespace ns_CombatGroup_ComputeSearchArea
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x14102d5a0  game/ai/combat/CombatGroup.cpp:3459
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatGroup_InvestigatedSearchLocation {
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14102d5a0   CombatGroup::InvestigatedSearchLocation

// Q14: static const float makes the compiler emit movss from .rdata (0x142c48d68) rather than an immediate dword store
static const float g_fMaxTimeStamp = FLT_MAX;

class CombatCluster;

extern SettingT<GameSettingCollection> fCombatSearchLocationInvestigateDistance;

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}



class CombatTarget
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int32_t Flags;
    int32_t DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation;
    BGSWorldLocation LastDetectedLocation;
    BGSWorldLocation LastSeenLocation;
    BGSWorldLocation LastVisibleLocation;
    BGSWorldLocation LastAttackLocation;
    BGSWorldLocation LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hDetectingMember;
    uint16_t usAttackerCount;
};

template <class T, class Alloc>
inline T* BSTArray_Begin(BSTArray<T, Alloc>& arArray)
{
    if (arArray.size == 0)
        return nullptr;
    return static_cast<T*>(arArray.data);
}

template <class T, class Alloc>
inline T* BSTArray_End(BSTArray<T, Alloc>& arArray)
{
    if (arArray.size == 0)
        return nullptr;
    return static_cast<T*>(arArray.data) + arArray.size;
}

template <class T, class Alloc, class Func>
inline BSContainer::ForEachResult BSTArray_ForEach(BSTArray<T, Alloc>& arArray, const Func& arFunc)
{
    T* pCur = BSTArray_Begin(arArray);
    T* pEnd = BSTArray_End(arArray);
    for (; pCur != pEnd; ++pCur)
    {
        if (arFunc(*pCur) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

class CombatGroup
{
public:
    void InvestigatedSearchLocation(const BGSWorldLocation& arLocation);

    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    CombatGroupDetectionListener* spDetectionListener;
    BSTArray<CombatCluster*, BSTArrayHeapAllocator> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    CombatBlackboard* pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    uint32_t uiSearchCount;
    BSPathingLOSGridMap* spPathingLOSGridMap;
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSearchingMember;
    BGSWorldLocation SearchCenter;
    float fSearchRadius;
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;
    uint32_t uiInitializedMemberCount;
    uint32_t uiFleeingMemberCount;
    uint32_t uiNonFleeingMemberCount;
    char cCombatMusicState;
    BSReadWriteLock Lock;
};

// Q14: returns AITimeStamp by value to match the stack copy in the original assignment
static inline AITimeStamp MakeTimeStamp(float afTime)
{
    AITimeStamp ts;
    ts.fTimeStamp = afTime;
    return ts;
}

// src: PC_PDB_2019 0x14102d5a0
void CombatGroup::InvestigatedSearchLocation(const BGSWorldLocation& arLocation)
{
    NiPoint3 coordMult(1.0f, 1.0f, 0.25f);
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(Lock);

    for (uint32_t i = 0; i < SearchLocations.size; ++i)
    {
        CombatSearchLocation& loc = static_cast<CombatSearchLocation*>(SearchLocations.data)[i];
        if (loc.WorldLoc.GetModifiedDistanceSquared(arLocation, coordMult) <
            fCombatSearchLocationInvestigateDistance.Float() * fCombatSearchLocationInvestigateDistance.Float())
        {
            loc.fTimeStamp = MakeTimeStamp(g_fMaxTimeStamp);
        }
    }

    BSTArray_ForEach(TargetArray, [&](CombatTarget& arTarget) -> BSContainer::ForEachResult
    {
        // Q14: copy timestamps to value locals to match the stack temporaries from value-returned getters
        AITimeStamp knownTs = arTarget.fLastKnownTimeStamp;
        AITimeStamp attackTs = arTarget.fLastAttackTimeStamp;
        const BGSWorldLocation& targetLoc = (knownTs.fTimeStamp > attackTs.fTimeStamp)
            ? arTarget.LastKnownLocation
            : arTarget.LastAttackLocation;
        if (targetLoc.GetModifiedDistanceSquared(arLocation, coordMult) <
            fCombatSearchLocationInvestigateDistance.Float() * fCombatSearchLocationInvestigateDistance.Float())
        {
            arTarget.Flags |= 0x400000;
        }
        return BSContainer::kContinue;
    });
}
}   // namespace ns_CombatGroup_InvestigatedSearchLocation
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141030e60  game/ai/combat/CombatGroup.cpp:3910
namespace ns_CombatGroup_UpdateMembers {
// src: PC_PDB_2019 0x141030e60   CombatGroup::UpdateMembers

class CombatCluster;

extern SettingT<GameSettingCollection> fCombatDetectionLowDetectionDistance;

enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0
};

// Actor::GetProcessLevel (src: PC_PDB_2019 0x140db8920; not yet bound in the shared map)
extern PROCESS_TYPE Actor_GetProcessLevel(const Actor* apActor);

enum DETECTION_TYPE
{
    DETECTION_TYPE_NORMAL = 0
};

enum ACTOR_LOS_LOCATION
{
    ACTOR_LOS_LOCATION_HEAD = 2
};

enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0
};

template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }

    TObject* m_pObject;
};

template <class TObject, class THandleManager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: models interprocedural non-escape of &spSmartPointerOut from the template body in BSPointerHandle.h
    __declspec(noalias) static bool GetSmartPointer(
        BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<TObject>& spSmartPointerOut);
};

template <class TObject>
class CombatHandlePtr
{
public:
    CombatHandlePtr() : spObject(), pObject(0) {}
    CombatHandlePtr(BSPointerHandle<TObject, BSUntypedPointerHandle<21, 5> > ahObject)
    {
        BSPointerHandleManagerInterface<TObject, HandleManager>::GetSmartPointer(ahObject, spObject);
        pObject = spObject.getPtr();
    }

    operator TObject*() const { return pObject; }
    TObject* operator->() const { return pObject; }

    NiPointer<TObject> spObject;
    TObject* pObject;
};

class CombatMember
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int32_t Flags;
    NiPointer<CombatCluster> spCluster;
};

class CombatTarget
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    float fWeightedDPS;
    float fCombatStrength;
    int32_t Flags;
    int32_t DetectionLevel;
    float fStealthPoints;
    NiPoint3 LastKnownPoint;
    TESForm* pLastKnownSpace;
    NiPoint3 LastDetectedPoint;
    TESForm* pLastDetectedSpace;
    NiPoint3 LastSeenPoint;
    TESForm* pLastSeenSpace;
    NiPoint3 LastVisiblePoint;
    TESForm* pLastVisibleSpace;
    NiPoint3 LastAttackPoint;
    TESForm* pLastAttackSpace;
    NiPoint3 LastDetectedEventPoint;
    TESForm* pLastDetectedEventSpace;
    AITimeStamp fLastSeenTimeStamp;
    AITimeStamp fLastDetectedTimeStamp;
    AITimeStamp fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp;
    AITimeStamp fLastDetectedEventTimeStamp;
    AITimeStamp fSuspectedTimeStamp;
    AITimeStamp fLostTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hDetectingMember;
    uint16_t usAttackerCount;
};

class DetectionLevels
{
public:
    DetectionLevels(int aiVisualLevel, int aiSoundLevel)
        : sVisualLevel(static_cast<short>(aiVisualLevel))
        , sSoundLevel(static_cast<short>(aiSoundLevel))
    {}

    short sVisualLevel;
    short sSoundLevel;
};

class DetectionState : public NiRefObject
{
public:
    DetectionState();
    virtual ~DetectionState();
    void SetDetectionData(
        DetectionLevels aDetectionLevel,
        DETECTION_TYPE aeDetectionType,
        bool abLOS,
        bool ab360LOS,
        ACTOR_LOS_LOCATION aeLOSLocation,
        const NiPoint3& arTargetLocation,
        const NiPoint3& arDetectedLocation,
        const NiPoint3& arVisibleLocation);

    NiPoint3 Last360LOSLocation;
    NiPoint3 LastVisibleLocation;
    NiPoint3 LastDetectedLocation;
    NiPoint3 DetectedEventLocation;
    AITimeStamp LastLOSTimeStamp;
    AITimeStamp LastDetectedTimeStamp;
    AITimeStamp LastUpdatedTimeStamp;
    DetectionLevels DetectionLevel;
    uint32_t uiFlags;
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

class CombatGroup
{
public:
    DETECTION_PRIORITY UpdateDetection(Actor* apMember, Actor* apTarget, const DetectionState* apDetectionState);

private:
    void UpdateMembers();

public:
    uint32_t uiGroupID;
    uint32_t uiGroupNum;
    BSTArray<CombatTarget, BSTArrayHeapAllocator> TargetArray;
    BSTArray<CombatMember, BSTArrayHeapAllocator> MemberArray;
    NiPointer<CombatGroupDetectionListener> spDetectionListener;
    BSTArray<NiPointer<CombatCluster>, BSTArrayHeapAllocator> ClusterArray;
    AITimer CombatStrengthTimer;
    AITimer UpdateTimer;
    AITimer CombatMusicUpdateTimer;
    AITimer StealthPointUpdateTimer;
    CombatBlackboard* pCombatBlackboard;
    float fMemberTotalHealth;
    float fMemberWeightedDPS;
    float fMemberCombatStrength;
    float fTargetTotalHealth;
    float fTargetWeightedDPS;
    float fTargetCombatStrength;
    uint32_t uiSearchCount;
    BSPathingLOSGridMap* spPathingLOSGridMap;
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hSearchingMember;
    NiPoint3 SearchCenterPoint;
    TESForm* pSearchCenterSpace;
    float fSearchRadius;
    BSTArray<CombatSearchLocation, BSTArrayHeapAllocator> SearchLocations;
    BSTArray<CombatSearchDoor, BSTArrayHeapAllocator> SearchTeleportDoors;
    uint32_t uiInitializedMemberCount;
    uint32_t uiFleeingMemberCount;
    uint32_t uiNonFleeingMemberCount;
    char cCombatMusicState;
    BSReadWriteLock Lock;
};

static_assert(sizeof(CombatMember) == 0x18, "CombatMember size");
static_assert(sizeof(CombatTarget) == 0xd0, "CombatTarget size");
static_assert(sizeof(DetectionLevels) == 0x4, "DetectionLevels size");
static_assert(sizeof(DetectionState) == 0x58, "DetectionState size");
static_assert(sizeof(CombatGroup) == 0x128, "CombatGroup size");

// src: PC_PDB_2019 0x141030e60
void CombatGroup::UpdateMembers()
{
    for (unsigned int uiMember = 0; uiMember < MemberArray.size; ++uiMember)
    {
        CombatHandlePtr<Actor> spmember(static_cast<CombatMember*>(MemberArray.data)[uiMember].hActor);
        if (spmember && Actor_GetProcessLevel(spmember) != PROCESS_TYPE_HIGH)
        {
            for (unsigned int uiTarget = 0; uiTarget < TargetArray.size; ++uiTarget)
            {
                CombatHandlePtr<Actor> sptarget(static_cast<CombatTarget*>(TargetArray.data)[uiTarget].hActor);
                if (sptarget)
                {
                    DetectionState detectionState;
                    // Q14: split CalculateDistanceSquared across uiTarget != 0 so pre-RA weighting seats
                    // spmember in rsi and uiTarget in edi before post-RA tail-merging collapses the branch.
                    float fLowDetectionDistance = fCombatDetectionLowDetectionDistance.Float();
                    float fDistSq = (uiTarget != 0)
                        ? CombatUtilities::CalculateDistanceSquared(spmember, sptarget)
                        : CombatUtilities::CalculateDistanceSquared(spmember, sptarget);
                    if (fDistSq < fLowDetectionDistance * fLowDetectionDistance)
                    {
                        detectionState.SetDetectionData(
                            DetectionLevels(100, 100),
                            DETECTION_TYPE_NORMAL,
                            true,
                            true,
                            ACTOR_LOS_LOCATION_HEAD,
                            sptarget->data.Location,
                            sptarget->data.Location,
                            sptarget->data.Location);
                    }
                    UpdateDetection(spmember, sptarget, &detectionState);
                }
            }
        }
    }
}
}   // namespace ns_CombatGroup_UpdateMembers

// @f4 0x141034b00  game/ai/combat/CombatMathUtilities.inl:19
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatMathUtilities_FindClusters {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the setting globals)
extern SettingT<GameSettingCollection> fCombatClusterDistanceMultSharedCluster;
extern SettingT<GameSettingCollection> fCombatClusterDistanceMultDefault;
extern SettingT<GameSettingCollection> fCombatClusterDistanceMultDoubleCluster;
extern SettingT<GameSettingCollection> fCombatClusterDistanceMultSingleCluster;

class CombatCluster;


// src: PDB 1.10.155 (class template over the kit's allocator and base: the constructor, destructor, operator[], Clear,
// AddN, ConstructItems, InitialReserve and SetAllocSize with their parameters); the inline members with their bodies
// as the template defines them
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(unsigned int aiAllocSize);

    template <class ItemArgument>
    BSTArray(unsigned int auiReserveSize, unsigned int auiInitialSize, ItemArgument aP0)
    {
        if (InitialReserve(auiReserveSize))
            AddN(aP0, auiInitialSize);
    }
    ~BSTArray() { Clear(true); }

    bool SetAllocSize(unsigned int aiAllocSize)
    {
        return BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), aiAllocSize, sizeof(T));
    }

    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->data)[aiIndex]; }

    unsigned int AddN(const T& aValue, unsigned int aiHowMany)
    {
        const unsigned int uiOldSize = size;
        if (!SetAllocSize(uiOldSize + aiHowMany))
            return 0xffffffff;
        ConstructItems<const T&>(size, aiHowMany, aValue);
        size += aiHowMany;
        return uiOldSize;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), aiReserveSize, sizeof(T));
    }

private:
    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* pItem = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int uiItem = 0; uiItem < aiCount; ++uiItem)
        {
            new (pItem) T(aP0);
            ++pItem;
        }
    }
};

// src: PDB 1.10.155 (class template over BSTArray)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    template <class ItemArgument>
    BSScrapArray(unsigned int auiReserveSize, unsigned int auiInitialSize, ItemArgument aP0) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize, auiInitialSize, aP0) {}
};



// src: PDB 1.10.155 (struct template, base, members and constructor)
template <class T1, class T2>
struct BSTTuple
{
    BSTTuple(const T1& aFirst, const T2& aSecond) : First(aFirst), Second(aSecond) {}

    T1 First;
    T2 Second;
};

// src: PDB 1.10.155 (struct template, base, member and constructor)
template <class T1, class T2, class T3>
struct BSTTuple3 : BSTTuple<T1, T2>
{
    BSTTuple3(const T1& aFirst, const T2& aSecond, const T3& aThird) : BSTTuple<T1, T2>(aFirst, aSecond), Third(aThird) {}

    T3 Third;
};

// src: PDB 1.10.155 (class template, base, members, Page and Iterator with their members, the constructor, Allocate,
// Add, Begin and End); the inline members with their bodies as the template defines them
template <class T, class TAllocator, unsigned int uBufferCount>
class BSTObjectArena : protected TAllocator
{
    struct Page
    {
        char cBuffer[uBufferCount * sizeof(T)];
        Page* pNext;
    };

public:
    struct Iterator
    {
        Iterator() : pCurrPos(0), pCurrPage(0) {}
        Iterator(T* apCurrPos, Page* apCurrPage) : pCurrPos(apCurrPos), pCurrPage(apCurrPage) {}

        bool operator==(const Iterator& arOther) const { return pCurrPos == arOther.pCurrPos; }
        bool operator!=(const Iterator& arOther) const { return pCurrPos != arOther.pCurrPos; }

        Iterator& operator++()
        {
            ++pCurrPos;
            if (pCurrPos >= PageEndT(pCurrPage))
            {
                pCurrPage = pCurrPage->pNext;
                if (pCurrPage)
                    pCurrPos = reinterpret_cast<T*>(pCurrPage);
            }
            return *this;
        }

        T* operator->() { return pCurrPos; }
        const T* operator->() const { return pCurrPos; }

        T* pCurrPos;
        Page* pCurrPage;
    };

    BSTObjectArena()
    {
        pAvail = 0;
        pCurrAddPos = 0;
        pCurr = 0;
        pCurrHeadPos = 0;
        Size = 0;
        pHead = 0;
        ppTail = &pHead;
    }
    ~BSTObjectArena();

    T* Allocate()
    {
        if (!pCurr || pCurrAddPos == PageEnd(pCurr))
        {
            Page* pPage;
            if (pAvail)
            {
                pPage = pAvail;
                pAvail = pPage->pNext;
            }
            else
                pPage = reinterpret_cast<Page*>(TAllocator::Allocate(sizeof(Page)));

            if (pPage)
            {
                pPage->pNext = 0;
                *ppTail = pPage;
                ppTail = &pPage->pNext;
                pCurr = pPage;
            }
            else
                pCurr = 0;

            pCurrAddPos = reinterpret_cast<char*>(pCurr);
            if (!pCurrHeadPos)
                pCurrHeadPos = pCurrAddPos;
        }

        T* pItem = reinterpret_cast<T*>(pCurrAddPos);
        ++Size;
        pCurrAddPos += sizeof(T);
        return pItem;
    }

    template <class TArg1, class TArg2, class TArg3>
    unsigned int Add(TArg1 aP0, TArg2 aP1, TArg3 aP2)
    {
        T* pItem = Allocate();
        if (pItem)
            new (pItem) T(aP0, aP1, aP2);
        return Size - 1;
    }

    Iterator Begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? End() : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator End() const
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= PageEnd(pCurr))
        {
            Page* pNext = pCurr->pNext;
            if (pNext)
                pPos = reinterpret_cast<char*>(pNext);
        }
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

private:
    static const char* PageEnd(const Page* apPage) { return reinterpret_cast<const char*>(apPage) + sizeof(apPage->cBuffer); }
    static const T* PageEndT(const Page* apPage) { return reinterpret_cast<const T*>(PageEnd(apPage)); }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// Q14: the lambda of CombatGroup::UpdateClusters written out as the closure type the compiler generates for it (it
// captures nothing; its call operator is the distance between two members)
class lambda_fb071d15305f99fe457dc0efc0aaa28b
{
public:
// src: PDB 1.10.155 (the lambda's call operator and its parameters)
    float operator()(const ClusterMember& arClusterMember1, const ClusterMember& arClusterMember2) const
    {
        float fDistanceMult;
        if (arClusterMember1.pCluster == arClusterMember2.pCluster)
            fDistanceMult = arClusterMember1.pCluster ? fCombatClusterDistanceMultSharedCluster.Float() : fCombatClusterDistanceMultDefault.Float();
        else if (arClusterMember1.pCluster && arClusterMember2.pCluster)
            fDistanceMult = fCombatClusterDistanceMultDoubleCluster.Float();
        else
            fDistanceMult = fCombatClusterDistanceMultSingleCluster.Float();

        NiPoint3 kDifference = arClusterMember1.Location - arClusterMember2.Location;
        return kDifference.Dot(kDifference) * fDistanceMult * fDistanceMult;
    }
};

// Q14: the remapping step of one element as an inline helper
inline unsigned int RemapCluster(BSScrapArray<unsigned int>& arRemapClusterArray, unsigned int auiCluster, unsigned int& auiClusterCount)
{
    if (auiCluster == 0xffffffff)
        return 0xffffffff;
    unsigned int uiRemappedCluster = arRemapClusterArray[auiCluster];
    if (uiRemappedCluster == 0xffffffff)
    {
        arRemapClusterArray[auiCluster] = auiClusterCount;
        uiRemappedCluster = auiClusterCount;
        ++auiClusterCount;
    }
    return uiRemappedCluster;
}

namespace CombatMathUtilities
{
// src: PC_PDB_2019 0x141034b00 (function name, parameter and local names)
template <class TDataArray, class TDistanceFunctor>
unsigned int FindClusters(const TDataArray& arDataArray, const TDistanceFunctor& arDistanceFunctor, float afThreshold, BSScrapArray<unsigned int>& arClusterIndexArray, float afFindClosestThreshold)
{
    arClusterIndexArray.Clear(false);
    arClusterIndexArray.AddN(0xffffffff, arDataArray.size);

    BSScrapArray<unsigned int> remapClusterArray(arDataArray.size, arDataArray.size, 0xffffffff);
    BSScrapArray<float> distanceArray(arDataArray.size, arDataArray.size, FLT_MAX);

    BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128> closestClusterArena;

    unsigned int uiClusterCount = 0;

    for (unsigned int uiIndex = 1; uiIndex < arDataArray.size; ++uiIndex)
    {
        for (unsigned int uiIndex2 = 0; uiIndex2 < uiIndex; ++uiIndex2)
        {
            const float fDistance = arDistanceFunctor(arDataArray[uiIndex], arDataArray[uiIndex2]);

            if (fDistance <= afThreshold)
            {
                const unsigned int uiClusterIndex1 = arClusterIndexArray[uiIndex];
                const unsigned int uiClusterIndex2 = arClusterIndexArray[uiIndex2];
                if (uiClusterIndex1 != 0xffffffff)
                {
                    if (uiClusterIndex2 == 0xffffffff)
                        arClusterIndexArray[uiIndex2] = uiClusterIndex1;
                    else if (uiClusterIndex1 != uiClusterIndex2)
                    {
                        const unsigned int uiHighestCluster = uiClusterIndex1 > uiClusterIndex2 ? uiClusterIndex1 : uiClusterIndex2;
                        const unsigned int uiLowestCluster = uiClusterIndex1 < uiClusterIndex2 ? uiClusterIndex1 : uiClusterIndex2;
                        arClusterIndexArray[uiIndex] = uiLowestCluster;
                        for (unsigned int uiIndex3 = 0; uiIndex3 < uiIndex; ++uiIndex3)
                            arClusterIndexArray[uiIndex3] = arClusterIndexArray[uiIndex3] == uiHighestCluster ? uiLowestCluster : arClusterIndexArray[uiIndex3];
                    }
                }
                else if (uiClusterIndex2 != 0xffffffff)
                    arClusterIndexArray[uiIndex] = uiClusterIndex2;
                else
                {
                    arClusterIndexArray[uiIndex2] = uiClusterCount;
                    arClusterIndexArray[uiIndex] = uiClusterCount;
                    ++uiClusterCount;
                }
            }
            else if (fDistance <= afFindClosestThreshold)
                closestClusterArena.Add(uiIndex, uiIndex2, fDistance);
        }
    }

    uiClusterCount = 0;

    for (unsigned int uiIndex = 0; uiIndex < arClusterIndexArray.size; ++uiIndex)
    {
        arClusterIndexArray[uiIndex] = RemapCluster(remapClusterArray, arClusterIndexArray[uiIndex], uiClusterCount);
    }

    for (BSTObjectArena<BSTTuple3<unsigned int, unsigned int, float>, BSTObjectArenaScrapAlloc, 128>::Iterator iter = closestClusterArena.Begin(), iterEnd = closestClusterArena.End(); iter != iterEnd; ++iter)
    {
        const unsigned int uiIndex1 = iter->First;
        const unsigned int uiIndex2 = iter->Second;
        const unsigned int uiCluster1 = arClusterIndexArray[uiIndex1];
        const unsigned int uiCluster2 = arClusterIndexArray[uiIndex2];

        if (uiCluster1 >= uiClusterCount && uiCluster2 < uiClusterCount && iter->Third < distanceArray[uiIndex1])
        {
            distanceArray[uiIndex1] = iter->Third;
            arClusterIndexArray[iter->First] = uiCluster2 + uiClusterCount;
        }
        else if (uiCluster2 >= uiClusterCount && uiCluster1 < uiClusterCount && iter->Third < distanceArray[uiIndex2])
        {
            distanceArray[uiIndex2] = iter->Third;
            arClusterIndexArray[iter->Second] = uiCluster1 + uiClusterCount;
        }
    }

    return uiClusterCount;
}

template unsigned int FindClusters<BSScrapArray<ClusterMember>, lambda_fb071d15305f99fe457dc0efc0aaa28b>(const BSScrapArray<ClusterMember>&, const lambda_fb071d15305f99fe457dc0efc0aaa28b&, float, BSScrapArray<unsigned int>&, float);
}
}   // namespace ns_CombatMathUtilities_FindClusters
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
