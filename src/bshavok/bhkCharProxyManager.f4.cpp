// Functions of bshavok/bhkCharProxyManager in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include "NiPointer.h"
#include "shared/BSTArrayIterator.h"
#include "types/hkTask.h"
#include "types/hknpCharacterProxyListener.h"

// @f4 0x141dd2380  bshavok/bhkCharProxyManager.cpp:187
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMonitorStream_m_instance;    // hkMonitorStream's thread-local slot
extern const char str_TtbhkCharProxyManager_BeforeWholePhysics[];     // timer begin command string
extern const char str_Et[];     // timer end command string

// Havok's per-thread timer stream (hk2014 layout: start, end, capacity, capacity minus 16)
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
    };

    static hkMonitorStream* getInstancePtr() { return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};


struct hkTaskGraph
{
    struct TaskIdDiscriminant;
    typedef hkHandle<hkUint16, 0xffff, TaskIdDiscriminant> TaskId;

    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };

    struct Dependency
    {
        TaskId m_parentId;
        TaskId m_childId;
    };

    TaskId addTaskAndDontIncrementReference(hkTask* task, int multiplicity)
    {
        TaskId taskId(m_tasks.getSize());
        TaskInfo& taskInfo = m_tasks.expandOne();
        taskInfo.m_task.setAndDontIncrementRefCount(task);
        taskInfo.m_multiplicity = multiplicity;
        return taskId;
    }

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};



template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    ~BSTArray()
    {
        if (this->QBuffer()) {
            T* pItems = static_cast<T*>(this->QBuffer());
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    template <class U> uint32_t GetItemIndex(const U& item) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i) {
            if (static_cast<const T*>(this->data)[i] == item)
                uiIndex = i;
        }
        return uiIndex;
    }
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// The hash table of a BSTHashMap (48 bytes); field names are guesses, the map is not used here.
template <class K, class V>
class BSTDefaultScatterTable
{
public:
    uint64_t uiUnknown00;
    uint32_t uiUnknown08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    void* pAllocatorUnknown;
    void* pEntries;
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap : public Table<K, V>
{
};

class bhkCharacterController : public NiRefObject
{
public:
    // slots 2 to 63 are not used here
    virtual void GetRTTI(); virtual void Unk_03(); virtual void Unk_04(); virtual void IsSwitchNode(); virtual void IsFadeNode();
    virtual void IsMultiBoundNode(); virtual void IsGeometry(); virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape(); virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape();
    virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight(); virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint(); virtual void IsbhkNPCollisionObject(); virtual void CreateClone();
    virtual void LoadBinary(); virtual void LinkObject(); virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual();
    virtual void ProcessClone(); virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize();
    virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void SetSceneGraphObject(); virtual void UpdateWorldData();
    virtual void Initialize(); virtual void Convert(); virtual void LockMotionImpl(); virtual void CreateInstance(); virtual void AddToWorld();
    virtual void RemoveFromWorld(); virtual void SetCollisionFilterInfo(); virtual void GetKeepDistanceImpl(); virtual void InitPhysicsSystemImpl(); virtual void GetPositionImpl();
    virtual void SetPositionImpl(); virtual void GetPredictedPositionImpl(); virtual void ClearPreviousStepCachedDataImpl(); virtual void GetTransformImpl(); virtual void SetTransformImpl();
    virtual void GetLinearVelocityImpl(); virtual void SetLinearVelocityImpl(); virtual void CheckPenetrationImpl(); virtual void IntegrateStepImpl(); virtual void FinishMoveImpl();
    virtual void CheckSupportImpl(); virtual void SetWorldImpl();
    virtual void* GetTriggerSeen();   // slot 64 (+0x200); name is a guess from the task it gates
};


class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController
{
public:
    static void GetProxies(BSScrapArray<NiPointer<bhkCharProxyController> >& arProxiesA);
};

class bhkWorld;

bool BSTArray_SetSize_bhkCharProxyManager(void* apArray, uint32_t auiSize);   // BSTArray<ThreadLocalCharRBDeferredCmds, ...>::SetSize

class bhkIWorldStepListener
{
public:
    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int aiNumThreads, hkTaskGraph* apTaskGraphOut) = 0;

    bhkWorld* pWorld;   // name is a guess
};

class bhkCharProxyManager : public bhkIWorldStepListener
{
public:
    struct ThreadLocalCharRBDeferredCmds;
    typedef BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> DeferredCmdsArray;

    virtual void BeforeWholePhysicsUpdate_GenerateGraphImpl(int aiNumThreads, hkTaskGraph* apTaskGraphOut);

    BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator> ProxyControllersA;
    BSTHashMap<bhkCharProxyController*, unsigned int, BSTDefaultScatterTable> mProxyControllerIndex;
    DeferredCmdsArray DeferredCommandsA;
};

namespace {

class CharProxyBeforeWholePhysicsUpdateTask : public hkTask
{
public:
    CharProxyBeforeWholePhysicsUpdateTask(bhkCharProxyController* apController,
                                          bhkCharProxyManager::DeferredCmdsArray* apDeferredCommandsA, bhkWorld* apWorld)
        : pController(apController), pDeferredCommandsA(apDeferredCommandsA), pWorld(apWorld)
    {
    }

    virtual void process();

    bhkCharProxyController* pController;
    bhkCharProxyManager::DeferredCmdsArray* pDeferredCommandsA;
    bhkWorld* pWorld;
    uint64_t uiUnknown28;   // not set by the constructor; meaning unknown
};

class CharProxyBeforeWholePhysicsUpdateTriggerSeenTask : public hkTask
{
public:
    CharProxyBeforeWholePhysicsUpdateTriggerSeenTask(bhkCharProxyController* apController,
                                                     bhkCharProxyManager::DeferredCmdsArray* apDeferredCommandsA)
        : pController(apController), pDeferredCommandsA(apDeferredCommandsA)
    {
    }

    virtual void process();

    bhkCharProxyController* pController;
    bhkCharProxyManager::DeferredCmdsArray* pDeferredCommandsA;
};

}

// src: PC_PDB_2019 0x141dd2380
void bhkCharProxyManager::BeforeWholePhysicsUpdate_GenerateGraphImpl(int aiNumThreads, hkTaskGraph* apTaskGraphOut)
{
    hkMonitorStream* pStream = hkMonitorStream::getInstancePtr();
    if (pStream->m_end < pStream->m_capacityMinus16) {
        hkMonitorStream::TimerCommand* pCommand = reinterpret_cast<hkMonitorStream::TimerCommand*>(pStream->m_end);
        pCommand->m_commandAndMonitor = str_TtbhkCharProxyManager_BeforeWholePhysics;
        pCommand->m_time0 = static_cast<hkUint32>(__rdtsc());
        pStream->m_end = reinterpret_cast<char*>(pCommand + 1);
    }

    BSTArray_SetSize_bhkCharProxyManager(&DeferredCommandsA, aiNumThreads + 1);

    for (uint32_t i = 0; i < ProxyControllersA.size; ++i) {
        bhkCharProxyController* pController = ProxyControllersA[i];
        apTaskGraphOut->addTaskAndDontIncrementReference(
            new CharProxyBeforeWholePhysicsUpdateTask(pController, &DeferredCommandsA, pWorld), 1);
    }

    {
        BSScrapArray<NiPointer<bhkCharProxyController> > allCharProxyA;
        bhkCharProxyController::GetProxies(allCharProxyA);
        for (BSScrapArray<NiPointer<bhkCharProxyController> >::iterator&& it = allCharProxyA.begin(), && itEnd = allCharProxyA.end();
             it != itEnd; ++it) {
            uint32_t uiIndex = ProxyControllersA.GetItemIndex(*it);
            if (uiIndex == 0xFFFFFFFF && (*it)->GetTriggerSeen()) {
                apTaskGraphOut->addTaskAndDontIncrementReference(
                    new CharProxyBeforeWholePhysicsUpdateTriggerSeenTask(*it, &DeferredCommandsA), 1);
            }
        }
    }

    if (pStream->m_end < pStream->m_capacityMinus16) {
        hkMonitorStream::TimerCommand* pCommand = reinterpret_cast<hkMonitorStream::TimerCommand*>(pStream->m_end);
        pCommand->m_commandAndMonitor = str_Et;
        pCommand->m_time0 = static_cast<hkUint32>(__rdtsc());
        pStream->m_end = reinterpret_cast<char*>(pCommand + 1);
    }
}
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141dd2d40  bscore/BSTScatterTable.h:527
struct ScatterEntry {
    uint64_t key;
    uint32_t value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const uint32_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_bhkCharProxyController(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x141dd2d40
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_bhkCharProxyController(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
