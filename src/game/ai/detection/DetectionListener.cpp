// Functions of game/ai/detection/DetectionListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include <new>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140f5f710  game/ai/detection/DetectionListener.cpp:28
struct Object
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void Refresh(); // slot 5

    void DetectionCollector_Start();

    uint8_t  unk08[0x18];
    uint32_t current; // 0x20
    uint32_t unk24;
    uint32_t target;  // 0x28
    uint32_t flags;   // 0x2c
};

void Object::DetectionCollector_Start()
{
    uint32_t f;
    if (current == target || (f = flags, ((uint8_t)(f >> 2) & 1) && ((uint8_t)(f >> 3) & 1)))
    {
        flags |= 2;
        Refresh();
    }
    flags |= 1;
}

// @f4 0x140f5f7b0  game/ai/detection/DetectionListener.cpp:54
namespace ns_DetectionCollector_DetectionUpdated {
// src: PC_PDB_2019 0x140f5f7b0

// Which detection priority the collector reports.
enum DETECTION_PRIORITY
{
    DEPRIORITY_NONE = 0,
    DEPRIORITY_LOW = 1,
    DEPRIORITY_HIGH = 2
};

class ActorKnowledge;
class DetectionState;

// The per-target detection state.  Only the two values this function reads are modelled.
class DetectionState
{
public:
    virtual void Unmodelled();
    void* m_pData;              // 0x08
    void* m_pData2;             // 0x10
    uint8_t m_unk18[0x34];      // 0x18
    uint16_t usDetectionValue;  // 0x4C
    uint16_t usPendingValue;    // 0x4E
};



// What one actor knows about another one.
class ActorKnowledge : public NiRefObject
{
public:
    uint8_t m_unk10[0x18];              // 0x10
    NiPointer<DetectionState> spDetectionState;  // 0x28
};

// The array of knowledge this collector holds.  The engine's BSTArray keeps the allocator first.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t Add(U* pObject)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != (uint32_t)-1)
        {
            T* pItem = (T*)data + index;
            if (pItem)
                new (pItem) T(pObject);
        }
        return index;
    }
};

typedef BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> ActorKnowledgeNiPtrArray;

// A listener of detection updates.
class DetectionListener
{
public:
    virtual ~DetectionListener();
    virtual void DeleteThis();
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge* apKnowledge) = 0;
    virtual void MarkDetected(void* apTarget);
    virtual void ClearDetected(void* apTarget);

    uint32_t m_uiRefCount;      // 0x08
    uint32_t m_uiUnk0C;         // 0x0C
};

// Collects what one observer knows about every actor it looks at.
class DetectionCollector : public DetectionListener
{
public:
    virtual void DetectionFinished() = 0;

protected:
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge* apKnowledge);

    ActorKnowledgeNiPtrArray KnowledgeArray;    // 0x10
    uint32_t uiCount;                           // 0x28
    uint32_t uiFlags;                           // 0x2C
};

DETECTION_PRIORITY DetectionCollector::DetectionUpdated(ActorKnowledge* apKnowledge)
{
    bool bSkip = (uiFlags >> 1) & 1;
    if (bSkip)
        return DEPRIORITY_NONE;

    KnowledgeArray.Add(apKnowledge);

    short sValue = (short)apKnowledge->spDetectionState->usDetectionValue;
    short sPending = (short)apKnowledge->spDetectionState->usPendingValue;
    if (sValue > sPending)
        sPending = sValue;
    if (sPending > 0)
        uiFlags |= 4;

    bool bUpdated = (uiFlags & 1) != 0;
    if (!bUpdated)
        return DEPRIORITY_NONE;

    if (KnowledgeArray.size != uiCount)
    {
        bool bAdd = (uiFlags >> 2) & 1;
        bool bCount = (uiFlags >> 3) & 1;
        if (!bAdd)
            return DEPRIORITY_NONE;
        if (!bCount)
            return DEPRIORITY_NONE;
    }

    uiFlags |= 2;
    DetectionFinished();

    return DEPRIORITY_NONE;
}
}   // namespace ns_DetectionCollector_DetectionUpdated

// @f4 0x140f5f880  game/ai/detection/DetectionListener.cpp:74
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
};
void DetectionCollector_DetectionListenerAdded(UnknownRecord* record)
{
    ++record->unk28;
}

// @f4 0x140f5f890
namespace ns_DetectionCollector_scalar_deleting_dtor {
extern "C" void BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DetectionCollector_vftable;
extern "C" void* NiRefObject_vftable;
extern "C" volatile long NiRefObject_ms_uiObjects;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct DetectionCollector {
    void* vtable;
    uint64_t unk08;
    uint64_t KnowledgeArray_pBuffer;
};

extern "C" DetectionCollector* DetectionCollector_scalar_deleting_dtor(DetectionCollector* self, int flags)
{
    self->vtable = &DetectionCollector_vftable;
    BSTArray_NiPointer_ActorKnowledge_BSTArrayHeapAllocator_dtor(&self->KnowledgeArray_pBuffer);
    self->vtable = &NiRefObject_vftable;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_DetectionCollector_scalar_deleting_dtor

// @f4 0x142ab2890  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectionListener();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectionListener() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectionListener);
}

// @f4 0x142be6d40
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectionListener {
extern "C" long _InterlockedDecrement(long volatile * Addend);

// BSHandleRefObject // src: PDB 1.10.155
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount;
};

extern unsigned char BSTSingletonSDMBase_pinstanceS_Pathing[];

// dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries' // src: PDB 1.10.155
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectionListener()
{
    int count = 0x1FFFFF;
    unsigned char* entry = BSTSingletonSDMBase_pinstanceS_Pathing;
    do
    {
        entry -= 0x10;
        BSHandleRefObject* obj = *(BSHandleRefObject**)entry;
        if (obj != nullptr)
        {
            if ((_InterlockedDecrement(&obj->refCount) & 0x3FF) == 0)
            {
                obj->DeleteThis();
            }
        }
    } while (--count >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_DetectionListener
