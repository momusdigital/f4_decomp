#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
inline void* operator new(unsigned __int64 aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
inline void operator delete(void* apPtr) { MemoryManager::Instance().Deallocate(apPtr, false); }
#include <new.h>
#include "NiPointer.h"
#include "SEX.h"
#include "shared/HandleManager.h"
#include "shared/IAIWorldLocation.h"
#include "shared/IProcedureTreeExecState.h"
#include "types/BSActorPathingMessageQueue.h"
#include "types/PackageTarget.h"
#include "enums/BGSSandbox.h"


template<class T, template<class> class Traits> class BSTSmartPointer;
template<class T> struct BSTSmartPointerIntrusiveRefCount;
class Actor;
class TESObjectCELL;
class TESRace;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class BSPathingRequest;

extern float fAIMarkerDestinationRadius_uValue_str;
extern float fFurnitureMarkerAngleTolerance_uValue_str;
extern float DEG_TO_RAD_BGSProcedureSandbox;
extern float fStandingEnterOnlyWeightMultiplier_uValue_str;
extern float fFurnitureWalkingEntryMinAcceptableDistance_uValue_str;

template<class T, class Allocator> class BSTArray;
template<class T, class U> struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const T& first_, const U& second_) : First(first_), Second(second_) {}
    T First;
    U Second;
};

namespace TupleUtils
{
    template<class T, class U> struct SecondObjectGreaterThanOperator
    {
        bool operator()(const BSTTuple<T, U>& a, const BSTTuple<T, U>& b) const { return a.Second > b.Second; }
    };
}


class ExtraDataList
{
public:
    uint64_t unknown000;
    uint64_t ExtraData_pHead;
    uint64_t ExtraData_ppTail;
    uint64_t ExtraData_pFlags;
    BSReadWriteLock lock;
};

class TESFormStandIn
{
public:
    virtual ~TESFormStandIn();

    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

class TESObjectREFR : public TESFormStandIn, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldspace();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMarkerUser(unsigned int uiMarkerIndex, bool bUnused) const;

    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t pSinksA_pBuffer;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    TESObjectCELL* pParentCell;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t unknown0d0;
    uint64_t unknown0d8;
    uint64_t data_pObjectReference;
    uint64_t unknown0e8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    ExtraDataList* pExtraList;
    uint64_t unknown108;
};

class Actor : public TESObjectREFR
{
public:
    virtual ~Actor();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2a0();
    virtual void unknown2a8();
    virtual void unknown2b0();
    virtual void unknown2b8();
    virtual void unknown2c0();
    virtual void unknown2c8();
    virtual void unknown2d0();
    virtual void unknown2d8();
    virtual void unknown2e0();
    virtual void unknown2e8();
    virtual void unknown2f0();
    virtual void unknown2f8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3a0();
    virtual void unknown3a8();
    virtual void unknown3b0();
    virtual void unknown3b8();
    virtual void unknown3c0();
    virtual void unknown3c8();
    virtual void unknown3d0();
    virtual void unknown3d8();
    virtual void unknown3e0();
    virtual void unknown3e8();
    virtual void unknown3f0();
    virtual void unknown3f8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual TESRace* GetVisualsRace() const;
    SEX GetAnimationSex() const;
    const NiPoint3& GetLocationOnActor() const;
    float GetNormalizedSpeedFromMoveMode(bool bSwimming, bool bFlying) const;
    void BuildRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& spRequest, const NiPoint3& rkLocation, TESObjectCELL* pCell, TESWorldSpace* pWorldSpace, float fSpeed, BSPathingAvoidNodeArray* pAvoidNodes, bool bUnknown);
};

template<class T, template<class> class Traits> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* pObject) : pPtr(pObject) { Traits<T>::Acquire(pObject); }
    BSTSmartPointer(const BSTSmartPointer& r) : pPtr(r.pPtr) { Traits<T>::Acquire(r.pPtr); }
    ~BSTSmartPointer() { Traits<T>::Release(pPtr); }
    BSTSmartPointer& operator=(T* pObject)
    {
        if (pObject != pPtr)
        {
            T* pOld = pPtr;
            pPtr = Traits<T>::Acquire(pObject);
            Traits<T>::Release(pOld);
        }
        return *this;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        if (other.pPtr != pPtr)
        {
            T* pOld = pPtr;
            pPtr = Traits<T>::Acquire(other.pPtr);
            Traits<T>::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class BSPathingRequest : public NiRefObject
{
public:
    BSPathingRequest();
    virtual ~BSPathingRequest();

    // Q14: inline setters for request goal flags and values
    void SetFlagA()
    {
        Goal_Location_uiClientData &= 0xfd;
        Goal_Location_uiClientData |= 1;
    }
    void SetGoal(float afValue, float afRadius, float afDefaultRadius)
    {
        Goal_Location_uiClientData &= 0xf7;
        Goal_Location_uiClientData |= 4;
        Goal_TargetPoint_x = afValue;
        if (afRadius != afDefaultRadius)
            Goal_fTargetAngleTolerance = afRadius;
    }

    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t Start_Location_pNavMesh;
    uint64_t Start_Location_pNavMeshes;
    uint64_t Start_Location_spCell_pPtr;
    uint64_t unknown038;
    uint64_t unknown040;
    float Goal_TargetPoint_x;
    uint32_t Goal_TargetPoint_y;
    uint32_t Goal_TargetPoint_z;
    float Goal_fTargetAngleTolerance;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t Goal_Location_pNavMesh;
    uint64_t Goal_Location_pNavMeshes;
    uint64_t Goal_Location_spCell_pPtr;
    uint16_t Goal_Location_usTriangle;
    uint8_t Goal_Location_uiFlags;
    uint8_t Goal_Location_uiClientData;
    uint32_t unknown084;
    uint64_t unknown088;
    float fNormalizedSpeed;
    uint32_t unknown094;
    uint64_t Restrictions_spAvoidNodeArray_m_pObject;
    uint64_t unknown0a0;
    uint64_t unknown0a8;
    uint64_t unknown0b0;
    uint16_t SearchParameters_uiRetryCount;
    uint16_t SearchParameters_uiFlags;
    uint32_t unknown0bc;
    uint64_t unknown0c0;
    uint64_t unknown0c8;
    uint64_t ActorAttributes_spLockData_pPtr;
    uint64_t unknown0d8;
    uint64_t unknown0e0;
    uint64_t unknown0e8;
    uint64_t unknown0f0;
    uint64_t unknown0f8;
    uint64_t spDefaultParameters_pPtr;
    uint64_t unknown108;
    uint64_t unknown110;
    uint64_t unknown118;
    uint64_t OptionalStartArray_pBuffer;
    uint64_t unknown128;
    uint64_t unknown130;
    uint16_t unknown138;
    uint8_t bDisablePathEndIdle;
    uint8_t unknown13b;
    uint32_t unknown13c;
};

class PathingRequest : public BSPathingRequest
{
public:
    PathingRequest();
};

template<class T> struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* p) { if (p) p->IncRefCount(); return p; }
    static void Release(T* pObject)
    {
        if (pObject && _InterlockedDecrement(reinterpret_cast<long*>(&pObject->m_uiRefCount)) == 0)
            delete pObject;
    }
};

template<class HandleType> class BSPointerHandleManager;
template<> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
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

template<class T, class HandleManagerClass> class BSPointerHandleManagerInterface
{
public:
    typedef T ValueType;
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& rkHandle, NiPointer<T>& rspOut)
    {
        if (rkHandle.iBits != 0)
        {
            unsigned int uiIndex = rkHandle.iBits & 0x1fffff;
            unsigned int uiAge = rkHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            rspOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiAge) || (rspOut->m_uiRefCount >> 11) != uiIndex)
            {
                rkHandle.iBits = 0;
                rspOut = 0;
            }
        }
        else
        {
            rspOut = 0;
        }
        return rspOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& rkHandle, NiPointer<T>& rspOut)
    {
        if (rkHandle.iBits != 0)
        {
            unsigned int uiIndex = rkHandle.iBits & 0x1fffff;
            unsigned int uiAge = rkHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            rspOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiAge) || (rspOut->m_uiRefCount >> 11) != uiIndex)
                rspOut = 0;
        }
        else
        {
            rspOut = 0;
        }
        return rspOut != 0;
    }
};

template<class Manager> class BSPointerHandleSmartPointer : public NiPointer<typename Manager::ValueType>
{
public:
    typedef typename Manager::ValueType ObjectType;
    BSPointerHandleSmartPointer() {}
    // Q14: inline handle lookup constructor matching the non-clearing check path
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<ObjectType, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        if (arHandle.iBits != 0)
        {
            unsigned int uiIndex = arHandle.iBits & 0x1fffff;
            unsigned int uiAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            NiPointer<ObjectType>::operator=(static_cast<ObjectType*>(static_cast<BSHandleRefObject*>(rEntry.spPointer)));
            if (!rEntry.IsValid(uiAge) ||
                (this->m_pObject->m_uiRefCount >> 11) != uiIndex)
                NiPointer<ObjectType>::operator=(0);
        }
    }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefSmartPointer;
class ActorSmartPointer : public NiPointer<Actor>
{
public:
    ActorSmartPointer() {}
    explicit ActorSmartPointer(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arHandle, *this);
    }
};

class PathManagerImpl;
class BSPathManager
{
public:
    BSPathManager();
    ~BSPathManager();
    static BSPathManager* QInstance()
    {
        static BSPathManager instance;
        return &instance;
    }
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& spRequest, const BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount>& spQueue, bool bUnknown);

    PathManagerImpl* pImpl;
    uint64_t UpdateTimer_iStartTime;
    uint64_t UpdateTimer_iTargetTime;
    uint8_t PerformanceTimer;
    bool bForceImmediate;
    uint16_t unknown01a;
    uint32_t unknown01c;
};


template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    static void DestructItems(T* pItems, unsigned int uiCount)
    {
        for (unsigned int i = 0; i < uiCount; ++i)
            pItems[i].~T();
    }
    ~BSTArray()
    {
        T* pBuffer = static_cast<T*>(QBuffer());
        if (pBuffer)
        {
            DestructItems(pBuffer, size);
            Allocator::Deallocate();
            size = 0;
        }
    }
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int uiIndex) { return static_cast<T*>(QBuffer())[uiIndex]; }
    const T& operator[](unsigned int uiIndex) const { return QBuffer()[uiIndex]; }
    unsigned int Add(const T& value)
    {
        unsigned int uiIndex;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            uiIndex = AddUninitialized(functor, QAllocSize(), sizeof(T));
        }
        if (uiIndex != 0xffffffffu)
            new (&static_cast<T*>(QBuffer())[uiIndex]) T(value);
        return uiIndex;
    }
    // Q14: omit the invalid-index check when appending known zero entries
    void PushBack(const T& value)
    {
        unsigned int uiIndex;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            uiIndex = AddUninitialized(functor, QAllocSize(), sizeof(T));
        }
        new (&static_cast<T*>(QBuffer())[uiIndex]) T(value);
    }
};

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct BSTDefaultBinaryHeap {};

template<class T, class Compare, class Heap> class BSTPriorityQueue
{
public:
    void InitialReserve(unsigned int uiCount, unsigned int uiItemSize)
    {
        HeapArray.InitialReserve(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&HeapArray), uiCount, uiItemSize);
    }
    bool QEmpty() const { return HeapArray.QSize() == 0; }
    unsigned int QSize() const { return HeapArray.QSize(); }
    void Push(const T& value)
    {
        // Q14: write Second before First after AddUninitialized to match field store order
        unsigned int uiIndex;
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&HeapArray);
            uiIndex = HeapArray.AddUninitialized(functor, HeapArray.QAllocSize(), sizeof(T));
        }
        if (uiIndex != 0xffffffffu)
        {
            T* pElem = static_cast<T*>(HeapArray.QBuffer()) + uiIndex;
            if (pElem)
            {
                pElem->Second = value.Second;
                pElem->First = value.First;
            }
        }
        if (uiIndex == 0xffffffffu)
            return;
        MoveUp(uiIndex);
    }
    unsigned int MoveUp(unsigned int uiHole)
    {
        if (uiHole == 0)
            return uiHole;
        T temp;
        memcpy_s(&temp, sizeof(T), &HeapArray[uiHole], sizeof(T));
        unsigned int uiOrig = uiHole;
        while (uiHole > 0)
        {
            unsigned int uiParent = (uiHole - 1) / 2;
            if (!(temp.Second < HeapArray[uiParent].Second))
                break;
            memcpy_s(&HeapArray[uiHole], sizeof(T), &HeapArray[uiParent], sizeof(T));
            uiHole = uiParent;
        }
        if (uiHole != uiOrig)
            memcpy_s(&HeapArray[uiHole], sizeof(T), &temp, sizeof(T));
        return uiHole;
    }
    unsigned int MoveDown(unsigned int uiHole)
    {
        if (uiHole >= HeapArray.size / 2)
            return uiHole;
        T temp;
        memcpy_s(&temp, sizeof(T), &HeapArray[uiHole], sizeof(T));
        unsigned int uiOrig = uiHole;
        while (uiHole < HeapArray.size / 2)
        {
            unsigned int uiChild = uiHole * 2 + 1;
            if (uiChild < HeapArray.size - 1 && HeapArray[uiChild + 1].Second < HeapArray[uiChild].Second)
                ++uiChild;
            if (temp.Second < HeapArray[uiChild].Second)
                break;
            memcpy_s(&HeapArray[uiHole], sizeof(T), &HeapArray[uiChild], sizeof(T));
            uiHole = uiChild;
        }
        if (uiHole != uiOrig)
            memcpy_s(&HeapArray[uiHole], sizeof(T), &temp, sizeof(T));
        return uiHole;
    }
    bool Pop() { T discarded; return Pop(discarded); }
    bool Pop(T& rOut)
    {
        if (HeapArray.size == 0)
            return false;
        // Q14: guard self-copy with front-first comparison
        if (&HeapArray[0] != &rOut)
        {
            rOut.First = HeapArray[0].First;
            rOut.Second = HeapArray[0].Second;
        }
        if (HeapArray.size == 1)
        {
            HeapArray.MoveItems(HeapArray.QBuffer(), 0, HeapArray.size, 0, sizeof(T));
            --HeapArray.size;
            return true;
        }
        // Q14: swap 8-byte tuple as one word so both loads precede the front-then-back stores
        unsigned int uiLast = HeapArray.size - 1;
        unsigned __int64* pF = reinterpret_cast<unsigned __int64*>(&HeapArray[0]);
        unsigned __int64* pB = reinterpret_cast<unsigned __int64*>(&HeapArray[uiLast]);
        unsigned __int64 t0 = *pF;
        *pF = *pB;
        *pB = t0;
        --HeapArray.size;
        MoveDown(0);
        return true;
    }
    BSTArray<T, BSTArrayHeapAllocator> HeapArray;
};

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int uiMax);
}

namespace InteractionUtils
{
    struct EntryPoint
    {
        NiPoint3 Position;
        uint32_t unknown00c;
        const void* pIdle;
        uint64_t SubGraphID;
        float fRotation;
        float fLeftFootAnimTime;
        float fRightFootAnimTime;
        uint32_t unknown02c;
    };
    struct MarkerData
    {
        unsigned int iMarkerId;
        uint32_t unknown004;
        BSScrapArray<EntryPoint> EntriesA;
    };
    bool GetAllAvailableEntryPoints(TESObjectREFR& rkRef, const TESRace& rkRace, SEX eSex, bool bUnused1, bool bUnused2, TESObjectREFR& rkMarkerRef, BSScrapArray<MarkerData>& rMarkers);
}

struct SandBoxTarget
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    unsigned int eProcedure;
    int iBaseScore;
    unsigned int iFurnitureIndex;
    int iCachedScore;
};

struct SandboxFurnitureInfo
{
    unsigned int uiCurrentPathToEntryIndex;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathToRequest;
    InteractionUtils::EntryPoint CurrentPathToEntry;
    unsigned int uiCurrentPathToMarkerID;
    unsigned int uiCurrentProcedureTargetIndex;
    bool bHasWalkingEnter;
    uint8_t unknown049;
    uint16_t unknown04a;
    uint32_t unknown04c;

    void AdvanceAttempt(unsigned int uiQueueSize)
    {
        unsigned int uiNext = uiCurrentPathToEntryIndex + 1;
        uiCurrentPathToEntryIndex = uiNext >= uiQueueSize ? 0xffffffffu : uiNext;
    }
};


class BGSProcedureSandboxExecState
{
private:
    bool GenerateAndSubmitPathRequestToRandomFurniture(Actor* apActor);

public:
    virtual ~BGSProcedureSandboxExecState();

private:
    int eState;
    BSTArray<SandBoxTarget, BSTArrayHeapAllocator> PotentialTargets;
    BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator> PotentialFurnitures;
    const IAIWorldLocation* pLocation;
    const PackageTarget* pAllowedTargets;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest;
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spPathToFurnitureQueue;
    int iNumPendingPathRequests;
    unsigned int uiBitFlag;
    int eProcedure;
    IProcedureTreeExecState* pProcedureExecState;
    uint64_t TargetWrapper078;
    uint64_t TargetWrapper080;
    uint64_t TargetWrapper088;
    uint64_t TargetWrapper090;
    float fProcedureDuration;
    float fLastTimeChanged;
    float NextTimeToChangeLocations;
    float NextTimeToScanWorld;
    float AtLocationLongEnough;
    int iIdleMarkers;
    float HeightUp;
    float HeightDown;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentTargetObject;
    unsigned char cCurrentTargetMarker;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPrevTargetObject;
    unsigned int iActivityStartDay;
    float fActivityStartHour;
    float fActivityDuration;
    float fEnergy;
    float fMinWanderDist;
    int eActivity;
    unsigned char ucProcedureWeight[7];
    bool bStarted;
    bool bShouldPickNewProcedure;
    bool bChair;
    bool bBed;
    bool bWanderPreferred;
    bool bMightHaveNextLocation;
    bool bReservationWasStolen;
    bool bUseOwnedOnly;
    bool bSceneFiller;
};

// src: PC_PDB_2019 0x1406f99d0
bool BGSProcedureSandboxExecState::GenerateAndSubmitPathRequestToRandomFurniture(Actor* apActor)
{
    unsigned int uiTargetCount = PotentialTargets.QSize();
    unsigned int uiTotalScore = 0;
    bool bResult = false;
    BSScrapArray<unsigned int> uitempFurnitureScoresA;
    uitempFurnitureScoresA.InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&uitempFurnitureScoresA), uiTargetCount, sizeof(unsigned int));
    if (apActor)
    {
        for (unsigned int uiIndex = 0; uiIndex < PotentialTargets.QSize(); ++uiIndex)
        {
            const SandBoxTarget& rkTarget = PotentialTargets[uiIndex];
            if ((rkTarget.eProcedure < BGSSandbox::PROCEDURE_EAT || rkTarget.eProcedure > BGSSandbox::PROCEDURE_USE_IDLE_MARKER || rkTarget.eProcedure == BGSSandbox::PROCEDURE_EAT_SITTING) &&
                rkTarget.hTarget.iBits != hCurrentTargetObject.iBits &&
                !PotentialFurnitures[rkTarget.iFurnitureIndex].spPathToRequest.pPtr &&
                PotentialFurnitures[rkTarget.iFurnitureIndex].uiCurrentPathToEntryIndex != 0xffffffffu)
            {
                unsigned int uiScore = PotentialFurnitures[rkTarget.iFurnitureIndex].bHasWalkingEnter
                    ? rkTarget.iCachedScore
                    : (unsigned int)ceilf((float)rkTarget.iCachedScore * fStandingEnterOnlyWeightMultiplier_uValue_str);
                uitempFurnitureScoresA.Add(uiScore);
                uiTotalScore += uiScore;
            }
            else
            {
                uitempFurnitureScoresA.PushBack(0);
            }
        }
        if (uiTotalScore)
        {
            int iRemaining = BSRandom::UnsignedInt(uiTotalScore);
            for (unsigned int uiTargetIndex = 0; uiTargetIndex < uitempFurnitureScoresA.QSize(); ++uiTargetIndex)
            {
                iRemaining -= uitempFurnitureScoresA[uiTargetIndex];
                if (iRemaining < 0)
                {
                    BSScrapArray<InteractionUtils::MarkerData> markersA;
                    NiPointer<TESObjectREFR> spref;
                    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(PotentialTargets[uiTargetIndex].hTarget, spref);
                    if (spref)
                    {
                        BSReadWriteLock* pLock = &spref->pExtraList->lock;
                        pLock->LockForRead();
                        TESRace* pRace = apActor->GetVisualsRace();
                        if (pRace)
                            InteractionUtils::GetAllAvailableEntryPoints(*apActor, *pRace, apActor->GetAnimationSex(), false, true, *spref, markersA);
                        if (pLock)
                            pLock->UnlockRead();
                    }

                    typedef BSTTuple<unsigned int, float> EntryTuple;
                    typedef TupleUtils::SecondObjectGreaterThanOperator<unsigned int, float> EntryCompare;
                    typedef BSTPriorityQueue<EntryTuple, EntryCompare, BSTDefaultBinaryHeap> EntryQueue;
                    EntryQueue EntryIndexPriorityqueue;
                    EntryIndexPriorityqueue.InitialReserve(0, sizeof(EntryTuple));
                    unsigned int uiEntryIndex = 0;
                    for (unsigned int uiMarker = 0; uiMarker < markersA.QSize(); ++uiMarker)
                    {
                        for (unsigned int uiPoint = 0; uiPoint < markersA[uiMarker].EntriesA.QSize(); ++uiPoint, ++uiEntryIndex)
                        {
                            if (markersA[uiMarker].EntriesA[uiPoint].fLeftFootAnimTime == FLT_MAX &&
                                markersA[uiMarker].EntriesA[uiPoint].fRightFootAnimTime == FLT_MAX &&
                                PotentialFurnitures[PotentialTargets[uiTargetIndex].iFurnitureIndex].bHasWalkingEnter)
                                continue;
                            const NiPoint3& rkPos = markersA[uiMarker].EntriesA[uiPoint].Position;
                            const NiPoint3& rkActorLocation = apActor->GetLocationOnActor();
                            float fDeltaX = rkActorLocation.x - rkPos.x;
                            float fDeltaY = rkActorLocation.y - rkPos.y;
                            float fDeltaZ = rkActorLocation.z - rkPos.z;
                            float fDistanceSquared = fDeltaX * fDeltaX + fDeltaY * fDeltaY + fDeltaZ * fDeltaZ;
                            if (fDistanceSquared <= fFurnitureWalkingEntryMinAcceptableDistance_uValue_str * fFurnitureWalkingEntryMinAcceptableDistance_uValue_str)
                                continue;
                            EntryIndexPriorityqueue.Push(EntryTuple(uiEntryIndex, fDistanceSquared));
                        }
                    }

                    unsigned int uiQueueSize = EntryIndexPriorityqueue.QSize();
                    bool bPopped = true;
                    // Q14: declare uiSkip before rkFurniture so the target offset stays split into rcx
                    unsigned int uiSkip = 0;
                    SandboxFurnitureInfo& rkFurniture = PotentialFurnitures[PotentialTargets[uiTargetIndex].iFurnitureIndex];
                    for (; uiSkip < rkFurniture.uiCurrentPathToEntryIndex && bPopped; ++uiSkip)
                        bPopped = EntryIndexPriorityqueue.Pop();
                    EntryTuple targetEntryIndexTuple;
                    while (bPopped && !bResult)
                    {
                        EntryIndexPriorityqueue.Pop(targetEntryIndexTuple);
                        unsigned int uiCounter = 0;
                        bool bFound = false;
                        for (unsigned int uiMarker = 0; uiMarker < markersA.QSize() && !bFound; ++uiMarker)
                        {
                            for (unsigned int uiPoint = 0; uiPoint < markersA[uiMarker].EntriesA.QSize() && !bFound; ++uiPoint)
                            {
                                if (targetEntryIndexTuple.First == uiCounter)
                                {
                                    bFound = true;
                                    RefSmartPointer spFurnitureRef(PotentialTargets[uiTargetIndex].hTarget);
                                    if (!spFurnitureRef)
                                    {
                                        rkFurniture.AdvanceAttempt(uiQueueSize);
                                    }
                                    else
                                    {
                                        ActorSmartPointer spuser(spFurnitureRef->GetMarkerUser(uiMarker, true));
                                        if (spref && (!spuser || spuser == apActor))
                                        {
                                            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> sppathRequest;
                                            sppathRequest = new PathingRequest;
                                            // Q14: read pParentCell before GetWorldspace so it stays in r14 across the call
                                            TESObjectCELL* pCell = spref->pParentCell;
                                            apActor->BuildRequest(sppathRequest, markersA[uiMarker].EntriesA[uiPoint].Position, pCell, spref->GetWorldspace(), fAIMarkerDestinationRadius_uValue_str, 0, true);
                                            sppathRequest->SetFlagA();
                                            // Q14: stage rotation and normalized speed in locals before storing on sppathRequest
                                            float fRot = markersA[uiMarker].EntriesA[uiPoint].fRotation;
                                            sppathRequest->SetGoal(fRot, DEG_TO_RAD_BGSProcedureSandbox * fFurnitureMarkerAngleTolerance_uValue_str, FLT_MIN);
                                            sppathRequest->SearchParameters_uiFlags &= 0xfffe;
                                            if (markersA[uiMarker].EntriesA[uiPoint].fLeftFootAnimTime != FLT_MAX || markersA[uiMarker].EntriesA[uiPoint].fRightFootAnimTime != FLT_MAX)
                                            {
                                                float fSpeed = apActor->GetNormalizedSpeedFromMoveMode(false, false);
                                                sppathRequest->fNormalizedSpeed = fSpeed;
                                                sppathRequest->bDisablePathEndIdle = 1;
                                            }
                                            BSPathManager::QInstance()->BuildPath(sppathRequest, spPathToFurnitureQueue, true);
                                            // Q14: hold non-const MarkerData reference so the entry copy and marker ID share one base load
                                            InteractionUtils::MarkerData& rkMarkerAfter = markersA[uiMarker];
                                            const InteractionUtils::EntryPoint& rkPointAfter = rkMarkerAfter.EntriesA[uiPoint];
                                            rkFurniture.CurrentPathToEntry.Position = rkPointAfter.Position;
                                            rkFurniture.CurrentPathToEntry.pIdle = rkPointAfter.pIdle;
                                            rkFurniture.CurrentPathToEntry.SubGraphID = rkPointAfter.SubGraphID;
                                            rkFurniture.CurrentPathToEntry.fRotation = rkPointAfter.fRotation;
                                            rkFurniture.CurrentPathToEntry.fLeftFootAnimTime = rkPointAfter.fLeftFootAnimTime;
                                            rkFurniture.CurrentPathToEntry.fRightFootAnimTime = rkPointAfter.fRightFootAnimTime;
                                            rkFurniture.uiCurrentPathToMarkerID = rkMarkerAfter.iMarkerId;
                                            rkFurniture.AdvanceAttempt(uiQueueSize);
                                            rkFurniture.spPathToRequest = sppathRequest;
                                            rkFurniture.uiCurrentProcedureTargetIndex = uiTargetIndex;
                                            ++iNumPendingPathRequests;
                                            bResult = true;
                                        }
                                    }
                                }
                                else
                                {
                                    ++uiCounter;
                                }
                            }
                        }
                        if (!bResult)
                            bPopped = EntryIndexPriorityqueue.Pop();
                    }
                    if (!bPopped)
                        rkFurniture.uiCurrentPathToEntryIndex = 0xffffffffu;
                    // Q14: exit the loop unconditionally after processing the selected target
                    uiTargetIndex = uitempFurnitureScoresA.QSize();
                }
            }
        }
    }
    return bResult;
}
