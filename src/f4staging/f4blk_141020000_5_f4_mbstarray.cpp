// src/f4staging/f4blk_141020000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "BSReadWriteLock.h"
#include <intrin.h>

// @f4 0x141025910
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141025910 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSHandleRefObject : public NiRefObject {
public:
    virtual ~BSHandleRefObject();

    void DecRefCount() {
        if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1) & 0x3FFu) == 0) {
            DeleteThis();
        }
    }
};

class Actor
    : public TESForm
    , public BSHandleRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    T* get() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* apObj) {
        if (apObj && _InterlockedDecrement(reinterpret_cast<long*>(&apObj->iRefCount)) == 0) {
            delete apObj;
        }
    }
};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        RefCount<T>::Release(pObject);
    }

    T* pObject;
};

template <uint32_t INDEX_BITS = 21, uint32_t AGE_BITS = 5>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

class HandleManager;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T>& aHandle, NiPointer<T>& aOut);
};

template <class T>
class CombatHandlePtr {
public:
    explicit CombatHandlePtr(const BSPointerHandle<T>& aHandle) {
        BSPointerHandle<T> handleCopy = aHandle;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handleCopy, spObject);
        pObject = spObject.get();
    }

    T* get() const { return pObject; }

private:
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
struct BSTArrayTrivial {
    static const bool value = false;
};

template <class T, bool Trivial = BSTArrayTrivial<T>::value>
struct BSTArrayDestructHelper {
    static void Destruct(T* apData, uint32_t aCount) {
        for (uint32_t i = 0; i < aCount; ++i) {
            apData[i].~T();
        }
    }
};

template <class T>
struct BSTArrayDestructHelper<T, true> {
    static void Destruct(T*, uint32_t) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        T* pBuf = static_cast<T*>(data);
        if (pBuf) {
            BSTArrayDestructHelper<T>::Destruct(pBuf, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t aIndex) {
        return static_cast<T*>(data)[aIndex];
    }
};

template <class T>
class CombatFlagsT {
public:
    T uiFlags;
};

class BGSWorldLocation {
public:
    NiPoint3 Point;
    TESForm* pSpace;
};

class CombatActor {
public:
    BSPointerHandle<Actor> hActor;
    float fWeightedDPS;
    float fCombatStrength;
    CombatFlagsT<int32_t> Flags;
};

class CombatTarget : public CombatActor {
public:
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
    BSPointerHandle<Actor> hDetectingMember;
    uint16_t usAttackerCount;
};

class CombatObject : public NiRefObject {
};

class CombatCluster : public CombatObject {
public:
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> MemberArray;
    float BoxData[24];
    float fHeading;
};

class CombatMember : public CombatActor {
public:
    NiPointer<CombatCluster> spCluster;
};

class CombatGroup;

class DetectionListener : public NiRefObject {
public:
    virtual void OnDetectionSlot2();
    virtual void OnDetectionSlot3();
    virtual void OnDetectionSlot4();
    virtual void Unregister();
};

class CombatGroupDetectionListener : public DetectionListener {
public:
    CombatGroup* pCombatGroup;
};

class CombatBlackboard {
public:
    ~CombatBlackboard();

    static void operator delete(void* apPtr) {
        MemoryManager::Instance().Deallocate(apPtr, false);
    }

    uint64_t aMapData[6];
    uint64_t aStackData[2];
    BSReadWriteLock Lock;
    uint32_t uiFlags;
};

class TESObjectREFR;

class BSPathingLOSGridMap {
public:
    virtual ~BSPathingLOSGridMap();

    uint64_t aNavMeshToLOSGridMap[6];
    float fPercentSeen;
    BSPathingLocation Center;
    float fRadius;
    float fSightRadius;
    BSReadWriteLock Lock;
    uint32_t iRefCount;
};

class CombatSearchLocation {
public:
    BGSWorldLocation WorldLoc;
    BSPointerHandle<Actor> hActor;
    int32_t eType;
    AITimeStamp fTimeStamp;
    float fRadius;
    CombatFlagsT<int32_t> Flags;
};

struct CombatSearchDoor {
    BSPointerHandle<TESObjectREFR> hDoor;
    BSPointerHandle<TESObjectREFR> hLinkedDoor;
    uint8_t ucFailedAttempts;
    bool bInvestigated;
    bool bReserved;
};

template <> struct BSTArrayTrivial<CombatTarget> { static const bool value = true; };
template <> struct BSTArrayTrivial<CombatSearchLocation> { static const bool value = true; };
template <> struct BSTArrayTrivial<CombatSearchDoor> { static const bool value = true; };

class CombatManager {
public:
    void NotifyCombatGroupRemovedMember(CombatGroup* apGroup, Actor* apMember);
};

extern CombatManager* DAT_1459d9dc8;
extern void FUN_141085580(CombatManager* apMgr, CombatGroup* apGroup, Actor* apTarget);

class CombatGroup {
public:
    ~CombatGroup();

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
    BSTSmartPointer<BSPathingLOSGridMap> spPathingLOSGridMap;
    AITimer SearchUpdateTimer;
    AITimer SearchAreaUpdateTimer;
    AITimeStamp fSearchStartedTimeStamp;
    BSPointerHandle<Actor> hSearchingMember;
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

// src: PC_PDB_2019 0x141025910
CombatGroup::~CombatGroup() {
    for (uint32_t i = 0, uiCount = TargetArray.size; i < uiCount; ++i) {
        CombatHandlePtr<Actor> sptarget(TargetArray[i].hActor);
        if (Actor* pTarget = sptarget.get()) {
            FUN_141085580(DAT_1459d9dc8, this, pTarget);
        }
    }
    for (uint32_t i = 0, uiCount = MemberArray.size; i < uiCount; ++i) {
        CombatHandlePtr<Actor> spmember(MemberArray[i].hActor);
        if (Actor* pMember = spmember.get()) {
            DAT_1459d9dc8->NotifyCombatGroupRemovedMember(this, pMember);
        }
    }
    delete pCombatBlackboard;
    spDetectionListener->Unregister();
}
}   // namespace f4m_141025910
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
