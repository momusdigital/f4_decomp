// Functions of shared/tesforms/world/BGSLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSMusicType.h"
#include "types/BGSEncounterZone.h"

// @f4 0x14037d8e0  shared/tesforms/world/BGSLocation.cpp:170
namespace ns_BGSLocation_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) uint32_t etMemContextS;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    void Free()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();
    void* pData;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent() {}
};

class __declspec(novtable) TESFullName : public BaseFormComponent
{
public:
    virtual ~TESFullName() {}
    BSFixedStringCS sFullName;
};




template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
        {
            long lCount = pObject->DecRefCount();
            CheckDelete(pObject, lCount);
        }
    }

    static void CheckDelete(T* apObject, const long& alCount)
    {
        if (alCount == 0)
            delete apObject;
    }

    T* m_pObject;
};

class QueuedPromoteLocationReferencesTask
{
public:
    virtual ~QueuedPromoteLocationReferencesTask();
    long DecRefCount() { return _InterlockedDecrement(&m_uiRefCount); }

    char pad08[0x28];
    volatile long m_uiRefCount;
};

template <class Key>
class BSTSet;

void BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(BSTSet<unsigned int>* apSet);

template <class Key>
class BSTSet
{
public:
    ~BSTSet() { BSTScatterTableBase_dtor_uint_BSTSetKeyValuePolicy(this); }
    char pad00[0x30];
};

class TESFaction;
class BGSLocation : public TESForm, public TESFullName, public BGSKeywordForm
{
public:
    virtual ~BGSLocation();

    struct SpecialRefData { char pad[0xc]; };
    struct UniqueNPCData { char pad[0x18]; };
    struct KEYWORD_DATA { char pad[0x10]; };

    struct OverrideData
    {
        BSTArray<unsigned int> AddedDataA;
        char pad18[8];
        BSTSet<unsigned int> RemovedSet;

        void operator delete(void* apMemory)
        {
            MemoryManager::GetSingleton().Deallocate(apMemory, false);
        }
    };

    BGSLocation* pParentLoc;                        // 50
    TESFaction* pUnreportedCrimeFaction;                  // 58
    BGSMusicType* pMusicType;                               // 60
    BGSEncounterZone* pZone;                                    // 68
    unsigned int hWorldLocMarker;                   // 70
    float fWorldLocRadius;                          // 74
    float fActorFadeMult;                           // 78
    unsigned int hHorseLocMarker;                   // 7c
    BSTArray<SpecialRefData> SpecialRefsA;          // 80
    BSTArray<UniqueNPCData> UniqueNPCsA;            // 98
    OverrideData* pOverrideData;                    // b0
    BSTArray<unsigned int> NewUnloadedRefsA;        // b8
    BSTArray<void*> NewSpecialRefsA;                // d0
    NiPointer<QueuedPromoteLocationReferencesTask> spPromoteRefsTask;  // e8
    BSTArray<unsigned int> PromotedRefsArray;       // f0
    volatile int iLoadedCount;                      // 108
    unsigned int uiFileOffset;                      // 10c
    BSTArray<KEYWORD_DATA> KeywordDataA;            // 110
    unsigned int LocLoadedLock[2];                  // 128
    unsigned int uiLastChecked;                     // 130
    bool bCleared;                                  // 134
    bool bEverCleared;                              // 135
    unsigned int kLocker[2];                        // 138
};

// src: PC_PDB_2019 0x14037d8e0
BGSLocation::~BGSLocation()
{
    MemoryContextScope kScope(0x68);
    TESForm::ClearData();
    SpecialRefsA.Free();
    UniqueNPCsA.Free();
    delete pOverrideData;
}
}   // namespace ns_BGSLocation_dtor

// @f4 0x140387ae0  shared/tesforms/world/BGSLocation.cpp:1029
namespace ns_QueuedPromoteLocationReferencesTask_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW
};

class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abStart);
    virtual ~IOTask();

    char taskState[0x38];
};

class BGSLocation;

class TESForm;
class QueuedPromoteReferencesTask : public IOTask
{
public:
    QueuedPromoteReferencesTask() : IOTask(IO_TASK_PRIORITY_MID, true) {}
    virtual ~QueuedPromoteReferencesTask();

    BSTArray<TESObjectREFR*> PromotedRefsA;
    BSTArray<TESObjectREFR*> PendingRefsA;
    void* pOwner;
};

class QueuedPromoteLocationReferencesTask : public QueuedPromoteReferencesTask
{
public:
    QueuedPromoteLocationReferencesTask(BGSLocation* apLocation);
    virtual ~QueuedPromoteLocationReferencesTask();

    BGSLocation* pLocation;
};

// src: PC_PDB_2019 0x140387ae0
QueuedPromoteLocationReferencesTask::QueuedPromoteLocationReferencesTask(BGSLocation* apLocation)
{
    pOwner = apLocation;
    pLocation = apLocation;
}
}   // namespace ns_QueuedPromoteLocationReferencesTask_ctor
