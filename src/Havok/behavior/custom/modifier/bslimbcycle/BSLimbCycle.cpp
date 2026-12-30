// Functions of Havok/behavior/custom/modifier/bslimbcycle/BSLimbCycle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "types/hkbEventPayload.h"
#include "types/hkbEventQueue.h"
#include "types/hkbSharedEventQueue.h"
#include "types/hkbGeneratorOutputListener.h"
#include "types/hkbNodeInfo.h"

// @f4 0x141f68de0  Havok/behavior/custom/modifier/bslimbcycle/BSLimbCycle.cpp:27
namespace ns_BSLimbCycleModifier_ctor {
// src: RTTI (BSLimbCycleModifier : hkbModifier : hkbNode) and Havok's class shape. Constructor: the node part for
// node type 0x7f, modifier enabled, then an empty pointer, three empty events (id -1), an empty array
// and a cleared flag word.

class hkbNode;
void hkbNode_ctor_hkbNodeType(hkbNode* node, int nodeType) throw();   // hkbNode(hkbNodeType)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(int nodeType) { hkbNode_ctor_hkbNodeType(this, nodeType); }
    virtual ~hkbNode();

    char unk08[0x50 - 0x08];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(int nodeType) : hkbNode(nodeType) { m_enable = true; }

    bool m_enable;   // 50
};


// src: Havok (hkbEventProperty)
struct hkbEventProperty
{
    hkbEventProperty() : m_id(-1), m_payload(0) {}

    int32_t m_id;        // 00
    hkbEventPayload* m_payload;     // 08
};

// src: RTTI (BSLimbCycleModifier)
class hkbBoneIndexArray;
class BSLimbCycleModifier : public hkbModifier
{
public:
    BSLimbCycleModifier();
    virtual ~BSLimbCycleModifier();

    hkbBoneIndexArray* m_limbBoneIndexA_m_pntr;                             // 58
    hkbEventProperty startEvent;    // 60
    hkbEventProperty middleEvent;   // 70
    hkbEventProperty endEvent;      // 80
    hkArray<float> cycles;         // 90
    uint16_t flags;                // a0
};

BSLimbCycleModifier::BSLimbCycleModifier() : hkbModifier(0x7f), m_limbBoneIndexA_m_pntr(0), flags(0)
{
}
}   // namespace ns_BSLimbCycleModifier_ctor

// @f4 0x141f68e60  Havok/behavior/custom/modifier/bslimbcycle/BSLimbCycle.cpp:35
namespace ns_BSLimbCycleModifier_ctor_hkFinishLoadedObjectFlag {
// src: RTTI (BSLimbCycleModifier : hkbModifier : hkbNode) and Havok's serialization shape: the
// hkFinishLoadedObjectFlag constructor. Rebuilds the node part (hkbNode_ctor_hkFinishLoadedObjectFlag), resets the runtime array (+0x90)
// and flag word (+0xa0), and when the object is being finished, sets the node type 0x7f (+0x43).


class hkbNode;
void hkbNode_ctor_hkFinishLoadedObjectFlag(hkbNode* node, hkFinishLoadedObjectFlag flag) throw();   // hkbNode(hkFinishLoadedObjectFlag)

// src: Havok (hkbNode)
class __declspec(novtable) hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag) { hkbNode_ctor_hkFinishLoadedObjectFlag(this, flag); }
    virtual ~hkbNode();

    char unk08[0x43 - 0x08];
    uint8_t m_type;   // 43
    char unk44[0x50 - 0x44];
};

// src: Havok (hkbModifier)
class __declspec(novtable) hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    bool m_enable;   // 50
};

// src: Havok (hkArray<T>)
template <class T>
struct LocalHkArray
{
    LocalHkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (hkbEventProperty; the finish constructor leaves it as loaded)
struct hkbEventProperty
{
    hkbEventProperty(hkFinishLoadedObjectFlag flag) {}

    int32_t m_id;        // 00
    hkbEventPayload* m_payload;     // 08
};

// src: RTTI (BSLimbCycleModifier)
class hkbBoneIndexArray;
class BSLimbCycleModifier : public hkbModifier
{
public:
    BSLimbCycleModifier(hkFinishLoadedObjectFlag flag);
    virtual ~BSLimbCycleModifier();

    hkbBoneIndexArray* m_limbBoneIndexA_m_pntr;                             // 58
    hkbEventProperty startEvent;    // 60
    hkbEventProperty middleEvent;   // 70
    hkbEventProperty endEvent;      // 80
    LocalHkArray<float> cycles;          // 90
    uint16_t flags;                          // a0
};

BSLimbCycleModifier::BSLimbCycleModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag), startEvent(flag), middleEvent(flag), endEvent(flag), flags(0)
{
    if (flag.m_finishing)
        m_type = 0x7f;
}
}   // namespace ns_BSLimbCycleModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f69850  Havok/behavior/custom/modifier/bslimbcycle/BSLimbCycle.cpp:134
namespace ns_BSLimbCycleModifier_handleEvent {
// src: modding community (hkbEvent: the event id first)
struct hkbEvent {
    int32_t id;
};

// src: modding community (hkbEventProperty: an event id and its payload, 16 bytes)
struct hkbEventProperty {
    int32_t id;
    int32_t unk04;
    hkbEventPayload* payload;
};

// src: reasoned layout. The behavior context field the handlers flag.
class hkbCharacter;
class hkbBehaviorGraph;
class hkbSyncVariableSetup;
struct hkbContext {
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
    hkbBehaviorGraph* m_behavior;
    void* m_nodeToIndexMap;
    hkbEventQueue* m_eventQueue;
    hkbSharedEventQueue* m_sharedEventQueue;
    hkbGeneratorOutputListener* m_generatorOutputListener;
    hkbSyncVariableSetup* m_syncVariableSetup;
    uint8_t flags;  // 40
};

// src: reasoned layout. The limb list the modifier cycles through.
struct hkbBoneIndexArray {
    void* unk00;
    void* unk08;
    void* m_variableBindingSet;
    void* m_cachedBindables_m_data;
    void* unk20;
    void* unk28;
    void* m_boneIndices_m_data;
    int32_t m_boneIndices_m_size;  // 38
};

extern uint8_t hkbContextConstants_cEventChangedNodeStateFlagC;  // the flag a handled event sets in the context

// src: RTTI (.?AVBSLimbCycleModifier@@); fields from this function
class hkbVariableBindingSet;
class BSLimbCycleModifier {
public:
    virtual ~BSLimbCycleModifier();

    void* unk08;
    hkbVariableBindingSet* m_variableBindingSet_m_pntr;
    void* m_cachedBindables_m_data;
    void* unk20;
    void* unk28;
    void* m_userData;
    void* m_name_m_stringAndFlag;
    void* unk40;
    hkbNodeInfo* m_nodeInfo;
    void* unk50;
    hkbBoneIndexArray* limbs;                    // 58
    hkbEventProperty previousEvent;     // 60
    hkbEventProperty nextEvent;         // 70
    hkbEventProperty resetEvent;        // 80
    void* m_boneChainIndexA_m_data;
    void* unk98;
    int16_t currentLimb;                // A0
};

// src: modding community (hkbNode::handleEvent, slot 9) and RTTI. With more than one limb, the previous, next and
// reset events step the current limb back, forward (both wrapping round) or to the first one.
void handleEvent(BSLimbCycleModifier* modifier, hkbContext& arContext, const hkbEvent& aEvent)
{
    if (modifier->limbs && modifier->limbs->m_boneIndices_m_size > 1) {
        int32_t id = aEvent.id;
        if (id == modifier->previousEvent.id) {
            arContext.flags |= hkbContextConstants_cEventChangedNodeStateFlagC;
            int32_t limb = modifier->currentLimb - 1;
            if (limb < 0) {
                limb = (int16_t)modifier->limbs->m_boneIndices_m_size - 1;
            }
            modifier->currentLimb = (int16_t)limb;
        } else if (id == modifier->nextEvent.id) {
            arContext.flags |= hkbContextConstants_cEventChangedNodeStateFlagC;
            int32_t limb = modifier->currentLimb + 1;
            int32_t next = 0;
            if (limb < modifier->limbs->m_boneIndices_m_size) {
                next = limb;
            }
            modifier->currentLimb = (int16_t)next;
        } else if (id == modifier->resetEvent.id) {
            arContext.flags |= hkbContextConstants_cEventChangedNodeStateFlagC;
            modifier->currentLimb = 0;
        }
    }
}
}   // namespace ns_BSLimbCycleModifier_handleEvent

// @f4 0x141f698f0  Havok/behavior/custom/modifier/bslimbcycle/BSLimbCycle.cpp:154
namespace ns_BSLimbCycleModifier_cloneNode {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* BSLimbCycleModifier_ctor(void* mem, void* arg);


struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

// src: Havok SDK (hkMemoryRouter heap alloc + construct)
void* AllocAndConstruct(void* arg) {
    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* mem = router->m_heap->blockAlloc(0xa8);
    return mem ? BSLimbCycleModifier_ctor(mem, arg) : 0;
}
}   // namespace ns_BSLimbCycleModifier_cloneNode

// @f4 0x141f69c90  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkArray_short_hkContainerHeapAllocator {
// The heap allocator object the engine's arrays free through.  Its first member
// is the vtable pointer and slot +0x20 is the deallocation entry.
// src: reasoned name (hkContainerHeapAllocator_s_alloc, allocator vtable used by hkArray)
struct hkAllocatorVtbl {
    uint8_t pad00[0x20];                                              // 0x00
    void (__fastcall* deallocate)(void* allocator, void* block, int32_t bytes);  // 0x20
};

struct hkAllocator {
    hkAllocatorVtbl* vtbl;  // 0x00
};

extern hkAllocator hkContainerHeapAllocator_s_alloc;

// An hkArray of 16-bit elements, as much of it as the release path reads.
// src: reasoned name (hkArrayBase layout)
struct hkArray16 {
    void* data;                 // 0x00
    int32_t size;               // 0x08
    int32_t capacityAndFlags;   // 0x0C
};

// Releases the heap block of one inner array and resets it.
// src: reasoned name (hkArray release)
static inline void hkArray16_release(hkArray16* array)
{
    array->size = 0;
    if (array->capacityAndFlags >= 0)
        hkContainerHeapAllocator_s_alloc.vtbl->deallocate(&hkContainerHeapAllocator_s_alloc, array->data,
                                       (array->capacityAndFlags & 0x3FFFFFFF) * 2);
    array->data = 0;
    array->capacityAndFlags = 0x80000000;
}

// Releases count inner arrays, from the last one back to the first.
// src: reasoned name (hkArray<hkArray<short>> element cleanup)
void hkArrayArray_destroyElements(hkArray16* t, int32_t n)
{
    for (int32_t i = n - 1; i >= 0; --i)
        hkArray16_release(&t[i]);
}
}   // namespace ns_hkArrayUtil_destruct_hkArray_short_hkContainerHeapAllocator

// @f4 0x141f69d50  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hkQsTransformf_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}


// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hkQsTransformf>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkQsTransformf>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_hkQsTransformf_ctor

// @f4 0x141f69e60  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_short_hkContainerHeapAllocator {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkShortArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(uint16_t));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    uint16_t* m_data;                   // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
};

struct ArrayHolder
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArray_dtor_short();

    hkShortArray* m_data;     // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
};

void ArrayHolder::hkArray_dtor_short()
{
    hkShortArray* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i]._clearAndDeallocate();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkShortArray));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_dtor_short_hkContainerHeapAllocator

// @f4 0x141f69f30  Havok/common/base/container/localarray/hklocalarray.h:54
namespace ns_hkLocalArray_hkQsTransformf_dtor {
struct hkQsTransformf
{
    float coefficients[12];
};

struct ScratchSlab;

struct hkLifoAllocator
{
    void** dispatch;
    ScratchSlab* m_impl;
    int32_t m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;
};

struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator();
    virtual void* BlockAllocate(int32_t bytes);
    virtual void BlockFree(void* memory, int32_t bytes);
    virtual void* BufferAllocate(int32_t& bytes);
    virtual void BufferFree(void* memory, int32_t bytes);
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
void hkLifoAllocator_slowBlockFree(hkLifoAllocator* allocator, char* memory, int32_t bytes);

struct SolverBuffer
{
    hkQsTransformf* blocks;
    int32_t count;
    int32_t capacityAndFlags;
    hkQsTransformf* scratchBlocks;
    int32_t scratchCount;

    void hkLocalArray_hkQsTransformf_dtor();
};

void SolverBuffer::hkLocalArray_hkQsTransformf_dtor()
{
    hkQsTransformf* scratch = scratchBlocks;
    if (scratch == blocks)
        count = 0;

    const int32_t bytes = (scratchCount * static_cast<int32_t>(sizeof(hkQsTransformf)) + 127) & ~127;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t alignedBytes = (bytes + 15) & ~15;
    char* memory = reinterpret_cast<char*>(scratch);
    if (bytes <= allocator->m_slabSize && memory + alignedBytes == allocator->m_cur && allocator->m_firstNonLifoEnd != memory)
        allocator->m_cur = memory;
    else
        hkLifoAllocator_slowBlockFree(allocator, memory, alignedBytes);

    const int32_t capacity = capacityAndFlags;
    count = 0;
    if (capacity >= 0)
    {
        hkMemoryAllocator* heap = &hkContainerHeapAllocator_s_alloc;
        heap->BufferFree(blocks, (capacity & 0x3fffffff) * sizeof(hkQsTransformf));
    }
    blocks = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkLocalArray_hkQsTransformf_dtor

// @f4 0x141f69ff0
namespace ns_BSLimbCycleModifier_dtor {
// src: checked FO4 packed ownership release reference; target reverse inner-array destruction, four member refs and base binding recovered independently.
struct hkMemoryAllocator{virtual void slot0();virtual void blockAlloc();virtual void blockFree();virtual void bufAlloc();virtual void Free(void*,unsigned);};extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkReferencedObject{virtual void slot0();virtual void slot1();virtual void getClassType();virtual void DeleteThis();union Count{long bits;struct{unsigned short references,size;}words;struct{unsigned references:16;unsigned size:16;}fields;}count;void RemoveReference(){if(count.words.size){long before,after;do{before=count.bits;Count next;next.bits=before;--next.fields.references;after=next.bits;}while(_InterlockedCompareExchange(&count.bits,after,before)!=before);if((unsigned short)after==0)DeleteThis();}}};
struct RefPtr{hkReferencedObject* value;void Reset(){if(value)value->RemoveReference();value=0;}~RefPtr(){Reset();}};
template<class T>struct Array{T* data;int count;unsigned capacity;void Clear(hkMemoryAllocator& allocator){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)allocator.Free(data,(cap&0x3fffffffu)*sizeof(T));data=0;capacity=0x80000000u;}};
struct BSLimbCycleModifier{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;RefPtr reference58;void* field60;RefPtr reference68;void* field70;RefPtr reference78;void* field80;RefPtr reference88;Array<Array<unsigned short> > arrays;void hkbNode_dtor();void BSLimbCycleModifier_dtor();};
void BSLimbCycleModifier::BSLimbCycleModifier_dtor(){Array<unsigned short>* data=arrays.data;for(int i=arrays.count-1;i>=0;--i)data[i].Clear(hkContainerHeapAllocator_s_alloc);arrays.Clear(hkContainerHeapAllocator_s_alloc);reference88.Reset();reference78.Reset();reference68.Reset();reference58.Reset();hkbNode_dtor();}
}   // namespace ns_BSLimbCycleModifier_dtor

// @f4 0x141f6a1e0  Havok/behavior/custom/modifier/bslimbcycle/BSLimbCycle.h:31
namespace ns_BSLimbCycleModifier_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSLimbCycleModifier_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSLimbCycleModifier_operator_new

// @f4 0x141f6a210  Havok/common/base/container/array/hkarray.h:74
namespace ns_hkArrayBase_short_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkArrayBase_short_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hkArrayBase_short_operator_delete

// @f4 0x141f6a250  Havok/behavior/custom/modifier/bslimbcycle/BSLimbCycle.h:31
namespace ns_BSLimbCycleModifier_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void BSLimbCycleModifier_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_BSLimbCycleModifier_operator_delete

// @f4 0x141f6a2b0
namespace ns_hkArray_short_hkContainerHeapAllocator_scalar_deleting_dtor {
extern "C" void* imp_TlsGetValue;
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" Cls* hkArray_short_hkContainerHeapAllocator_scalar_deleting_dtor(Cls* self, uint32_t flags)
{
    uint32_t r8d = self->unk0c;
    self->unk08 = 0;
    if (static_cast<int32_t>(r8d) >= 0) {
        void* rdx = self->unk00;
        void** vtbl = *reinterpret_cast<void***>(&hkContainerHeapAllocator_s_alloc);
        r8d &= 0x3fffffffU;
        r8d += r8d;
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(rdx, r8d);
    }
    self->unk00 = nullptr;
    self->unk0c = 0x80000000U;
    if (flags & 1) {
        void* tls = reinterpret_cast<void*(*)(uint32_t)>(imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
        void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
        void** vtbl = *reinterpret_cast<void***>(obj);
        reinterpret_cast<hkMemoryAllocator*>(obj)->blockFree(self, 0x10);
    }
    return self;
}
}   // namespace ns_hkArray_short_hkContainerHeapAllocator_scalar_deleting_dtor

// @f4 0x141f6a330
namespace ns_BSLimbCycleModifier_scalar_deleting_dtor {
void BSLimbCycleModifier_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI BSLimbCycleModifier; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSLimbCycleModifier(void* object, uint32_t flags) {
    BSLimbCycleModifier_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 168 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_BSLimbCycleModifier_scalar_deleting_dtor

// @f4 0x141f6a390  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkArray_short_hkContainerHeapAllocator_clearAndDeallocate {
// Havok memory allocator interface; slot 4 frees a buffer of a known size.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator (hkContainerHeapAllocator::s_alloc).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

enum
{
    CAPACITY_MASK = 0x3fffffff,
    DONT_DEALLOCATE_FLAG = 0x80000000
};

// hkArray<hkInt16>: frees its buffer to the container heap when destroyed.
struct Int16Array
{
    int16_t* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    ~Int16Array()
    {
        hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(int16_t));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

// hkArray<hkArray<hkInt16>> with an explicitly supplied allocator.
struct Int16ArrayArray
{
    Int16Array* m_data;
    int m_size;              // 0x08
    int m_capacityAndFlags;  // 0x0c

    void hkArrayBase_hkArray_short_hkContainerHeapAllocator_clearAndDeallocate(hkMemoryAllocator& allocator);
};

// Destroys every element (last first), then returns the buffer to allocator unless it is not owned.
void Int16ArrayArray::hkArrayBase_hkArray_short_hkContainerHeapAllocator_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    Int16Array* items = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        items[i].~Int16Array();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(Int16Array));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkArray_short_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141f6a460  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkArray_short_hkContainerHeapAllocator_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkArray_short_hkContainerHeapAllocator_reserve(hkArray16* self, int32_t* res, void* alloc, int n) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (n < cap2) ? cap2 : n, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkArray_short_hkContainerHeapAllocator_reserve

// @f4 0x141f6a4b0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkArray_short_hkContainerHeapAllocator_setSize {


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x141f6a4b0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

template void hkArrayBase<hkArray<short, hkContainerHeapAllocator> >::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkArray_short_hkContainerHeapAllocator_setSize

// @f4 0x141f6a5b0  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hkArray_short_hkContainerHeapAllocator_clear {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkShortArray
{
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(uint16_t));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    uint16_t* m_data;                   // 0x00
    int m_size;                         // 0x08
    int m_capacityAndFlags;             // 0x0c
};

struct ArrayHolder
{
    hkShortArray* m_data;     // 0x00
    int m_size;                         // 0x08

    void hkArrayBase_hkArray_short_hkContainerHeapAllocator_clear();
};

void ArrayHolder::hkArrayBase_hkArray_short_hkContainerHeapAllocator_clear()
{
    hkShortArray* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i]._clearAndDeallocate();
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkArray_short_hkContainerHeapAllocator_clear

// @f4 0x141f6a650  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_short_hkContainerHeapAllocator {
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void Free(void* p, int numBytes);
};


extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};


// src: PC_PDB_2019 0x141f6a650
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x141f6a650
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<hkArray<short, hkContainerHeapAllocator>, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_short_hkContainerHeapAllocator
