// Functions of shared/extradata/ExtraDataObjects in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "NiRefObject.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <new>
#include "BSSimpleList.h"
#include <string.h>
#include "MemoryManager.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <stddef.h>
#include "NiPoint3.h"
#include <atomic>
#include <pshpack1.h>
#include <poppack.h>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "ENUM_FORM_ID.h"
#include "BSFixedString.h"
#include <ctype.h>
#include "NiObject.h"
#include <cstdint>
#include "shared/ArrayEqualFunctor.h"
#include "shared/BGSSaveLoadBuffer.h"
#include "shared/BucketNode.h"
#include "shared/Collector.h"
#include "shared/CountedList.h"
#include "shared/EntryNode.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HashMapCtl.h"
#include "shared/InstancePool.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/PolymorphicObject.h"
#include "shared/PoolState.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/ScatterTableEntry.h"
#include "shared/SortList.h"
#include "shared/SortedRange.h"
#include "shared/SubgraphIdentifier.h"
#include "shared/ValueBuffer.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/SubgraphHandle.h"
#include "shared/BGSChangeFlags.h"
#include "shared/HashEntry.h"
#include "NiAVObject.h"
#include "shared/Form.h"
#include "shared/ArrayQuickSortFunctor.h"
#include "hknpCollisionTypes.h"
#include "fields/TESForm.h"
#include "fields/ExtraFurnitureEntryData.h"
#include "fields/ExtraInstanceData.h"
#include "fields/ExtraOcclusionShape.h"
#include "fields/ExtraPortal.h"
#include "types/BGSKeyword.h"
#include "types/BGSSoundOutput.h"
#include "types/ScrapHeap.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "shared/BSStringT.h"
#include "types/TESObjectCELL.h"
#include "types/TESRace.h"
#include "types/BSAnimationGraphManager.h"
#include "types/BGSNumericIDIndex.h"
#include "types/BGSSaveLoadFormInfo.h"
#include "types/BGSSaveLoadFormHeader.h"
#include "types/NiNode.h"
#include "types/BSMagicShaderParticles.h"
#include "types/bhkNPCollisionObject.h"
#include "types/MarkerUsedData.h"
#include "types/BGSLocationRefType.h"
#include "types/TBO_InstanceData.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/ExtraRoomRefData.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/DismemberedLimb.h"
#include "types/TESFaction.h"
#include "shared/FACTION_RANK.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "shared/IOTask.h"

// @f4 0x1400b9d40  shared/extradata/ExtraDataObjects.cpp:2042
namespace ns_ExtraLocationRefType_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator); // constructor
void BSTArrayBase_ctor(BSTArrayBase* base);               // constructor
// Allocates room for the first items.
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// src: RTTI
class BSExtraData
{
public:
    BSExtraData() : next(NULL), usFlags(0) {}
    virtual ~BSExtraData() {}

    BSExtraData* next;  // 0x08
    uint16_t     usFlags; // 0x10
    uint8_t      type;  // 0x12
};

struct RefArray
{
    // Constructs the array with room for the given number of items.
    void Construct(uint32_t count)
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, count, 8);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

// src: RTTI
class ExtraLocationRefType : public BSExtraData
{
public:
    ExtraLocationRefType() { type = 0x8B; }
    virtual ~ExtraLocationRefType() {}
    ExtraLocationRefType* ExtraLocationRefType_ctor();

    RefArray refTypes; // 0x18
};

// Constructor: an empty list with room for one item.
ExtraLocationRefType* ExtraLocationRefType::ExtraLocationRefType_ctor()
{
    this->ExtraLocationRefType::ExtraLocationRefType();
    refTypes.Construct(1);
    return this;
}
}   // namespace ns_ExtraLocationRefType_ctor

// @f4 0x1400ba5c0  shared/extradata/ExtraDataObjects.cpp:7194
namespace ns_ExtraPowerLinks_Load {
// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF) {
            T* pSlot = static_cast<T*>(this->data) + uiIndex;
            if (pSlot)
                new (pSlot) T(aItem);
        }
        return uiIndex;
    }
};

enum CHUNK_ID {
    CHUNK_XPLK = 0x4B4C5058 // 'XPLK'
};

class BSFile;
class TESBitArrayFile;

// Only the fields up to the chunk size are modelled.  src: PC_PDB_2019
class TESFile {
public:
    CHUNK_ID GetTESChunk();
    bool GetChunkData(void* apBuffer, uint32_t auiSize);

    uint32_t m_lastError;
    TESFile* pThreadSafeParent;
    uint64_t uiUnknown10; // the file map: meaning of its parts unknown here
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    void* spPageCache;
    BSFile* m_pLockedFile;
    BSFile* m_pFile;
    TESBitArrayFile* pFormUserDataBitArray;
    TESBitArrayFile* pFormVersionBitArray;
    TESBitArrayFile* pFormIDBitArray;
    char m_Filename[260]; // fixed-size path buffers in the real class
    char m_Path[260];
    char* m_pBuffer;
    uint32_t m_uiBufferAllocSize;
    uint32_t m_firstCellOffset;
    uint32_t m_currCellOffset;
    TESObjectCELL* m_pCurrCell;
    uint32_t m_currRefOffset;
    // m_currentform (FORM, 24 bytes): parts unknown
    uint32_t uiUnknown29C;
    uint32_t uiUnknown2A0;
    uint32_t uiUnknown2A4;
    uint32_t uiUnknown2A8;
    uint32_t uiUnknown2AC;
    uint32_t uiUnknown2B0;
    CHUNK_ID m_currentchunkID;
    uint32_t m_actualChunkSize;
};


class ExtraPowerLinks : public BSExtraData {
public:
    struct Element {
        Element() : uiUnknown0(0), uiUnknown4(0) {}
        Element(const Element& aRhs) : uiUnknown0(aRhs.uiUnknown0), uiUnknown4(aRhs.uiUnknown4) {}
        uint32_t uiUnknown0; // meaning unknown
        uint32_t uiUnknown4; // meaning unknown
    };

    void Load(TESFile* apFile);

    BSTArray<Element, BSTArrayHeapAllocator> PowerLinksA;
};

// src: PC_PDB_2019 0x1400ba5c0
void ExtraPowerLinks::Load(TESFile* apFile)
{
    if (apFile->GetTESChunk() == CHUNK_XPLK) {
        Element element;
        if (apFile->m_actualChunkSize != 8)
            apFile->GetChunkData(&element, 4);
        else
            apFile->GetChunkData(&element, 8);
        PowerLinksA.Add(element);
    }
}
}   // namespace ns_ExtraPowerLinks_Load

// @f4 0x1400be150  shared/extradata/ExtraDataObjects.cpp:692
namespace ns_ExtraGuardedRefData_dtor {
extern void BSTArrayBase_dtor(BSTArrayBase* base) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

struct GuardedRefArray {
    ~GuardedRefArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint64_t type;
};

// src: RTTI
class ExtraGuardedRefData : public BSExtraData {
public:
    virtual ~ExtraGuardedRefData() throw();

    GuardedRefArray guardedRefs;
};

// src: RTTI (ExtraGuardedRefData destructor)
ExtraGuardedRefData::~ExtraGuardedRefData() throw()
{
}
}   // namespace ns_ExtraGuardedRefData_dtor

// @f4 0x1400c4440  shared/extradata/ExtraDataObjects.cpp:5469
namespace ns_ExtraScriptedAnimDependence_dtor {
extern void BSTArrayBase_dtor(BSTArrayBase* base) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

struct ScriptedAnimDependenceArray {
    ~ScriptedAnimDependenceArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: RTTI
class BSExtraData {
public: // members
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint64_t type;
};

// src: RTTI
class ExtraScriptedAnimDependence : public BSExtraData {
public: // members
    virtual ~ExtraScriptedAnimDependence() throw();

    ScriptedAnimDependenceArray dependences;
};

// src: RTTI (ExtraScriptedAnimDependence destructor)
ExtraScriptedAnimDependence::~ExtraScriptedAnimDependence() throw()
{
}
}   // namespace ns_ExtraScriptedAnimDependence_dtor

// @f4 0x1400c83c0  shared/extradata/ExtraDataObjects.cpp:6971
namespace ns_ExtraAnimGraphPreload_ctor {
struct ExtraAnimGraphPreload;
struct Object2;
struct Object3;
struct Object4;

struct ExtraAnimGraphPreload
{
    void* m0;
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
    uint8_t pad13[0x5];
    void* m18;
    uint8_t pad20[0x10];
    unsigned char m30;
    uint8_t pad31[0x17];
    void* DefaultIdleManagerRootsA_pHead;
    void* DefaultIdleManagerRootsA_ppTail;
    void* DefaultIdleManagerRootsA_pCurr;
    void* DefaultIdleManagerRootsA_pAvail;
    void* DefaultIdleManagerRootsA_pCurrAddPos;
    void* DefaultIdleManagerRootsA_pCurrHeadPos;
    int DefaultIdleManagerRootsA_Size;
    uint8_t pad7c[0x4];
    void* WeaponIdleManagerRootsA_pHead;
    void* WeaponIdleManagerRootsA_ppTail;
    void* WeaponIdleManagerRootsA_pCurr;
    void* WeaponIdleManagerRootsA_pAvail;
    void* WeaponIdleManagerRootsA_pCurrAddPos;
    void* WeaponIdleManagerRootsA_pCurrHeadPos;
    int WeaponIdleManagerRootsA_Size;
    uint8_t padb4[0x4];
    void* FurnitureIdleManagerRootsA_pHead;
    void* FurnitureIdleManagerRootsA_ppTail;
    void* FurnitureIdleManagerRootsA_pCurr;
    void* FurnitureIdleManagerRootsA_pAvail;
    void* FurnitureIdleManagerRootsA_pCurrAddPos;
    void* FurnitureIdleManagerRootsA_pCurrHeadPos;
    int FurnitureIdleManagerRootsA_Size;
    uint8_t padec[0x4];
    unsigned int mf0;
    uint8_t padf4[0x14];
    unsigned char m108;
    uint8_t pad109[0x7];
    unsigned int m110;
    uint8_t pad114[0x14];
    unsigned char m128;
    uint8_t pad129[0x7];
    unsigned int m130;
    uint8_t pad134[0x14];
    unsigned char m148;
    uint8_t pad149[0x7];
    int hFurniture_iBits;
    unsigned short m154;
    unsigned char bUse;
    uint8_t pad157[0x1];
    void* pRace;
    int hActor_iBits;
    unsigned char bTaskCompleted;
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
};

struct Object3
{
    int m0;
};

struct Object4
{
    unsigned int m0;
};

struct Arena
{
    void* head;
    void* self;
    void* a;
    void* b;
    void* c;
    void* d;
    int e;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSExtraData_vftable;
extern unsigned char ExtraAnimGraphPreload_vftable_BSExtraData;
extern unsigned char ExtraAnimGraphPreload_vftable_SimpleAnimationGraphManagerHolder;
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable;
void* SimpleAnimationGraphManagerHolder_ctor(void*, void*);
void* BSTArrayBase_ctor(void*);
unsigned char BSTArrayBase_InitialReserve(Object3*, void*, int, int);
void* BSTArrayHeapAllocator_ctor(void*);

void* ExtraAnimGraphPreload_ctor(ExtraAnimGraphPreload* apThis, TESRace* apRace)
{
    StackObj20 tmp;
    apThis->cEtype = 0xce;
    apThis->m0 = &BSExtraData_vftable;
    apThis->pNext = 0;
    apThis->usFlags = 0;
    SimpleAnimationGraphManagerHolder_ctor(&apThis->m18, apRace);
    apThis->m0 = &ExtraAnimGraphPreload_vftable_BSExtraData;
    apThis->m18 = &ExtraAnimGraphPreload_vftable_SimpleAnimationGraphManagerHolder;
    BSTArrayHeapAllocator_ctor(&apThis->m30);
    Object2* sub = (Object2*)&apThis->m30;
    BSTArrayBase_ctor(&sub->m10);
    tmp.m0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    Object3* sub2 = (Object3*)&sub->m10;
    sub2->m0 = 0;
    tmp.m8 = sub;
    unsigned char result4 = BSTArrayBase_InitialReserve(sub2, &tmp, 0 + 7, 0 + 0x20);
    tmp.m0 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (result4 != 0)
    {
        void* value7 = sub->m0;
        Object4* cur = (Object4*)value7;
        unsigned __int64 cur2 = (unsigned int)(0 + 7);
        do
        {
            if (cur != 0)
            {
                cur->m0 = 0x80000000;
                BSTArrayBase_ctor((uint8_t*)cur + 0x18);
            }
            cur = (Object4*)((uint8_t*)cur + 0x20);
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
        sub2->m0 = 7;
    }
    Arena* arena = (Arena*)&apThis->DefaultIdleManagerRootsA_pHead;
    arena->head = 0;
    arena->self = &arena->head;
    arena->a = 0;
    arena->b = 0;
    arena->c = 0;
    arena->d = 0;
    arena->e = 0;
    Arena* arena2 = (Arena*)&apThis->WeaponIdleManagerRootsA_pHead;
    arena2->head = 0;
    arena2->self = &arena2->head;
    arena2->a = 0;
    arena2->b = 0;
    arena2->c = 0;
    arena2->d = 0;
    arena2->e = 0;
    Arena* arena3 = (Arena*)&apThis->FurnitureIdleManagerRootsA_pHead;
    arena3->head = 0;
    arena3->self = &arena3->head;
    arena3->a = 0;
    arena3->b = 0;
    arena3->c = 0;
    arena3->d = 0;
    arena3->e = 0;
    apThis->mf0 = 0x80000000;
    BSTArrayBase_ctor(&apThis->m108);
    apThis->m110 = 0x80000000;
    BSTArrayBase_ctor(&apThis->m128);
    apThis->m130 = 0x80000000;
    BSTArrayBase_ctor(&apThis->m148);
    (&apThis->hFurniture_iBits)[0] = 0;
    apThis->pRace = apRace;
    apThis->m154 = 0;
    apThis->bUse = 0;
    apThis->hActor_iBits = 0;
    (&apThis->bTaskCompleted)[0] = 0;
    return apThis;
}
}   // namespace ns_ExtraAnimGraphPreload_ctor

// @f4 0x1400c8590  shared/extradata/ExtraDataObjects.cpp:6976
namespace ns_ExtraAnimGraphPreload_dtor {
extern const unsigned char BSExtraData_vftable[];
extern const unsigned char ExtraAnimGraphPreload_vftable_BSExtraData[];
extern const unsigned char ExtraAnimGraphPreload_vftable_SimpleAnimationGraphManagerHolder[];

struct SimpleAnimationGraphManagerHolder;

extern "C" void ExtraAnimGraphPreload_ReleaseInitialSubgraphs(void* preload);
extern "C" void ExtraAnimGraphPreload_ReleaseFurnitureSubgraph(void* preload);
extern "C" void BSTArray_BSTSmallArray_SubgraphHandle_2_BSTArrayHeapAllocator_dtor(void* array);
extern "C" void BSTObjectArena_dtor_BSFixedString_bool_SubgraphIdentifier_BSTObjectArenaHeapAlloc(void* arena);
extern "C" void SimpleAnimationGraphManagerHolder_dtor(SimpleAnimationGraphManagerHolder* holder);
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);

struct BSExtraDataVtbl;

// Shared extra-data record header.  src: PDB 1.10.155
struct BSExtraData
{
    BSExtraDataVtbl* __vftable;   // 00
    BSExtraData* pNext;           // 08
    unsigned __int16 usFlags;     // 10
    unsigned __int8 cEtype;       // 12
};

// Interface subobject of the animation graph holder.  src: PDB 1.10.155
struct IAnimationGraphManagerHolderVtbl;


// Holds the animation graph manager of an object.  src: PDB 1.10.155
class SimpleAnimationGraphManagerLoadingTask;
struct SimpleAnimationGraphManagerHolder
{
    IAnimationGraphManagerHolderVtbl* __vftable;  // 00
    BSAnimationGraphManager* spAnimationGraphManager;                // 08
    SimpleAnimationGraphManagerLoadingTask* spLoadingTask;                          // 10
};

// BSTSmallArray<SubgraphIdentifier, 2>: two subgraph ids stored inline before the array spills to the heap.
struct SubgraphIdArray
{
    unsigned int uiAllocSize : 31;             // 00
    unsigned int uiUsingInternalBuffer : 1;    // 00:31
    union
    {
        void* pExternal;                       // 08
        SubgraphIdentifier Internal[2];
    } Buffer;
    BSTArrayBase base;                         // 18
};

// BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>.  src: PDB 1.10.155
struct SubGraphHandleArray
{
    void* pData;                // 00
    unsigned int uiCapacity;    // 08
    unsigned int uiPad;         // 0C
    BSTArrayBase base;          // 10
};

// Page list of one object arena.  src: PDB 1.10.155
struct BSTObjectArena
{
    struct Page* pHead;        // 00
    struct Page** ppTail;      // 08
    struct Page* pCurr;        // 10
    struct Page* pAvail;       // 18
    char* pCurrAddPos;         // 20
    char* pCurrHeadPos;        // 28
    unsigned int Size;         // 30
};


// Preloads the animation graphs an extra-data record needs.  src: PDB 1.10.155
struct ExtraAnimGraphPreload : BSExtraData, SimpleAnimationGraphManagerHolder
{
    SubGraphHandleArray SubGraphHandleA;      // 30
    BSTObjectArena DefaultIdleManagerRootsA;  // 48
    BSTObjectArena WeaponIdleManagerRootsA;   // 80
    BSTObjectArena FurnitureIdleManagerRootsA; // B8
    SubgraphIdArray DefaultSubGraphID;        // F0
    SubgraphIdArray WeaponSubGraphID;         // 110
    SubgraphIdArray FurnitureSubGraphID;      // 130
    unsigned int hFurniture;                  // 150
    bool bInitialGraphsSet;                   // 154
    bool bFurnitureGraphSet;                  // 155
    bool bUse;                                // 156
    TESRace* pRace;                           // 158
    unsigned int hActor;                      // 160
    bool bTaskCompleted;                      // 164

    // ExtraAnimGraphPreload::~ExtraAnimGraphPreload  src: PDB 1.10.155
    void ExtraAnimGraphPreload_dtor();
};

void ExtraAnimGraphPreload::ExtraAnimGraphPreload_dtor()
{
    BSExtraData::__vftable = (BSExtraDataVtbl*)ExtraAnimGraphPreload_vftable_BSExtraData;
    SimpleAnimationGraphManagerHolder::__vftable = (IAnimationGraphManagerHolderVtbl*)ExtraAnimGraphPreload_vftable_SimpleAnimationGraphManagerHolder;

    if (!bInitialGraphsSet)
        ExtraAnimGraphPreload_ReleaseInitialSubgraphs(this);
    if (!bFurnitureGraphSet)
        ExtraAnimGraphPreload_ReleaseFurnitureSubgraph(this);

    SubgraphIdArray* pArray = &FurnitureSubGraphID;
    void* pBuffer = pArray->uiUsingInternalBuffer ? (void*)&pArray->Buffer : pArray->Buffer.pExternal;
    if (pBuffer != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(pArray);
        pArray->base.size = 0;
    }
    BSTArrayBase_dtor(&pArray->base);

    pArray = &WeaponSubGraphID;
    pBuffer = pArray->uiUsingInternalBuffer ? (void*)&pArray->Buffer : pArray->Buffer.pExternal;
    if (pBuffer != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(pArray);
        pArray->base.size = 0;
    }
    BSTArrayBase_dtor(&pArray->base);

    pArray = &DefaultSubGraphID;
    pBuffer = pArray->uiUsingInternalBuffer ? (void*)&pArray->Buffer : pArray->Buffer.pExternal;
    if (pBuffer != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(pArray);
        pArray->base.size = 0;
    }
    BSTArrayBase_dtor(&pArray->base);

    BSTObjectArena_dtor_BSFixedString_bool_SubgraphIdentifier_BSTObjectArenaHeapAlloc(&FurnitureIdleManagerRootsA);
    BSTObjectArena_dtor_BSFixedString_bool_SubgraphIdentifier_BSTObjectArenaHeapAlloc(&WeaponIdleManagerRootsA);
    BSTObjectArena_dtor_BSFixedString_bool_SubgraphIdentifier_BSTObjectArenaHeapAlloc(&DefaultIdleManagerRootsA);
    BSTArray_BSTSmallArray_SubgraphHandle_2_BSTArrayHeapAllocator_dtor(&SubGraphHandleA);
    SimpleAnimationGraphManagerHolder_dtor(this);
    BSExtraData::__vftable = (BSExtraDataVtbl*)BSExtraData_vftable;
}
}   // namespace ns_ExtraAnimGraphPreload_dtor

// @f4 0x1400c86d0  shared/extradata/ExtraDataObjects.cpp:7000
namespace ns_ExtraAnimGraphPreload_GetGraphVariableCacheSize {
extern "C" int uiAnimationVariableCacheSizeS_uValue_str;

// src: reasoned - reads a global dword
int ExtraAnimGraphPreload_GetGraphVariableCacheSize()
{
    return uiAnimationVariableCacheSizeS_uValue_str;
}
}   // namespace ns_ExtraAnimGraphPreload_GetGraphVariableCacheSize

// @f4 0x1400c8970  shared/extradata/ExtraDataObjects.cpp:7074
namespace ns_ExtraAnimGraphPreload_IsFinishedLoading {
// src: PC_PDB_2019 0x1400c8970

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_7 = 7
};


struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* p) throw()
    {
        if (p && _InterlockedDecrement(&p->m_refCount) == 0)
        {
            delete p;
        }
    }
};

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager() throw();
    long m_refCount;
};

template <class T, class RefCounter = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : m_ptr(0) {}
    ~BSTSmartPointer() throw()
    {
        RefCounter::Release(m_ptr);
    }

    T* m_ptr;
};

class SimpleAnimationGraphManagerLoadingTask;
class SimpleAnimationGraphManagerHolder
{
public:
    virtual ~SimpleAnimationGraphManagerHolder();
    virtual void vt1();
    virtual void vt2();
    virtual void vt3();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aOut) const throw();

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aOut) const throw()
    {
        return GetAnimationGraphManagerImpl(aOut);
    }

    BSAnimationGraphManager* m_pad08;
    SimpleAnimationGraphManagerLoadingTask* m_pad10;
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return ((T*)Allocator::data)[i]; }
    const T& operator[](uint32_t i) const { return (Allocator::data)[i]; }
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    char data[0x20];
};

template <class T, class HandleT>
class BSPointerHandle
{
public:
    uint32_t handle;
    bool operator!=(const BSPointerHandle& rhs) const { return handle != rhs.handle; }
};

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle
{
};

namespace AnimationSystemUtils
{
    bool IsAnimationSubGraphLoaded(
        const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aMgr,
        const BSTSmallArray<SubgraphHandle, 2>& aHandles,
        const IO_TASK_PRIORITY& aPriority = IO_TASK_PRIORITY_7) throw();
}

extern "C" const BSPointerHandle<struct TESObjectREFR, BSUntypedPointerHandle<21, 5> > BSUntypedPointerHandle_21_5_hNull;

class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder
{
public:
    bool IsFinishedLoading() throw();

    BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator> SubGraphHandleA;
    char m_pad48[0x150 - 0x48];
    BSPointerHandle<struct TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFurniture;
    bool bInitialGraphsSet;
    bool bFurnitureGraphSet;
    bool bUse;
    TESRace* pRace;
    BSPointerHandle<struct Actor, BSUntypedPointerHandle<21, 5> > hActor;
    bool bTaskCompleted;
};

bool ExtraAnimGraphPreload::IsFinishedLoading() throw()
{
    bool bFinished = false;
    if (bTaskCompleted)
    {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spanimGraphMgr;
        if (GetAnimationGraphManager(spanimGraphMgr))
        {
            if (AnimationSystemUtils::IsAnimationSubGraphLoaded(spanimGraphMgr, SubGraphHandleA[0]))
            {
                if (AnimationSystemUtils::IsAnimationSubGraphLoaded(spanimGraphMgr, SubGraphHandleA[2]))
                {
                    bFinished = true;
                    if (hFurniture != BSUntypedPointerHandle_21_5_hNull)
                    {
                        bFinished = AnimationSystemUtils::IsAnimationSubGraphLoaded(spanimGraphMgr, SubGraphHandleA[5]) != 0;
                    }
                }
                else
                {
                    bFinished = false;
                }
            }
            else
            {
                bFinished = false;
            }
        }
    }
    return bFinished;
}
}   // namespace ns_ExtraAnimGraphPreload_IsFinishedLoading

// @f4 0x1400c8ba0  shared/extradata/ExtraDataObjects.cpp:6992
namespace ns_ExtraAnimGraphPreload_ConstructAnimationGraph {
struct ExtraAnimGraphPreload;
struct Object2;
struct Object3;
struct BShkbAnimationGraph;
struct Object5;
struct NiRefObject;

struct ExtraAnimGraphPreload
{
    uint8_t pad0[0x148];
    unsigned char m148; // +0x148
};

struct Object2
{
    BShkbAnimationGraph* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct BShkbAnimationGraph
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0() throw();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void*, void*);
unsigned char Actor_DoesFly(void*);
Object3* BShkbAnimationGraph_ctor(void*, void*, bool);
void* MemoryManager_Allocate(void*, int, int, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);

unsigned char ExtraAnimGraphPreload_ConstructAnimationGraph(ExtraAnimGraphPreload* apThis, Object2* aspAnimGraph)
{
    void* tmp;
    tmp = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&apThis->m148, &tmp);
    if (tmp != 0)
    {
        void* value4 = tmp;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value2 = tmp;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value4 = value2;
        }
        void* result3 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x3d0, 0x10, 1);
        Object3* value8 = 0;
        if (result3 != 0)
        {
            unsigned char result4;
            result4 = Actor_DoesFly(value4);
            Object3* result5 = (Object3*)(BShkbAnimationGraph_ctor(result3, value4, (0 == result4)));
            value8 = result5;
        }
        Object5* value15 = (Object5*)value4;
        if (value8 != (void*)aspAnimGraph->m0)
        {
            void* __restrict value10 = value4;
            BShkbAnimationGraph* value11 = aspAnimGraph->m0;
            if (value8 != 0)
            {
                void* value9 = aspAnimGraph->m0;
                _InterlockedIncrement((long*)&value8->m8);
                value10 = tmp;
                value11 = (BShkbAnimationGraph*)value9;
            }
            void* value14 = value10;
            aspAnimGraph->m0 = (BShkbAnimationGraph*)value8;
            if (value11)
            {
                long result6 = _InterlockedExchangeAdd((long*)&value11->uiRefCount, -1);
                if ((result6 - 1) == 0)
                {
                    value11->vf0(1);
                }
                value14 = tmp;
            }
            value15 = (Object5*)value14;
        }
        bool value17 = (aspAnimGraph->m0 != 0);
        NiRefObject* sub = (NiRefObject*)&value15->m20;
        long result8 = _InterlockedDecrement((long*)&sub->m_uiRefCount);
        if ((0x3ff & (result8)) == 0)
        {
            sub->DeleteThis();
        }
        return value17;
    }
    return 0;
}
}   // namespace ns_ExtraAnimGraphPreload_ConstructAnimationGraph

// @f4 0x1400c8fb0  shared/extradata/ExtraDataObjects.cpp:7093
namespace ns_ExtraAnimGraphPreload_ReleaseInitialSubgraphs {
class BSAnimationGraphManager
{
public:
    virtual void* DeletingDtor(uint32_t flags);
    volatile long refCount;
};

class IAnimationGraphManagerHolder
{
public:
    virtual void v0();
    virtual void NotifyAnimationGraphImpl();
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl();
    virtual bool Get(BSAnimationGraphManager** out);
};

struct ExtraAnimGraphPreload
{
    char pad00[0x18];
    IAnimationGraphManagerHolder source;    // 0x18
    char pad20[0x30 - 0x18 - sizeof(void*)];
    char* SubGraphHandleA_pBuffer;                 // 0x30
    char pad38[0x164 - 0x38];
    bool bTaskCompleted;               // 0x164
    void ReleaseInitialSubgraphs();
};

void AnimationSystemUtils_ReleaseSubGraph(BSAnimationGraphManager** ref, void* dest) throw();

void ExtraAnimGraphPreload::ReleaseInitialSubgraphs()
{
    if (bTaskCompleted)
    {
        BSAnimationGraphManager* spanimGraphMgr = 0;
        if (source.Get(&spanimGraphMgr))
        {
            AnimationSystemUtils_ReleaseSubGraph(&spanimGraphMgr, SubGraphHandleA_pBuffer);
            AnimationSystemUtils_ReleaseSubGraph(&spanimGraphMgr, SubGraphHandleA_pBuffer + 0x40);
        }
        BSAnimationGraphManager* r = spanimGraphMgr;
        if (r && _InterlockedDecrement(&r->refCount) == 0)
            r->DeletingDtor(1);
    }
}
}   // namespace ns_ExtraAnimGraphPreload_ReleaseInitialSubgraphs

// @f4 0x1400c9030  shared/extradata/ExtraDataObjects.cpp:7108
namespace ns_ExtraAnimGraphPreload_ReleaseFurnitureSubgraph {

// src: PDB 1.10.155
struct AnimGraphManagerPtr;

// src: PDB 1.10.155
struct BSAnimationGraphManager {
    virtual void DeletingDestructor(int flags) = 0;
    volatile long refCount; // +8
};

// src: PDB 1.10.155
struct AnimGraphManagerPtr {
    BSAnimationGraphManager* pPtr; // +0
};

// src: PDB 1.10.155
struct SubgraphHandle {
    unsigned char data[0x20];
};

// src: PDB 1.10.155
struct SubGraphHandleArray {
    SubgraphHandle* pBuffer; // +0
};

// IAnimationGraphManagerHolder vtable order.  src: PDB 1.10.155
struct IAnimationGraphManagerHolder {
    virtual void Destroy() = 0;                                              // +0x00
    virtual bool NotifyAnimationGraphImpl(const void* name) = 0;             // +0x08
    virtual void EventSuccessfullyProcessed() = 0;                           // +0x10
    virtual void ModifyInitialAnimationStateImpl(bool value) = 0;            // +0x18
    virtual bool GetAnimationGraphManagerImpl(AnimGraphManagerPtr* out) = 0;  // +0x20
};

// src: PDB 1.10.155
class SimpleAnimationGraphManagerLoadingTask;
struct SimpleAnimationGraphManagerHolder : IAnimationGraphManagerHolder {
    AnimGraphManagerPtr spAnimationGraphManager; // +0x08
    SimpleAnimationGraphManagerLoadingTask* spLoadingTask;                          // +0x10
};

// AnimationSystemUtils::ReleaseSubGraph  src: PDB 1.10.155
extern void AnimationSystemUtils_ReleaseSubGraph(AnimGraphManagerPtr* anim, SubgraphHandle* subgraphs);

// src: PDB 1.10.155
struct ExtraAnimGraphPreload : BSExtraData, SimpleAnimationGraphManagerHolder {
    SubGraphHandleArray SubGraphHandleA; // +0x30
    char pad[0x12C];                     // +0x38
    bool bTaskCompleted;                 // +0x164

    // ReleaseFurnitureSubgraph  src: PDB 1.10.155
    void ReleaseFurnitureSubgraph();
};

void ExtraAnimGraphPreload::ReleaseFurnitureSubgraph()
{
    if (bTaskCompleted)
    {
        AnimGraphManagerPtr spanimGraphMgr;
        spanimGraphMgr.pPtr = nullptr;

        if (GetAnimationGraphManagerImpl(&spanimGraphMgr))
            AnimationSystemUtils_ReleaseSubGraph(&spanimGraphMgr, &SubGraphHandleA.pBuffer[5]);

        BSAnimationGraphManager* manager = spanimGraphMgr.pPtr;
        if (manager != nullptr)
        {
            if (_InterlockedDecrement(&manager->refCount) == 0)
                manager->DeletingDestructor(1);
        }
    }
}
}   // namespace ns_ExtraAnimGraphPreload_ReleaseFurnitureSubgraph

// @f4 0x1400c90a0  shared/extradata/ExtraDataObjects.cpp:7153
namespace ns_ExtraEssentialProtected_SaveGame {
class BGSSaveFormBuffer;
void BGSSaveGameBuffer_SaveDataEndian(void*, void*, uint32_t, uint32_t, uint32_t);

void ExtraEssentialProtected_SaveGame(char* self, BGSSaveFormBuffer* apSaveGameBuffer)
{
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, self + 0x18, 1, 1, 0);
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, self + 0x19, 1, 1, 0);
}
}   // namespace ns_ExtraEssentialProtected_SaveGame

// @f4 0x1400c9100  shared/extradata/ExtraDataObjects.cpp:7143
namespace ns_ExtraEssentialProtected_LoadGame {
class BGSLoadFormBuffer;
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

void ExtraEssentialProtected_LoadGame(char* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x18, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x19, 1, 1);
}
}   // namespace ns_ExtraEssentialProtected_LoadGame

// @f4 0x1400c9150  shared/extradata/ExtraDataObjects.cpp:7317
namespace ns_ExtraInvestedGold_SaveGame {
void BGSSaveGameBuffer_ExpandBuffer(void*, uint32_t);

struct BGSSaveFormBuffer {
    char pad[8];
    char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

void ExtraInvestedGold_SaveGame(uint32_t* src, BGSSaveFormBuffer* apSaveGameBuffer)
{
    uint32_t pos = apSaveGameBuffer->iBufferPosition;
    uint32_t v = src[6];
    uint32_t n = pos + 4;
    if (n > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, n);
    uint32_t p = apSaveGameBuffer->iBufferPosition;
    char* data = apSaveGameBuffer->Buffer;
    *(uint32_t*)(p + data) = v;
    apSaveGameBuffer->iBufferPosition = n;
}
}   // namespace ns_ExtraInvestedGold_SaveGame

// @f4 0x1400c91a0  shared/extradata/ExtraDataObjects.cpp:7310
namespace ns_ExtraInvestedGold_LoadGame {
class BGSLoadFormBuffer;
void BGSLoadGameBuffer_LoadDataEndian(void* a1, void* a2, uint32_t a3, uint32_t a4);

void ExtraInvestedGold_LoadGame(char* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x18, 4, 4);
}
}   // namespace ns_ExtraInvestedGold_LoadGame

// @f4 0x1400c9410  shared/extradata/ExtraDataObjects.cpp:7365
namespace ns_ExtraVoiceType_SaveGame {
struct ContainerObject {
    uint64_t unk00;
    uint64_t pObj;
    uint64_t pItemExtra;
    void* data;
};

void BGSSaveGameBuffer_SaveFormID(void* data, int count, int index);

void ExtraVoiceType_SaveGame(ContainerObject* container, BGSSaveFormBuffer* apSaveGameBuffer) {
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, *(int*)((uint8_t*)container->data + 0x14), 0);
}
}   // namespace ns_ExtraVoiceType_SaveGame

// @f4 0x1400c9430  shared/extradata/ExtraDataObjects.cpp:7373
namespace ns_ExtraVoiceType_LoadGame {
uint64_t BGSLoadGameBuffer_LoadFormID(uint64_t, uint64_t);
uint64_t TESForm_GetFormByNumericID(uint32_t);
uint64_t RTDynamicCast(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);

extern unsigned char BGSVoiceType_RTTI_Type_Descriptor[];
extern unsigned char TESForm_RTTI_Type_Descriptor[];

uint64_t ExtraVoiceType_LoadGame(uint64_t self, uint64_t apLoadGameBuffer)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value3 = outputValue1;
    const uint64_t callResult2 = TESForm_GetFormByNumericID(value3);
    const uint64_t callResult3 = RTDynamicCast(callResult2, 0, reinterpret_cast<uintptr_t>(TESForm_RTTI_Type_Descriptor), reinterpret_cast<uintptr_t>(BGSVoiceType_RTTI_Type_Descriptor), 0);
    *reinterpret_cast<uint64_t*>(self + 0x18) = callResult3;
    return callResult3;
}
}   // namespace ns_ExtraVoiceType_LoadGame

// @f4 0x1400c94c0  shared/tesforms/character/BGSBaseAlias.h:166
namespace ns_ExtraDataObjects_lambda_62d0652d_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int ExtraDataObjects_lambda_62d0652d_operator_call(void* self, BGSBaseAlias* apAlias)
{
    if (apAlias != NULL) {
        apAlias->close();
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_62d0652d_operator_call

// @f4 0x1400c94f0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct BGSBaseAlias {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int ExtraDataObjects_lambda_62d0652d_helper_func_cdecl(BGSBaseAlias* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1400c9530  game/ai/AIProcess.h:1380
namespace ns_ExtraDataObjects_lambda_2cd2a253_operator_call {
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void*);

int ExtraDataObjects_lambda_2cd2a253_operator_call(void** self)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self);
    return true;
}
}   // namespace ns_ExtraDataObjects_lambda_2cd2a253_operator_call

// @f4 0x1400c9560  game/ai/AIProcess.h:1395
namespace ns_ExtraDataObjects_lambda_ce265b39_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void*);

int ExtraDataObjects_lambda_ce265b39_operator_call(void** self)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*self);
    return true;
}
}   // namespace ns_ExtraDataObjects_lambda_ce265b39_operator_call

// @f4 0x1400c9610  shared/extradata/ExtraDataObjects.cpp:654
namespace ns_ExtraDataObjects_lambda_ffaf301c_operator_call {
// src: PC_PDB_2019 0x1400c9610

extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const void* handle, void** out);
extern "C" bool Actor_IsFollowing_2(const void* self, const void* other);

struct Handle { void* opaque; };
struct RefHeader { void** vtable; std::atomic<long> refCount; };
struct Actor { char pad[0x20]; RefHeader hdr; };
struct NiPointer { Actor* ptr; };
struct Closure { Actor* target; };

int ExtraDataObjects_lambda_ffaf301c_operator_call(Closure* self, Handle& iter, bool& abRemove)
{
        Handle* piter = &iter;

    unsigned int remove = 0;
    NiPointer spactor;
    spactor.ptr = (Actor*)remove;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&iter, (void**)&spactor);
    Actor* a = spactor.ptr;
    if (a == nullptr || !Actor_IsFollowing_2(a, self->target))
        remove = 1;
    *((unsigned char*)&abRemove) = (unsigned char)remove;
    if (a != nullptr)
    {
        RefHeader* hdr = &a->hdr;
        long prev = hdr->refCount.fetch_sub(1) - 1;
        if ((prev & 0x3ff) == 0) { void** vt=hdr->vtable; ((void(*)(RefHeader*))vt[1])(hdr); }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_ffaf301c_operator_call

// @f4 0x1400c9800  shared/extradata/ExtraDataObjects.cpp:2100
namespace ns_GetActivateDataFromList_ExtraDataObjects_2 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class TESObjectREFR;

// The engine's pointer handle.  src: PC_PDB_2019
template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : m_handle(o.m_handle) {}
    unsigned int m_handle;
};

// The typed pointer handle.  src: PC_PDB_2019
template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) : m_handle(o.m_handle) {}
    H m_handle;
};

// The activate data attached to a reference.  src: PC_PDB_2019
struct REF_ACTIVATE_DATA
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hActivateRef;   // 0x00
    float fActivateDelay;   // 0x04
};

// The reference.  src: PC_PDB_2019
class TESObjectREFR
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

// Finds the activate data for the reference's handle.
// src: PC_PDB_2019 0x1400c9800
REF_ACTIVATE_DATA* GetActivateDataFromList(TESObjectREFR* apRef, BSSimpleList<REF_ACTIVATE_DATA*>* apList)
{
    if (apRef == NULL)
        return NULL;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = apRef->GetHandle();

    if (apList == NULL)
        return NULL;

    BSSimpleList<REF_ACTIVATE_DATA*>* node = apList;
    while (node && (node->m_pkNext || node->m_item))
    {
        REF_ACTIVATE_DATA* item = node->m_item;
        if (item->hActivateRef.m_handle.m_handle == href.m_handle.m_handle)
            return item;
        node = node->m_pkNext;
    }
    return NULL;
}
}   // namespace ns_GetActivateDataFromList_ExtraDataObjects_2

// @f4 0x1400c9900  shared/extradata/ExtraDataObjects.cpp:5209
namespace ns_ExtraDataObjects_lambda_4842ca24_operator_call {
struct RefCounted
{
    void** vtable;
    long count;
    uint32_t unk0c;
    uint32_t unk10;
};

struct Context
{
    void** source;
    bool* flag;
};

uint32_t* TESObjectREFR_GetHandle(void* container, uint32_t* key);

int ExtraDataObjects_lambda_4842ca24_operator_call(Context* context, RefCounted** aspInteraction)
{
    RefCounted* ref = *aspInteraction;
    if (ref != 0)
    {
        void** source = context->source;
        uint32_t expected = ref->unk10;
        uint32_t key;
        uint32_t* found = TESObjectREFR_GetHandle(*source, &key);
        if (expected == *found)
            goto checked;
    }
    *context->flag = false;

checked:
    RefCounted* released = *aspInteraction;
    int result = (*context->flag != 0);
    if (released != 0)
    {
        if (_InterlockedDecrement(&released->count) == 0)
            ((void (*)(RefCounted*, int))released->vtable[0])(released, 1);
    }
    return result;
}
}   // namespace ns_ExtraDataObjects_lambda_4842ca24_operator_call

// @f4 0x1400c9980  shared/extradata/ExtraDataObjects.cpp:5665
namespace ns_KeywordComparatorTuple {
// src: reasoned (a form: id at 0x14)
struct Form
{
    uint8_t  unk00[0x14];
    uint32_t formID; // 0x14
};

// Orders forms by descending form id (0 when either is missing).
int32_t KeywordComparatorTuple(Form* const* arTestKeyword, Form* const* arStoredKeyword)
{
    int32_t result = 0;
    if (*arStoredKeyword && *arTestKeyword)
    {
        uint32_t x = (*arStoredKeyword)->formID;
        uint32_t y = (*arTestKeyword)->formID;
        if (x > y)
            return -1;
        if (x < y)
            result = 1;
    }
    return result;
}
}   // namespace ns_KeywordComparatorTuple

// @f4 0x1400c99c0  shared/extradata/ExtraDataObjects.cpp:5683
namespace ns_KeywordComparator {
struct Item
{
    char pad[0x14];
    uint32_t key;       // 0x14
};

int KeywordComparator(Item* apTestKeyword, Item** arStoredKeyword)
{
    int result = 0;
    if (*arStoredKeyword && apTestKeyword)
    {
        uint32_t a = (*arStoredKeyword)->key;
        uint32_t b = apTestKeyword->key;
        if (a > b)
            return -1;
        if (a < b)
            result = 1;
    }
    return result;
}
}   // namespace ns_KeywordComparator

// @f4 0x1400c9a00  shared/extradata/ExtraDataObjects.cpp:6042
namespace ns_ExtraDataObjects_lambda_16ee2c42_ctor {
void* ExtraDataObjects_lambda_16ee2c42_ctor(void** self, void* _ApSaveGameBuffer) { *self = _ApSaveGameBuffer; return self; }
}   // namespace ns_ExtraDataObjects_lambda_16ee2c42_ctor

// @f4 0x1400c9a10  shared/extradata/ExtraDataObjects.cpp:6042
namespace ns_ExtraDataObjects_lambda_16ee2c42_operator_call {
// src: PDB 1.10.155 (class, struct, member, method, parameter, enumeration and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}


namespace BSStringPool
{
    class Entry;
}


// src: PDB 1.10.155 (the intrusive reference-count policy: Acquire and Release with their parameters)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr);
    static void Release(T* apPtr);
};

// src: PDB 1.10.155 (class template, member at its offset, the size, 0x8)
template <class T, template <class> class TRefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

namespace ExtraAnimSounds
{
    // src: PDB 1.10.155 (class, base, members at their offsets, the size, 0x18)
    class SoundData : public BSIntrusiveRefCounted
    {
    public:
        BSFixedString NodeName;
        unsigned int DescriptorID;
    };
}


// src: PDB 1.10.155 (base, the virtual destructor, SaveString and its parameters, the SaveSimpleData template,
// ExpandBuffer and its parameter, members at their offsets, the size, 0x18); SaveSimpleData grows the buffer
// when needed, as the game's own copies of it do
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveString(const char* apString, unsigned int aiUnusuedMetaDataArg);
    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize, unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = uiNewPosition;
    }

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;

protected:
    void ExpandBuffer(unsigned int auiMinSize);
};

// src: PDB 1.10.155 (base, the virtual slots, members at their offsets, the size, 0x30)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    virtual TESForm* GetForm();
    virtual class TESObjectREFR* GetReference();
    virtual Actor* GetActor();

    BGSSaveLoadFormHeader Header;
    TESForm* pForm;
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda capture)
class lambda_16ee2c427cd40dc5fd65c8f5d03528f0
{
public:
    BGSSaveFormBuffer*& apSaveGameBuffer;

    BSContainer::ForEachResult operator()(const BSFixedString& soundKey,
                                          const BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount>& spdata) const;
};

// src: PDB 1.10.155 0x1400c9a10
BSContainer::ForEachResult lambda_16ee2c427cd40dc5fd65c8f5d03528f0::operator()(
    const BSFixedString& soundKey, const BSTSmartPointer<ExtraAnimSounds::SoundData, BSTSmartPointerIntrusiveRefCount>& spdata) const
{
    apSaveGameBuffer->SaveString(soundKey.QString(), 0);
    apSaveGameBuffer->SaveString(spdata->NodeName.QString(), 0);
    apSaveGameBuffer->SaveData(&spdata->DescriptorID, sizeof(spdata->DescriptorID), 0);
    return BSContainer::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_16ee2c42_operator_call

// @f4 0x1400c9c30  shared/extradata/ExtraDataObjects.cpp:6246
namespace ns_ExtraDataObjects_lambda_6cca8e7b_operator_call {
struct EffectSource;

struct Effect
{
    void* vtable;
    uint64_t flags;
    EffectSource* source;
};

struct EffectWeights
{
    void* owner;
    void* allocator;
    uint64_t flags;
    float* values;
    uint64_t capacity;
    uint32_t count;
};

inline void ClampWeight(float& weight, float minimum, float maximum)
{
    if (weight > maximum)
        weight = maximum;
    else if (!(weight >= minimum))
        weight = minimum;
}

struct WeightVisitor
{
    EffectSource* source;
    uint32_t* index;
    EffectWeights* weights;
    const float* decrement;
    bool* depleted;

    uint32_t ExtraDataObjects_lambda_6cca8e7b_operator_call(const Effect* effect);
};

uint32_t WeightVisitor::ExtraDataObjects_lambda_6cca8e7b_operator_call(const Effect* apColObj)
{
    bool found = false;
    if (apColObj->source == source)
    {
        EffectWeights* array = weights;
        const uint32_t position = *index;
        if (position < array->count && array->values[position] > 0.0f)
        {
            array->values[position] -= *decrement;
            *depleted = weights->values[*index] <= 0.0f;
            float& weight = weights->values[*index];
            const float upper = weights->values[*index];
            ClampWeight(weight, 0.0f, upper);
        }
        found = true;
    }
    else
    {
        ++*index;
    }
    return found ? 1u : 0u;
}
}   // namespace ns_ExtraDataObjects_lambda_6cca8e7b_operator_call

// @f4 0x1400c9cf0  shared/extradata/ExtraDataObjects.cpp:6287
namespace ns_ExtraDataObjects_lambda_fc3a8d3d_ctor {
void* ExtraDataObjects_lambda_fc3a8d3d_ctor(void** self, void* _This) { *self = _This; return self; }
}   // namespace ns_ExtraDataObjects_lambda_fc3a8d3d_ctor

// @f4 0x1400c9d00  shared/extradata/ExtraDataObjects.cpp:6284
namespace ns_ExtraDataObjects_lambda_fc3a8d3d_operator_call {
extern "C" void ExtraObjectBreakable_BreakOffBody(void* p);
int ExtraDataObjects_lambda_fc3a8d3d_operator_call(void** a) { ExtraObjectBreakable_BreakOffBody(*a); return BSVisit::Stop; }
}   // namespace ns_ExtraDataObjects_lambda_fc3a8d3d_operator_call

// @f4 0x1400c9d40  shared/extradata/ExtraDataObjects.cpp:6306
namespace ns_ExtraDataObjects_lambda_75d33986_operator_call {
struct WeightSource;

// BSTArray<float>: the shared heap block followed by the element count.
struct FloatArray : BSTArrayHeapAllocator, BSTArrayBase
{
    float* items() const { return static_cast<float*>(data); }

    // Grows the array by one slot and stores the value in it.
    void PushBack(const float& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, capacity, sizeof(float));
        if (index != (uint32_t)-1)
            new (&items()[index]) float(value);
    }
};

// Collector of weights.
struct WeightCollector
{
    uint8_t unk00[0x18];
    FloatArray weights;  // 0x18
};

// State shared with the per-item callback.
struct WeightVisit
{
    WeightCollector* collector;
    bool* valid;  // 0x08
};

extern const float fDestructionMassHealthMult_uValue_str;

float bhkNPCollisionObject_GetMassFromSystemData(WeightSource* source);

// Records the item's scaled weight, or marks the collection invalid for a non-positive weight;
// returns true when the walk should stop.
bool ExtraDataObjects_lambda_75d33986_operator_call(WeightVisit* visit, WeightSource* apColObj)
{
    float weight = bhkNPCollisionObject_GetMassFromSystemData(apColObj);
    if (weight > 0.0f)
        visit->collector->weights.PushBack(weight * fDestructionMassHealthMult_uValue_str);
    else
        *visit->valid = false;
    return *visit->valid == false;
}
}   // namespace ns_ExtraDataObjects_lambda_75d33986_operator_call

// @f4 0x1400c9df0  shared/extradata/ExtraDataObjects.cpp:6339
namespace ns_ExtraDataObjects_lambda_c0aa17bd_operator_call {
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

int32_t ExtraDataObjects_lambda_c0aa17bd_operator_call(ScrapPointerArray** self, void* apColObj)
{
    if (apColObj) {
        ScrapPointerArray* a = *self;
        uint32_t capacity = a->allocator.capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&a->allocator);
        uint32_t index = a->base.AddUninitialized(functor, capacity, 8);
        if (index != (uint32_t)-1) {
            void** slot = static_cast<void**>(a->allocator.data) + index;
            if (slot)
                *slot = apColObj;
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_c0aa17bd_operator_call

// @f4 0x1400c9e80  shared/extradata/ExtraDataObjects.cpp:6350
namespace ns_ExtraDataObjects_lambda_164968e4_operator_call {
template <class T>
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    __forceinline void push_back(const T& value) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xffffffff) {
            new (&static_cast<T*>(data)[index]) T(value);
        }
    }
};

struct TESForm;

struct FormCollector {
    uint32_t ExtraDataObjects_lambda_164968e4_operator_call(TESForm* form);

    BSScrapArray<TESForm*>* forms;
};

// Collects the form and continues.
uint32_t FormCollector::ExtraDataObjects_lambda_164968e4_operator_call(TESForm* apColObj) {
    forms->push_back(apColObj);
    return BSVisit::SkipChildren;
}
}   // namespace ns_ExtraDataObjects_lambda_164968e4_operator_call

// @f4 0x1400c9f20  shared/extradata/ExtraDataObjects.cpp:6363
namespace ns_ExtraDataObjects_lambda_4aba0cd2_operator_call {
struct IntArray {
    int* data;
    int size;
    unsigned capacity;
};

struct Holder {
    void** current;
    IntArray* array;
};

extern char hkContainerHeapAllocator_s_alloc;
int* bhkNPCollisionObject_GetBodyId(void* key, void* out);
void hkArrayUtil_reserveMore(void* table, IntArray* array, int elemSize);

int ExtraDataObjects_lambda_4aba0cd2_operator_call(Holder* self, void* apColObj) {
    if (apColObj != *self->current) {
        void* scratch;
        int* value = bhkNPCollisionObject_GetBodyId(apColObj, &scratch);
        IntArray* array = self->array;
        if (array->size == (array->capacity & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);
        int* slot = &array->data[array->size];
        if (slot)
            *slot = *value;
        array->size++;
    }
    return BSVisit::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_4aba0cd2_operator_call

// @f4 0x1400c9fa0  shared/extradata/ExtraDataObjects.cpp:6403
namespace ns_ExtraDataObjects_lambda_d2bf2f59_operator_call {
int ExtraDataObjects_lambda_d2bf2f59_operator_call(void* a, void* ap3d) {
    void* self = ap3d;
    reinterpret_cast<NiAVObject*>(self)->UpdateWorldData(0);
    return BSVisit::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_d2bf2f59_operator_call

// @f4 0x1400c9fc0  shared/extradata/ExtraDataObjects.cpp:6406
int ExtraDataObjects_lambda_d2bf2f59_helper_func_cdecl(void* p) {
    void** vt = *(void***)p;
    ((void(*)(void*, int))vt[52])(p, 0);
    return 0;
}

// @f4 0x1400ca4e0  shared/extradata/ExtraDataObjects.cpp:6549
namespace ns_ExtraDataObjects_lambda_3072b2c4_operator_call {
struct CallbackContext;
struct PhysicsAttachment;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSMagicShaderParticles_Remove(PhysicsAttachment* attachment);
void BSMagicShaderParticles_dtor(PhysicsAttachment* attachment);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

uint32_t ExtraDataObjects_lambda_3072b2c4_operator_call(CallbackContext* context, PhysicsAttachment** activeFX)
{
    BSMagicShaderParticles_Remove(*activeFX);
    PhysicsAttachment* attachment = *activeFX;
    if (attachment)
    {
        BSMagicShaderParticles_dtor(attachment);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, attachment, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_3072b2c4_operator_call

// @f4 0x1400ca540  shared/extradata/ExtraDataObjects.cpp:6553
namespace ns_ExtraDataObjects_lambda_3072b2c4_helper_func_cdecl {
extern "C" {
void BSMagicShaderParticles_Remove(void* object);
void BSMagicShaderParticles_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void MemoryManager_Deallocate(void* manager, void* object, uint32_t flags);

extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
}

// src: reasoned name from object cleanup and manager release
int ReleaseManagedObject(void** activeFX)
{
    BSMagicShaderParticles_Remove(*activeFX);

    void* object = *activeFX;
    if (object) {
        BSMagicShaderParticles_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return BSContainer::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_3072b2c4_helper_func_cdecl

// @f4 0x1400ca5b0  shared/extradata/ExtraDataObjects.cpp:6559
namespace ns_ExtraDataObjects_lambda_843c60b0_operator_call {
struct ArrayOwner;
struct EntryArray;
struct FixedString;
struct CleanupContext {};

const FixedString* BGSMaterialType_GetModelForBreakableFX(const ArrayOwner* owner);
uint32_t BSFixedString_QLength(const FixedString* name);
uint32_t BSTArray_ForEach_BSMagicShaderParticles(EntryArray* entries, CleanupContext* context);
EntryArray* BSTSmallArray_BSMagicShaderParticles_5_scalar_deleting_dtor(EntryArray* entries, uint32_t deleteFlags);

struct ArrayCleanupVisitor
{
    uint32_t ExtraDataObjects_lambda_843c60b0_operator_call(const ArrayOwner* owner, EntryArray* entries);
};

uint32_t ArrayCleanupVisitor::ExtraDataObjects_lambda_843c60b0_operator_call(const ArrayOwner* owner, EntryArray* apMaterialTypeFXA)
{
    if (owner && apMaterialTypeFXA && BSFixedString_QLength(BGSMaterialType_GetModelForBreakableFX(owner)))
    {
        CleanupContext context;
        BSTArray_ForEach_BSMagicShaderParticles(apMaterialTypeFXA, &context);
        BSTSmallArray_BSMagicShaderParticles_5_scalar_deleting_dtor(apMaterialTypeFXA, 1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_843c60b0_operator_call

// @f4 0x1400ca610  shared/extradata/ExtraDataObjects.cpp:6575
namespace ns_ExtraDataObjects_lambda_843c60b0_helper_func_cdecl {
extern void* BGSMaterialType_GetModelForBreakableFX(void*);
extern int BSFixedString_QLength(void*);
extern void BSTArray_ForEach_BSMagicShaderParticles(void*, void*);
extern void BSTSmallArray_BSMagicShaderParticles_5_scalar_deleting_dtor(void*, int);

int ExtraDataObjects_lambda_843c60b0_helper_func_cdecl(void* apMaterialType, void* apMaterialTypeFXA)
{
    if (apMaterialType && apMaterialTypeFXA) {
        int v = BSFixedString_QLength(BGSMaterialType_GetModelForBreakableFX(apMaterialType));
        if (v) {
            uint64_t out;
            BSTArray_ForEach_BSMagicShaderParticles(apMaterialTypeFXA, &out);
            BSTSmallArray_BSMagicShaderParticles_5_scalar_deleting_dtor(apMaterialTypeFXA, 1);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_843c60b0_helper_func_cdecl

// @f4 0x1400ca670  shared/extradata/ExtraDataObjects.cpp:6565
namespace ns_ExtraDataObjects_lambda_8c4f383c_operator_call {
struct MemoryManager;
struct ObjectVisitor;
struct ManagedAttachment;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSMagicShaderParticles_Remove(ManagedAttachment* attachment);
void BSMagicShaderParticles_dtor(ManagedAttachment* attachment);

int ExtraDataObjects_lambda_8c4f383c_operator_call(ObjectVisitor* visitor, ManagedAttachment* apParticles)
{
    if (apParticles)
    {
        BSMagicShaderParticles_Remove(apParticles);
        BSMagicShaderParticles_dtor(apParticles);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apParticles, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_8c4f383c_operator_call

// @f4 0x1400ca6d0  shared/extradata/ExtraDataObjects.cpp:6565
namespace ns_ExtraDataObjects_lambda_8c4f383c_helper_func_cdecl {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct ListedItem;

void BSMagicShaderParticles_Remove(ListedItem* item);
void BSMagicShaderParticles_dtor(ListedItem* item);

// Per-item callback: tears the item down and frees it; always continues (1).
uint32_t ExtraDataObjects_lambda_8c4f383c_helper_func_cdecl(ListedItem* apParticles)
{
    if (apParticles)
    {
        BSMagicShaderParticles_Remove(apParticles);
        BSMagicShaderParticles_dtor(apParticles);
        GameHeapFree(apParticles);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_8c4f383c_helper_func_cdecl

// @f4 0x1400ca740  shared/extradata/ExtraDataObjects.cpp:6586
namespace ns_ExtraDataObjects_lambda_c0e18d65_operator_call {

// The object this timer ticks.  src: reasoned name
struct TickedObject
{
    void* m_job;                       // 0x00
    unsigned long long m_key;          // 0x08
    unsigned long long m_field10;      // 0x10
    unsigned long long m_field18;      // 0x18
    bool m_field20;                    // 0x20
};

extern "C" unsigned long long appTimer_uiLastTime;
extern "C" HashEntry* BreakableFXManager_LoadedBreakableFXMap_pTable;
extern "C" unsigned int BreakableFXManager_LoadedBreakableFXMap_uiSize;
extern "C" HashEntry* BreakableFXManager_LoadedBreakableFXMap_pTerminator;

extern "C" void BSMagicShaderParticles_Stop(void* job);
extern "C" void BSMagicShaderParticles_Remove(void* job);
extern "C" void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned long long key, unsigned int seed);
extern "C" void BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_Add(void* value, TickedObject* self);

// Finds the entry with the key inside the bucket the hash selects.
static inline bool FindEntry(HashEntry* data, unsigned int bucketCount, HashEntry* chainEnd,
                             const unsigned long long* key, unsigned int hash, HashEntry** out)
{
    HashEntry* result = 0;
    if (data != 0)
    {
        HashEntry* entry = &data[(bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0)
        {
            unsigned long long lookupKey = *key;
            do
            {
                if (entry->key == lookupKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != chainEnd);
        }
    }
    bool found = result != 0;
    if (found)
        *out = result;
    return found;
}

// Ticks one entry of the update list, running its job and dispatch when its
// time has come.
int ExtraDataObjects_lambda_c0e18d65_operator_call(void* unused, TickedObject* self, bool* arbRemove)
{
    if (self->m_field10 <= appTimer_uiLastTime)
    {
        *arbRemove = true;
        if (self->m_job)
        {
            BSMagicShaderParticles_Stop(self->m_job);
            BSMagicShaderParticles_Remove(self->m_job);
        }

        unsigned int hash;
        BSCRC32_GenerateCRC_uint64(&hash, self->m_key, 0);

        HashEntry* entry;
        if (FindEntry(BreakableFXManager_LoadedBreakableFXMap_pTable, BreakableFXManager_LoadedBreakableFXMap_uiSize, BreakableFXManager_LoadedBreakableFXMap_pTerminator, &self->m_key, hash, &entry)
            && entry->value != 0)
            BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_Add((void*)entry->value, self);
    }
    else
    {
        if (!self->m_field20 && self->m_field18 <= appTimer_uiLastTime)
        {
            self->m_field20 = true;
            if (self->m_job)
                BSMagicShaderParticles_Stop(self->m_job);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_c0e18d65_operator_call

// @f4 0x1400ca860  shared/extradata/ExtraDataObjects.cpp:6622
namespace ns_BreakableFXManager_RequestParticleFX {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class BGSMaterialType {
public:
  static BGSMaterialType *GetMaterialFromID(unsigned);
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
namespace BreakableFXManager {
struct ActiveFX {
  BSMagicShaderParticles *pBreakableParticles;
  const BGSMaterialType *pMaterialType;
  unsigned __int64 ullExpireTime, ullStopTime;
  bool bStopped;
};
} // namespace BreakableFXManager
class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned uiAllocSize : 31;
  unsigned uiUsingInternalBuffer : 1;
  union {
    void *heap;
    unsigned char local[sizeof(void *)];
  } Buffer;

  void *GetBuffer() {
    return uiUsingInternalBuffer ? Buffer.local : Buffer.heap;
  }
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  union {
    BSTSmallArrayHeapAllocatorCore allocator;
    unsigned char storage[N + sizeof(void *)];
  } ExtendedBuffer;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *data() { return static_cast<T *>(ExtendedBuffer.allocator.GetBuffer()); }
  T &back() { return data()[size - 1]; }
};

template <class T, unsigned N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)>> {};

typedef BSTSmallArray<BSMagicShaderParticles *, 5> ParticlePool;
struct EffectBucket {
  const BGSMaterialType *key;
  ParticlePool *effects;
  EffectBucket *next;
};
extern unsigned BreakableFXManager_LoadedBreakableFXMap_uiSize;
extern EffectBucket *BreakableFXManager_LoadedBreakableFXMap_pTerminator, *BreakableFXManager_LoadedBreakableFXMap_pTable;
inline bool FindEffects(const BGSMaterialType *const &key,
                        ParticlePool *&result) {
  unsigned hash;
  BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
  EffectBucket *found = 0;
  if (BreakableFXManager_LoadedBreakableFXMap_pTable) {
    EffectBucket *entry = BreakableFXManager_LoadedBreakableFXMap_pTable + ((BreakableFXManager_LoadedBreakableFXMap_uiSize - 1) & hash);
    if (entry && entry->next) {
      do {
        if (entry->key == key) {
          found = entry;
          break;
        }
        entry = entry->next;
      } while (entry && entry != BreakableFXManager_LoadedBreakableFXMap_pTerminator);
    }
  }
  bool present = found != 0;
  if (present)
    result = found->effects;
  return present;
}
struct EffectArray : BSTArrayHeapAllocator, BSTArrayBase {
  void Append(const BreakableFXManager::ActiveFX &effect) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned index = AddUninitialized(functor, capacity, sizeof(effect));
    new (static_cast<BreakableFXManager::ActiveFX *>(data) + index)
        BreakableFXManager::ActiveFX(effect);
  }
};
extern long BreakableFXManager_ActiveFXLock;
extern EffectArray BreakableFXManager_ActiveBreakableFXA;
extern unsigned __int64 appTimer_uiLastTime;
extern float BreakableFXManager_fBreakableFXExpireTimeSec_uValue_str, BreakableFXManager_fBreakableFXStopTimeSec_uValue_str;
namespace BreakableFXManager {
// src: PC_PDB_2019 0x1400ca860
void RequestParticleFX(unsigned auiMaterialType, NiNode &arNode) {
  const BGSMaterialType *material =
      BGSMaterialType::GetMaterialFromID(auiMaterialType);
  if (!material)
    return;
  unsigned spins = 0;
  while (_InterlockedCompareExchange(&BreakableFXManager_ActiveFXLock, 1, 0)) {
    if (spins < 10000) {
      ++spins;
      Sleep(0);
    } else
      Sleep(1);
  }
  _mm_mfence();
  ParticlePool *pool;
  if (FindEffects(material, pool) && pool) {
    unsigned count = pool->size;
    if (count && pool->data()[count - 1]) {
      BreakableFXManager::ActiveFX effect;
      effect.pBreakableParticles = pool->back();
      effect.pMaterialType = material;
      effect.ullExpireTime = appTimer_uiLastTime + static_cast<unsigned __int64>(
                                                 BreakableFXManager_fBreakableFXExpireTimeSec_uValue_str * 1000.0f);
      effect.ullStopTime = appTimer_uiLastTime + static_cast<unsigned __int64>(
                                               BreakableFXManager_fBreakableFXStopTimeSec_uValue_str * 1000.0f);
      effect.bStopped = false;
      BreakableFXManager_ActiveBreakableFXA.Append(effect);
      effect.pBreakableParticles->Apply(&arNode, 0);
      --pool->size;
    }
  }
  _mm_mfence();
  _InterlockedExchange(&BreakableFXManager_ActiveFXLock, 0);
}
} // namespace BreakableFXManager
}   // namespace ns_BreakableFXManager_RequestParticleFX

// @f4 0x1400caaf0  shared/extradata/ExtraDataObjects.cpp:6673
namespace ns_ExtraDataObjects_lambda_eee3c07a_operator_call {
struct Key
{
    explicit Key(uint32_t id) : value(id) {}

    bool operator==(const Key& other) const { return value == other.value; }

    uint32_t value;
};

struct KeySource
{
    Key bhkNPCollisionObject_GetBodyId() const;
};

struct KeyArray;
struct ArrayAllocator;

extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(ArrayAllocator* allocator, KeyArray* array, uint32_t elementSize);

struct KeyArray
{
    Key* entries;
    int32_t count;
    int32_t capacityAndFlags;

    int32_t Find(const Key& key) const
    {
        for (int32_t index = 0; index < count; ++index)
        {
            if (entries[index] == key)
            {
                return index;
            }
        }
        return -1;
    }

    void Append(ArrayAllocator& allocator, const Key& key)
    {
        if (count == (capacityAndFlags & 0x3fffffff))
        {
            hkArrayUtil_reserveMore(&allocator, this, sizeof(Key));
        }

        new (&entries[count]) Key(key);
        ++count;
    }
};

struct KeyCollector
{
    const KeyArray* filter;
    KeyArray* matches;
};

int32_t ExtraDataObjects_lambda_eee3c07a_operator_call(KeyCollector* collector, const KeySource* apColObj)
{
    const Key key = apColObj->bhkNPCollisionObject_GetBodyId();
    if (collector->filter->Find(key) != -1)
    {
        collector->matches->Append(hkContainerHeapAllocator_s_alloc, key);
    }
    return BSVisit::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_eee3c07a_operator_call

// @f4 0x1400cabc0  shared/extradata/ExtraDataObjects.cpp:6824
namespace ns_ExtraDataObjects_lambda_e8289b39_operator_call {
struct hknpBodyId
{
    uint32_t value;
};

struct hkMemoryAllocator;


struct CollisionWorldArray
{
    void* data;
    int count;
    int capacityAndFlags;
    char pad14[4];
};

struct CollisionWorldHolder
{
    CollisionWorldArray* array;
};

struct Lambda
{
    CollisionWorldHolder* worldHolder;
    CollisionWorldArray* bodyIds;

    int operator()(bhkNPCollisionObject* apColObj);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

extern "C" void* bhkNPCollisionObject_AccessWorld(bhkNPCollisionObject* obj);
extern "C" hknpBodyId* bhkNPCollisionObject_GetBodyId(const bhkNPCollisionObject* obj, hknpBodyId* result);
extern "C" void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elemSize);

// src: PC_PDB_2019 0x1400cabc0
int Lambda::operator()(bhkNPCollisionObject* apColObj)
{
    if (apColObj)
    {
        CollisionWorldHolder* holder = worldHolder;
        if (*(void**)holder == nullptr)
        {
            void* world = bhkNPCollisionObject_AccessWorld(apColObj);
            CollisionWorldHolder* target = worldHolder;
            *(void**)target = world;
        }

        hknpBodyId bodyId;
        hknpBodyId* id = bhkNPCollisionObject_GetBodyId(apColObj, &bodyId);

        CollisionWorldArray* array = bodyIds;
        int capacity = array->capacityAndFlags & 0x3fffffff;
        if (array->count == capacity)
        {
            hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, 4);
        }

        uint32_t* dest = (uint32_t*)array->data + array->count;
        if (dest)
        {
            *dest = id->value;
        }
        ++array->count;
    }
    return 0;
}
}   // namespace ns_ExtraDataObjects_lambda_e8289b39_operator_call

// @f4 0x1400cac70  shared/extradata/ExtraDataObjects.cpp:7338
namespace ns_ExtraDataObjects_lambda_a9e2bb6b_operator_call {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t);
void InteractionUtils_CollectQualifyingSubgraphsForRace(uint64_t, uint32_t, uint8_t, uint64_t, uint64_t, uint64_t);

uint64_t ExtraDataObjects_lambda_a9e2bb6b_operator_call(uint64_t *self,int64_t *apRace)

{
  char value1;

  if ((apRace != (int64_t *)0x0) && (*(char *)&((fields::TESForm *)apRace)->cFormType == '\x11')) {
    InteractionUtils_CollectQualifyingSubgraphsForRace((uint64_t)(apRace),(uint32_t)(2),(uint8_t)(0),(uint64_t)(0),(uint64_t)(*self),(uint64_t)(self[1]));
    value1 = (char)((*reinterpret_cast<const StoredCallback1*>((*apRace + 0xe8)))((uint64_t)(apRace), (uint64_t)(0)));
    if (value1 != '\0') {
      InteractionUtils_CollectQualifyingSubgraphsForRace((uint64_t)(apRace),(uint32_t)(2),(uint8_t)(1),(uint64_t)(0),(uint64_t)(*self),(uint64_t)(self[1]));
    }
  }
  return BSContainer::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_a9e2bb6b_operator_call

// @f4 0x1400cad10  shared/extradata/ExtraDataObjects.cpp:7352
namespace ns_ExtraDataObjects_lambda_04931961_operator_call {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0x18];
	unsigned __int64 u18;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;
void AnimationClipDataSingleton_QueueSubgraphAndOffsetData(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int ExtraDataObjects_lambda_04931961_operator_call(Object* apThis, unsigned __int64 arIdentifier)
{
	AnimationClipDataSingleton_QueueSubgraphAndOffsetData(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton, arIdentifier, apThis->p0->u18);
	return BSContainer::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_04931961_operator_call

// @f4 0x1400cad50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ExtraDataObjects_lambda_2e1606e4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ExtraDataObjects_lambda_2e1606e4_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_ExtraDataObjects_lambda_2e1606e4_operator_call

// @f4 0x1400cadd0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ExtraDataObjects_lambda_2724cb20_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ExtraDataObjects_lambda_2724cb20_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_ExtraDataObjects_lambda_2724cb20_operator_call

// @f4 0x1400cae50  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ExtraDataObjects_lambda_f4992f9b_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool ExtraDataObjects_lambda_f4992f9b_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_ExtraDataObjects_lambda_f4992f9b_operator_call

// @f4 0x1400caf00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExtraDataObjects_lambda_ee788166_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExtraDataObjects_lambda_ee788166_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ExtraDataObjects_lambda_ee788166_operator_call

// @f4 0x1400caf50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExtraDataObjects_lambda_ee788166_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExtraDataObjects_lambda_ee788166_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ExtraDataObjects_lambda_ee788166_helper_func_cdecl

// @f4 0x1400cafd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExtraDataObjects_lambda_16083640_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool ExtraDataObjects_lambda_16083640_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ExtraDataObjects_lambda_16083640_operator_call

// @f4 0x1400caff0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExtraDataObjects_lambda_16083640_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ExtraDataObjects_lambda_16083640_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_ExtraDataObjects_lambda_16083640_helper_func_cdecl

// @f4 0x1400cb060  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExtraDataObjects_lambda_e8b42530_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExtraDataObjects_lambda_e8b42530_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ExtraDataObjects_lambda_e8b42530_operator_call

// @f4 0x1400cb0b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ExtraDataObjects_lambda_e8b42530_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ExtraDataObjects_lambda_e8b42530_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ExtraDataObjects_lambda_e8b42530_helper_func_cdecl

// @f4 0x1400cb130  game/ai/AIProcess.h:1441
namespace ns_ExtraDataObjects_lambda_cd131225_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_cd131225_operator_call

// @f4 0x1400cb170  game/ai/AIProcess.h:1453
namespace ns_ExtraDataObjects_lambda_f4677c04_operator_call {
// Callback: runs BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add on the object the captured reference points at; returns 1 (continue).

struct CallbackTarget
{
	void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add();
};

struct CallbackContext
{
	uint32_t ExtraDataObjects_lambda_f4677c04_operator_call();

	CallbackTarget** target;  // 00
};

uint32_t CallbackContext::ExtraDataObjects_lambda_f4677c04_operator_call()
{
	(*target)->BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add();
	return BSContainer::Continue;
}
}   // namespace ns_ExtraDataObjects_lambda_f4677c04_operator_call

// @f4 0x1400cb1b0  game/ai/AIProcess.h:1441
namespace ns_ExtraDataObjects_lambda_d00f2751_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t ExtraDataObjects_lambda_d00f2751_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_ExtraDataObjects_lambda_d00f2751_operator_call

// @f4 0x1400cb3b0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_ExtraPowerLinks_Element_int {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned int u0;
	unsigned int u4;
};

unsigned int BSTArray_Add_ExtraPowerLinks_Element_int(Object* apThis, unsigned int aP0, unsigned int aP1)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 8);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)aP0;
	v1->u4 = (unsigned int)aP1;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_ExtraPowerLinks_Element_int

// @f4 0x1400cb420  bscore/BSTArray.inl:653
namespace ns_BSTArray_Add_MarkerUsedData {
// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class A1, class A2, class A3>
    uint32_t Add(A1 first, A2 second, A3 third);

private:
    // src: PC_PDB_2019
    template <class A1, class A2, class A3>
    void ConstructItems(uint32_t index, uint32_t count, A1 first, A2 second, A3 third);
};


// src: PC_PDB_2019 0x1400cb420
template <>
template <>
uint32_t BSTArray<MarkerUsedData, BSTArrayHeapAllocator>::Add<unsigned int, Actor*, float>(unsigned int first, Actor* second, float third)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(MarkerUsedData));
    if (index != 0xFFFFFFFF) {
        ConstructItems<unsigned int, Actor*, float>(index, 1, first, second, third);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_MarkerUsedData

// @f4 0x1400cb4b0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_ExtraLinkedRef {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

struct PairElement
{
    void* first;
    void* second;
};

struct PairArray : public BSTSmallArrayHeapAllocator<0x10>
{
    BSTArrayBase base;

    uint32_t BSTArray_Add_ExtraLinkedRef(void* first, void* second);
};

uint32_t PairArray::BSTArray_Add_ExtraLinkedRef(void* aP0, void* aP1)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x10> > functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(PairElement));
    if (index != 0xffffffff)
    {
        PairElement* element = &((PairElement*)GetData())[index];
        if (element)
        {
            element->first = aP0;
            element->second = aP1;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_ExtraLinkedRef

// @f4 0x1400cb540  bscore/BSTArray.inl:641
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_Add_TESFaction_char {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
	unsigned char u8;
	char pad09[0x7];
};

unsigned int BSTArray_FACTION_RANK_BSTArrayHeapAllocator_Add_TESFaction_char(Object* apThis, unsigned __int64 aP0, unsigned char aP1)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = aP0;
	v1->u8 = (unsigned char)((unsigned char)aP1);
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_Add_TESFaction_char

// @f4 0x1400cb640  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BGSKeyword_bool {
struct Elem
{
    Elem(void* a, bool b) : target(a), flag(b) {}

    void* target;       // 0x00
    bool flag;          // 0x08
};

class FlagArray : public BSTArrayHeapAllocator
{
public:
    uint32_t BSTArray_Add_BGSKeyword_bool(void* target, bool flag);

    BSTArrayBase base;      // 0x10
    Elem* items() { return (Elem*)data; }
};

uint32_t FlagArray::BSTArray_Add_BGSKeyword_bool(void* aP0, bool aP1)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t capacity = this->capacity;
    uint32_t index = base.AddUninitialized(functor, capacity, 0x10);
    if (index != 0xffffffff)
    {
        Elem* item = items() + index;
        new (item) Elem(aP0, aP1);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSKeyword_bool

// @f4 0x1400cb6b0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSPointerHandle_int {
// src: PC_PDB_2019 0x1400cb6b0

struct Handle {
    uint32_t raw;
    Handle(const Handle& other) : raw(other.raw) {}
};

struct Entry {
    Handle key;
    uint32_t value;

    Entry(Handle k, int v) : key(k), value(v) {}
};

class Container {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    static void Construct(Entry* p, Handle k, int v)
    {
        new (p) Entry(k, v);
    }

    uint32_t Add(Handle key, int value);
};

uint32_t Container::Add(Handle aP0, int aP1)
{
    uint32_t cap = allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Entry));
    if (index != -1) {
        Construct(static_cast<Entry*>(allocator.data) + index, aP0, aP1);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSPointerHandle_int

// @f4 0x1400cb720  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
// twin propagate: copied from matched 0x1400cb6b0 (byte-identical normalised body), references renamed positionally

// src: PC_PDB_2019 0x1400cb6b0

struct Handle {
    uint32_t raw;
    Handle(const Handle& other) : raw(other.raw) {}
};

struct Entry {
    Handle key;
    uint32_t value;

    Entry(Handle k, int v) : key(k), value(v) {}
};

class Container {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    static void Construct(Entry* p, Handle k, int v)
    {
        new (p) Entry(k, v);
    }

    uint32_t BSTArray_Add_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(Handle key, int value);
};

uint32_t Container::BSTArray_Add_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(Handle aP0, int aP1)
{
    uint32_t cap = allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Entry));
    if (index != -1) {
        Construct(static_cast<Entry*>(allocator.data) + index, aP0, aP1);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x1400cb790  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_IKeywordFormBase {
// Vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.  // src: PDB 1.10.155
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

struct TESObjectREFR;

// BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct KeywordFormArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// The allocator callback value passed to AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const void* vftable;
    KeywordFormArray* allocator;
};


// TESObjectREFR  // src: PDB 1.10.155
struct TESObjectREFR
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject;   // +0x20
    char pad30[0x20];
    IKeywordFormBase keywordForm;        // +0x50
};

// BSPointerHandleSmartPointer  // src: PDB 1.10.155
struct BSPointerHandleSmartPointer
{
    TESObjectREFR* m_pObject;
};

// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<...>>  // src: PDB 1.10.155
uint32_t BSTArray_Add_IKeywordFormBase(KeywordFormArray* this_, const BSPointerHandleSmartPointer& aP0)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    arFunctor.allocator = this_;
    uint32_t capacity = this_->capacity;
    uint32_t index = this_->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), capacity, 8);

    if (index != 0xFFFFFFFFu)
    {
        TESObjectREFR* pObject = aP0.m_pObject;
        if (pObject != nullptr)
            pObject->handleRefObject.IncRefCount();
        IKeywordFormBase const** slot =
            reinterpret_cast<IKeywordFormBase const**>(this_->data) + index;
        if (slot != nullptr)
            *slot = (pObject != nullptr) ? &pObject->keywordForm : nullptr;
        if (pObject != nullptr)
            pObject->handleRefObject.DecRefCount();
    }
    if (aP0.m_pObject != nullptr)
        aP0.m_pObject->handleRefObject.DecRefCount();
    return index;
}
}   // namespace ns_BSTArray_Add_IKeywordFormBase

// @f4 0x1400cb860  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_bool {
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
};
extern void BSTArrayInternal_SwapElements(void *apBuffer1, void *apBuffer2, void *apBufferTemp, unsigned int aiElemSize);

typedef BSTTuple<const BGSKeyword*, bool> KeywordEntry;
typedef int KeywordOrder(const KeywordEntry&, const KeywordEntry&);

template<class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, F&, unsigned, unsigned);

template<>
// src: PC_PDB_2019 0x1400cb860
unsigned ArrayPartitionRecursive(BSTArray<KeywordEntry, BSTArrayHeapAllocator>& arArray,
    KeywordOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const KeywordEntry& pivot = arArray[aiLowIndex];
    KeywordEntry temporary;
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], &temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], &temporary, sizeof(temporary));
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_bool

// @f4 0x1400cb950  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_ExtraLinkedRef {
class ExtraLinkedRef {
public:
    struct LinkedRef {
        BGSKeyword* keyword;
        TESObjectREFR* ref;
        bool operator>(const LinkedRef& pivot) const {
            return ref == pivot.ref ? keyword > pivot.keyword : ref > pivot.ref;
        }
    };
};
template<class T> struct ArrayQuickSortFunctor {
    bool operator()(const T& value, const T& pivot) const { return value > pivot; }
};
template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        void* heapStorage;
        unsigned char localStorage[Bytes];
    };
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned index) {
        return static_cast<T*>(local ? localStorage : heapStorage)[index];
    }
};

extern void BSTArrayInternal_SwapElements(void * apBuffer1, void * apBuffer2, void * apBufferTemp, unsigned int aiElemSize);
template<class Item, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<Item, Allocator>&, const Order&, unsigned, unsigned);

template<>
// src: PC_PDB_2019 0x1400cb950
unsigned ArrayPartitionRecursive(BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16>>& arArray,
                                 const ArrayQuickSortFunctor<ExtraLinkedRef::LinkedRef>& arFunctor,
                                 unsigned aiLowIndex, unsigned aiHighIndex) {
  typedef ExtraLinkedRef::LinkedRef Item;
  unsigned left = aiLowIndex;
  const Item &pivot = arArray[aiLowIndex];
  Item temporary;
  unsigned last = aiHighIndex;
  while (left < last) {
    while (left < last && arFunctor(arArray[last], pivot))
      --last;
    while (left < last && !arFunctor(arArray[left], pivot))
      ++left;
    if (left < last)
      BSTArrayInternal_SwapElements(&arArray[left], &arArray[last], &temporary,
                    sizeof(temporary));
  }
  BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[last], &temporary,
                sizeof(temporary));
  return last;
}
}   // namespace ns_ArrayPartitionRecursive_ExtraLinkedRef

// @f4 0x1400cbab0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_bool {
unsigned int ArrayPartitionRecursive_bool(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_bool(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_bool(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_bool(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_bool

// @f4 0x1400cbb40  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_ExtraLinkedRef {
// ArrayQuickSortRecursive_ExtraLinkedRef: sorts the items from index low to index high (inclusive) with a quicksort; ArrayPartitionRecursive_ExtraLinkedRef
// partitions the range and returns the pivot's index. The array and the comparison are private stand-ins.

class Comparison;

struct SortedArray
{
    uint32_t ArrayPartitionRecursive_ExtraLinkedRef(Comparison* comparison, uint32_t low, uint32_t high);
    void ArrayQuickSortRecursive_ExtraLinkedRef(Comparison* comparison, uint32_t low, uint32_t high);

    uint8_t unknown000[0x18];
    uint32_t size;
};

void SortedArray::ArrayQuickSortRecursive_ExtraLinkedRef(Comparison* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex)
    {
        uint32_t pivot = ArrayPartitionRecursive_ExtraLinkedRef(arFunctor, aiLowIndex, aiHighIndex);
        if (pivot != 0)
            ArrayQuickSortRecursive_ExtraLinkedRef(arFunctor, aiLowIndex, pivot - 1);
        if (pivot < size - 1)
            ArrayQuickSortRecursive_ExtraLinkedRef(arFunctor, pivot + 1, aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_ExtraLinkedRef

// @f4 0x1400cbbd0  bscore/BSCRC32.h:107
namespace ns_BSCRC32_CRC_BGSMaterialType_ExtraDataObjects {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSMaterialType_ExtraDataObjects: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSMaterialType_ExtraDataObjects(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BGSMaterialType_ExtraDataObjects

// @f4 0x1400cbbf0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSMaterialType_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BGSMaterialType_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BGSMaterialType_BSIntToType

// @f4 0x1400cbd00  bscore/bstarrayalg.inl:495
namespace ns_CompareArrays_BGSLocationRefType_ArrayEqualFunctor {

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};


template<class T, class F, class A, class B>
// src: PC_PDB_2019 0x1400cbd00
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray, const F& arFunctor) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef BSTArray<BGSLocationRefType*, BSTArrayHeapAllocator> LocationRefTypes;
template bool CompareArrays(const LocationRefTypes&, const LocationRefTypes&,
                            const ArrayEqualFunctor<BGSLocationRefType*, BGSLocationRefType*>&);
}   // namespace ns_CompareArrays_BGSLocationRefType_ArrayEqualFunctor

// @f4 0x1400cbd60  bscore/bstarrayalg.inl:511
namespace ns_CompareArrays_BGSLocationRefType {
// src: reasoned name
bool EqualQwordArrays(const BSTArrayHeapAllocator* arArray,
                      const BSTArrayHeapAllocator* arOtherArray)
{
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(arArray + 1)->size;
    if (reinterpret_cast<const BSTArrayBase*>(arOtherArray + 1)->size == count) {
        bool equal = true;
        for (uint32_t i = 0; i < count; ++i) {
            if (!equal)
                break;
            equal = static_cast<const uint64_t*>(arArray->data)[i] ==
                    static_cast<const uint64_t*>(arOtherArray->data)[i];
        }
        return equal;
    }
    return false;
}
}   // namespace ns_CompareArrays_BGSLocationRefType

// @f4 0x1400cbdc0  bscore/bstarrayalg.inl:495
namespace ns_CompareArrays_BSTTuple_BGSKeyword_bool_ArrayEqualFunctor {
class BGSKeyword;
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    bool operator==(const BSTTuple& other) const {
        return first == other.first && second == other.second;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class F, class A, class B>
// src: PC_PDB_2019 0x1400cbdc0
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray, const F& arFunctor) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef BSTTuple<const BGSKeyword*, bool> KeywordItem;
typedef BSTArray<KeywordItem, BSTArrayHeapAllocator> KeywordArray;
template bool CompareArrays<KeywordItem, ArrayEqualFunctor<KeywordItem, KeywordItem>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const KeywordArray&, const KeywordArray&, const ArrayEqualFunctor<KeywordItem, KeywordItem>&);
}   // namespace ns_CompareArrays_BSTTuple_BGSKeyword_bool_ArrayEqualFunctor

// @f4 0x1400cbe30  bscore/bstarrayalg.inl:511
namespace ns_CompareArrays_BSTTuple_BGSKeyword_bool {
class BGSKeyword;
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    bool operator==(const BSTTuple& other) const {
        return first == other.first && second == other.second;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class A, class B>
// src: PC_PDB_2019 0x1400cbe30
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arArray[i] == arOtherArray[i];
    }
    return equal;
}

typedef BSTTuple<const BGSKeyword*, bool> KeywordItem;
typedef BSTArray<KeywordItem, BSTArrayHeapAllocator> KeywordArray;
template bool CompareArrays<KeywordItem, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const KeywordArray&, const KeywordArray&);
}   // namespace ns_CompareArrays_BSTTuple_BGSKeyword_bool

// @f4 0x1400cbea0  bscore/bstarrayalg.inl:495
namespace ns_CompareArrays_ExtraLinkedRef_LinkedRef_ArrayEqualFunctor {

class ExtraLinkedRef {
public:
    struct LinkedRef {
        BGSKeyword* keyword;
        TESObjectREFR* ref;

        bool operator==(const LinkedRef& other) const {
            return keyword == other.keyword && ref == other.ref;
        }
    };
};

template<unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    const void* GetData() const { return capacity & 0x80000000u ? local : heap; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->GetData())[index];
    }
};


template<class T, class Compare, class LeftAllocator, class RightAllocator>
// src: PC_PDB_2019 0x1400cbea0
bool CompareArrays(const BSTArray<T, LeftAllocator>& arArray,
                   const BSTArray<T, RightAllocator>& arOtherArray, const Compare& arFunctor)
{
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef ExtraLinkedRef::LinkedRef Link;
typedef BSTArray<Link, BSTSmallArrayHeapAllocator<16> > Links;
template bool CompareArrays(const Links&, const Links&, const ArrayEqualFunctor<Link, Link>&);
}   // namespace ns_CompareArrays_ExtraLinkedRef_LinkedRef_ArrayEqualFunctor

// @f4 0x1400cbf20  bscore/bstarrayalg.inl:511
namespace ns_CompareArrays_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator {

class ExtraLinkedRef {
public:
    struct LinkedRef {
        BGSKeyword* keyword;
        TESObjectREFR* ref;

        bool operator==(const LinkedRef& other) const {
            return keyword == other.keyword && ref == other.ref;
        }
    };
};

template<unsigned Bytes>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    const void* GetData() const { return capacity & 0x80000000u ? local : heap; }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->GetData())[index];
    }
};

template<class T, class LeftAllocator, class RightAllocator>
// src: PC_PDB_2019 0x1400cbf20
bool CompareArrays(const BSTArray<T, LeftAllocator>& arArray,
                   const BSTArray<T, RightAllocator>& arOtherArray)
{
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arArray[i] == arOtherArray[i];
    }
    return equal;
}

typedef ExtraLinkedRef::LinkedRef Link;
typedef BSTArray<Link, BSTSmallArrayHeapAllocator<16> > Links;
template bool CompareArrays(const Links&, const Links&);
}   // namespace ns_CompareArrays_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator

// @f4 0x1400cbfa0  bscore/bstarrayalg.inl:495
// src: reasoned name
bool AreUInt32ArraysEqual(const BSTArrayHeapAllocator* left,
                          const BSTArrayHeapAllocator* right)
{
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(left + 1)->size;
    if (reinterpret_cast<const BSTArrayBase*>(right + 1)->size == count) {
        bool equal = true;
        for (uint32_t index = 0; index < count; ++index) {
            if (!equal)
                break;

            equal = static_cast<const uint32_t*>(left->data)[index] ==
                    static_cast<const uint32_t*>(right->data)[index];
        }
        return equal;
    }
    return false;
}

// @f4 0x1400cc000  bscore/bstarrayalg.inl:511
// src: reasoned name
bool EqualUInt32Arrays(const BSTArrayHeapAllocator* left, const BSTArrayHeapAllocator* right)
{
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(left + 1)->size;
    bool equal = false;

    if (reinterpret_cast<const BSTArrayBase*>(right + 1)->size == count) {
        equal = true;
        for (uint32_t i = 0; i < count && equal; ++i) {
            equal = static_cast<const uint32_t*>(left->data)[i] ==
                    static_cast<const uint32_t*>(right->data)[i];
        }
    }

    return equal;
}

// @f4 0x1400cc060  bscore/bstarrayalg.inl:495
namespace ns_CompareArrays_BGSObjectInstance_ArrayEqualFunctor {
class TESBoundObject;

class BGSObjectInstance {
public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;

    bool operator==(const BGSObjectInstance& other) const {
        return other.object == object && other.instanceData == instanceData;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class F, class A, class B>
// src: PC_PDB_2019 0x1400cc060
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray, const F& arFunctor) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> InstanceArray;
template bool CompareArrays<BGSObjectInstance, ArrayEqualFunctor<BGSObjectInstance, BGSObjectInstance>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const InstanceArray&, const InstanceArray&, const ArrayEqualFunctor<BGSObjectInstance, BGSObjectInstance>&);
}   // namespace ns_CompareArrays_BGSObjectInstance_ArrayEqualFunctor

// @f4 0x1400cc0d0  bscore/bstarrayalg.inl:511
namespace ns_CompareArrays_BGSObjectInstance {
class TESBoundObject;

class BGSObjectInstance {
public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;

    bool operator==(const BGSObjectInstance& other) const {
        return other.object == object && other.instanceData == instanceData;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class A, class B>
// src: PC_PDB_2019 0x1400cc0d0
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arArray[i] == arOtherArray[i];
    }
    return equal;
}

typedef BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> InstanceArray;
template bool CompareArrays<BGSObjectInstance, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const InstanceArray&, const InstanceArray&);
}   // namespace ns_CompareArrays_BGSObjectInstance

// @f4 0x1400cc140  bscore/bstarrayalg.inl:495
namespace ns_CompareArrays_ExtraAttachedArrows3D_DataItem_ArrayEqualFunctor {
class ExtraAttachedArrows3D {
public:
    class DataItem {
    public:
        void* arrow;
        void* attachment;
        void* sceneData;

        bool operator==(const DataItem& other) const {
            return arrow == other.arrow && attachment == other.attachment;
        }
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class F, class A, class B>
// src: PC_PDB_2019 0x1400cc140
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray, const F& arFunctor) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef ExtraAttachedArrows3D::DataItem ArrowItem;
typedef BSTArray<ArrowItem, BSTArrayHeapAllocator> ArrowArray;
template bool CompareArrays<ArrowItem, ArrayEqualFunctor<ArrowItem, ArrowItem>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const ArrowArray&, const ArrowArray&, const ArrayEqualFunctor<ArrowItem, ArrowItem>&);
}   // namespace ns_CompareArrays_ExtraAttachedArrows3D_DataItem_ArrayEqualFunctor

// @f4 0x1400cc1b0  bscore/bstarrayalg.inl:511
namespace ns_CompareArrays_ExtraAttachedArrows3D {
class ExtraAttachedArrows3D {
public:
    class DataItem {
    public:
        void* arrow;
        void* attachment;
        void* sceneData;

        bool operator==(const DataItem& other) const {
            return arrow == other.arrow && attachment == other.attachment;
        }
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class A, class B>
// src: PC_PDB_2019 0x1400cc1b0
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arArray[i] == arOtherArray[i];
    }
    return equal;
}

typedef ExtraAttachedArrows3D::DataItem ArrowItem;
typedef BSTArray<ArrowItem, BSTArrayHeapAllocator> ArrowArray;
template bool CompareArrays<ArrowItem, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const ArrowArray&, const ArrowArray&);
}   // namespace ns_CompareArrays_ExtraAttachedArrows3D

// @f4 0x1400cc580  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_BreakableFXManager {
// ForEachResult, the iterator and the Remove helpers below are reasoned names (only ConditionalRemove is from the symbols).
namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

namespace BreakableFXManager {
    // One playing effect. Only its size (0x28) is used here; the field meanings are not confirmed.
    struct ActiveFX {
        void* fx;
        void* owner;
        void* node;
        void* effect;
        void* sound;
    };
}

// Stand-in for the lambda type of the original call site (it has no name in source).
struct ActiveFXRemoveTest;
// The lambda's operator(): sets abDelete for an entry to remove, returns Stop to end the walk.
BSContainer::ForEachResult ExtraDataObjects_lambda_c0e18d65_operator_call(const ActiveFXRemoveTest* functor, BreakableFXManager::ActiveFX* item, bool& abDelete);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(BSTArray* array, uint32_t index) : ptr(array->size == 0 ? 0 : static_cast<T*>(array->data) + index) {}
        ~iterator() {}
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        T* ptr;
    };


    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t moveCount = count;
        if (size - index - count < count)
            moveCount = size - index - count;
        MoveItems(this->data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }

    void RemoveAt(uint32_t index, uint32_t count)
    {
        if (size == count) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

struct ActiveFXRemoveTest {
};

// src: PC_PDB_2019 0x1400cc580
template <>
template <>
void BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::ConditionalRemove<ActiveFXRemoveTest>(const ActiveFXRemoveTest& aFunctor, bool abRemoveFast)
{
    iterator it(this, 0);
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (it != iterator(this, size) && result == BSContainer::Continue) {
        bool bshouldDelete = false;
        result = ExtraDataObjects_lambda_c0e18d65_operator_call(&aFunctor, it.ptr, bshouldDelete);
        if (bshouldDelete) {
            uint32_t index;
            if (abRemoveFast) {
                index = (uint32_t)(it.ptr - static_cast<BreakableFXManager::ActiveFX*>(data));
                RemoveFast(index, 1);
                it = iterator(this, index);
            } else {
                index = (uint32_t)(it.ptr - static_cast<BreakableFXManager::ActiveFX*>(data));
                RemoveAt(index, 1);
                it = iterator(this, index);
            }
        } else {
            it.ptr++;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_BreakableFXManager

// @f4 0x1400ccd20  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFixedString_TESForm {
struct FixedString
{
    void* data;
    void* unk08;
};

void BSFixedString_ctor_2(void* destination, const FixedString* source);

struct Slot
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Slot* slots;
};

void BSTArray_ConstructItems_BSTTuple_TESForm(Owner* owner, uint32_t aiStartIndex, uint32_t aiCount, const FixedString* aP0)
{
    Slot* slot = (Slot*)((char*)owner->slots + ((uint64_t)aiStartIndex << 4));
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (slot != 0)
        {
            BSFixedString_ctor_2(slot, aP0);
            slot->unk08 = aP0->unk08;
        }
        ++slot;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSFixedString_TESForm

// @f4 0x1400cce20  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_SubGraphData_112 {
extern "C" void SubGraphData_ctor_BGSAnimationSubGraphDataSingleton_2(void* entry, const void* value);

// src: reasoned name
void ApplyValueToEntryRange(void* storage, uint32_t aiStartIndex, uint32_t aiCount, const void* aP0)
{
    if (*static_cast<const uint32_t*>(storage) & 0x80000000u)
        storage = static_cast<uint8_t*>(storage) + 8;
    else
        storage = *reinterpret_cast<void**>(static_cast<uint8_t*>(storage) + 8);

    uintptr_t entry = static_cast<uintptr_t>(aiStartIndex) * 0x70 +
                      reinterpret_cast<uintptr_t>(storage);
    if (aiCount)
    {
        size_t remaining = aiCount;
        do
        {
            if (entry)
                SubGraphData_ctor_BGSAnimationSubGraphDataSingleton_2(reinterpret_cast<void*>(entry), aP0);
            entry += 0x70;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_ConstructItems_SubGraphData_112

// @f4 0x1400ccef0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSStaticStringT_260_BSFixedString {
void* BSFixedString_QString(void* context);
void BSStringT_char_260_FixedLengthMemoryManagementPol_Set(void* item, void* arg, uint32_t flags);

struct Item118
{
    uint8_t unk000[0x108];
    void* unk108;
    uint32_t unk110;
    uint8_t unk114[4];
};

struct ItemTable
{
    uint64_t unk00;
    Item118* items;
};

void BSTArray_ConstructItems_BSStaticStringT(ItemTable* table, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    Item118* item = &table->items[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (item)
        {
            void* value = BSFixedString_QString(aP0);
            item->unk108 = 0;
            item->unk110 = 0;
            BSStringT_char_260_FixedLengthMemoryManagementPol_Set(item, value, 0);
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSStaticStringT_260_BSFixedString

// @f4 0x1400ccf70  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_ExtraDataObjects {
struct BSFixedString;
void BSFixedString_ctor_2(BSFixedString* string, const BSFixedString* source) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString(const BSFixedString& other) throw() { BSFixedString_ctor_2(this, &other); }

    void* data;
};

// Two strings that belong together.
struct StringPair {
    StringPair(const BSFixedString& first, const BSFixedString& second) throw() : first(first), second(second) {}

    BSFixedString first;
    BSFixedString second;
};

struct StringPairArray {
    void BSTArray_ConstructItems_ExtraDataObjects(uint32_t start, uint32_t count, const BSFixedString& first, const BSFixedString& second);

    StringPair* data;
};

// Builds `count` elements starting at index `start`, each as a copy of the two strings.
void StringPairArray::BSTArray_ConstructItems_ExtraDataObjects(uint32_t aiStartIndex, uint32_t aiCount, const BSFixedString& aP0,
                                    const BSFixedString& aP1)
{
    StringPair* elements = &data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i) {
        new (&elements[i]) StringPair(aP0, aP1);
    }
}
}   // namespace ns_BSTArray_ConstructItems_ExtraDataObjects

// @f4 0x1400cd2e0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_bool {
class BGSKeyword;

// A keyword and a flag.  src: PC_PDB_2019 0x1400cd2e0 (BSTTuple<const BGSKeyword*, bool>)
struct Unknown_Tuple {
    Unknown_Tuple(const Unknown_Tuple& other) : first(other.first), second(other.second) {}
    Unknown_Tuple& operator=(const Unknown_Tuple& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    const BGSKeyword* first;
    bool second;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Tuple* item) : item(item) {}
    Unknown_Tuple& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Tuple* item;
};

// A BSTArray of the tuples on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin() const
    {
        Unknown_Tuple* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Tuple*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        Unknown_Tuple* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Tuple*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    Unknown_Tuple& operator[](uint32_t index) { return static_cast<Unknown_Tuple*>(data)[index]; }
    bool BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_SetSize(uint32_t auiSize);

    // Copies every tuple of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_bool(Unknown_Array& arDestArray) const;
};

bool Unknown_Array::BSTArray_CopyTo_bool(Unknown_Array& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        arDestArray.BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_SetSize(size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown_Tuple))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown_Tuple));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown_Tuple(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_bool

// @f4 0x1400cd480  bscore/BSTObjectArena.h:259
namespace ns_BSTObjectArena_CopyTo_SubgraphHandle {
// src: PC_PDB_2019 (SubgraphHandle: one 64-bit handle)
struct SubgraphHandle
{
    // Q14: a user copy assignment (same effect as the implicit one); the implicit one gives the index
    // zero-extension after the buffer select instead of before it.
    SubgraphHandle& operator=(const SubgraphHandle& arRHS)
    {
        uiHandle = arRHS.uiHandle;
        return *this;
    }

    uint64_t uiHandle;
};


// A heap allocator with a local buffer of N bytes, used until the array outgrows it (top bit of the size).
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? cLocalBuffer : pHeapBuffer; }
    uint32_t QAllocSize() const { return uiAllocSize & 0x7FFFFFFF; }

    uint32_t uiAllocSize;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    // Grows the buffer to hold auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        const uint32_t uiCapacity = this->QAllocSize();
        return uiCapacity >= auiCount || BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, auiCount, sizeof(T));
    }
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(const T* apCurrent, const Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++()
        {
            const T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrent; }
        const T* pCurrent;
        const Page* pPage;
    };

    const_iterator end() const
    {
        const T* p = reinterpret_cast<const T*>(pCurrAddPos);
        if (pCurr) {
            if (p >= pCurr->aItems + N && pCurr->pNext)
                p = pCurr->pNext->aItems;
        }
        return const_iterator(p, 0);
    }

    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    template <class A>
    bool CopyTo(BSTArray<T, A>& arDestArray) const;

    Page* pHead;          // +08
    Page** ppTail;        // +10
    Page* pCurr;          // +18
    Page* pAvail;         // +20
    char* pCurrAddPos;    // +28
    char* pCurrHeadPos;   // +30
    unsigned int Size;    // +38
};

// src: PC_PDB_2019 0x1400cd480
template <>
template <>
bool BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTSmallArrayHeapAllocator<8> >(BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<8> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= Size)
    {
        uint32_t uiIndex = 0;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
            arDestArray[uiIndex++] = *kIter;
        arDestArray.SetSize(Size);
        bResult = true;
    }
    else if (arDestArray.Reserve(Size))
    {
        uint32_t uiIndex = 0;
        const uint32_t uiDestSize = arDestArray.size;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
        {
            if (uiIndex < uiDestSize)
                arDestArray[uiIndex++] = *kIter;
            else
                arDestArray.Add(*kIter);
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSTObjectArena_CopyTo_SubgraphHandle

// @f4 0x1400cdb50  bscore/bstarrayalg.h:197
namespace ns_Find_DismemberedLimb {
struct Elem { char pad[0x24]; uint8_t f24; };
uint32_t Find_DismemberedLimb(char* arArray, uint32_t* arValue, uint32_t aiStartIndex)
{
    uint32_t size = *(uint32_t*)(arArray + 0x10);
    uint32_t idx = 0xffffffff;
    for (uint32_t i = aiStartIndex; i < size; ++i) {
        if (idx != 0xffffffff) break;
        Elem* e = (Elem*)((void**)(*(void**)arArray))[i];
        if (e && e->f24 == *arValue) idx = i;
    }
    return idx;
}
}   // namespace ns_Find_DismemberedLimb

// @f4 0x1400cdba0  bscore/bstarrayalg.h:197
namespace ns_Find_TESQuest_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESQuest_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuest_ArrayEqualFunctor

// @f4 0x1400cdbf0  bscore/bstarrayalg.h:220
namespace ns_Find_TESQuest_BSTArrayHeapAllocator_TESQuest {
struct TESQuest;  // TESQuest

// BSTArray<TESQuest*, BSTArrayHeapAllocator>
struct TESQuestPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESQuest_BSTArrayHeapAllocator_TESQuest(TESQuestPtrArray& arArray, TESQuest*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESQuest**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuest_BSTArrayHeapAllocator_TESQuest

// @f4 0x1400cdcc0  bscore/bstarrayalg.h:197
namespace ns_Find_ExtraGuardedRefData_GuardInfo_bool {
typedef bool (*ArrayElementPredicate)(const void* element, const void* key);

// src: reasoned name; finds the first matching 24-byte element at or after the starting index.
uint32_t FindArrayElementIndex(const BSTArrayHeapAllocator* arArray, const void* arValue,
                               uint32_t aiStartIndex, const ArrayElementPredicate* arFunctor)
{
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(arArray + 1)->size;
    uint32_t match = UINT32_MAX;

    for (uint32_t index = aiStartIndex; index < count && match == UINT32_MAX; ++index) {
        const unsigned char* elements = static_cast<const unsigned char*>(arArray->data);
        if ((*arFunctor)(elements + static_cast<size_t>(index) * 24, arValue)) {
            match = index;
        }
    }

    return match;
}
}   // namespace ns_Find_ExtraGuardedRefData_GuardInfo_bool

// @f4 0x1400cdd30  bscore/bstarrayalg.h:197
namespace ns_Find_ExtraGuardedRefData_GuardInfo_ArrayEqualFunctor {
struct GuardInfo { uint32_t a; char p[4]; void* b; uint8_t c; char q[7]; };
uint32_t Find_ExtraGuardedRefData_GuardInfo_ArrayEqualFunctor(char* arArray, GuardInfo* arValue, uint32_t aiStartIndex)
{
    uint32_t size = *(uint32_t*)(arArray + 0x10);
    uint32_t idx = 0xffffffff;
    for (uint32_t i = aiStartIndex; i < size; ++i) {
        if (idx != 0xffffffff) break;
        GuardInfo* e = &((GuardInfo*)(*(void**)arArray))[i];
        if (e->a == arValue->a && e->b == arValue->b && e->c == arValue->c) idx = i;
    }
    return idx;
}
}   // namespace ns_Find_ExtraGuardedRefData_GuardInfo_ArrayEqualFunctor

// @f4 0x1400cdd90  bscore/bstarrayalg.h:220
namespace ns_Find_ExtraGuardedRefData_GuardInfo_BSTArray {
struct GuardInfo { uint32_t a; char p[4]; void* b; uint8_t c; char q[7]; };
uint32_t Find_ExtraGuardedRefData_GuardInfo_BSTArray(char* arArray, GuardInfo* arValue)
{
    uint32_t size = *(uint32_t*)(arArray + 0x10);
    uint32_t idx = 0xffffffff;
    for (uint32_t i = 0; i < size; ++i) {
        if (idx != 0xffffffff) break;
        GuardInfo* e = &((GuardInfo*)(*(void**)arArray))[i];
        if (e->a == arValue->a && e->b == arValue->b && e->c == arValue->c) idx = i;
    }
    return idx;
}
}   // namespace ns_Find_ExtraGuardedRefData_GuardInfo_BSTArray

// @f4 0x1400cddf0  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_BGSKeyword_bool_ExtraDataObjects {
class BGSKeyword;

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* QData() const { return static_cast<const T*>(this->data); }
    uint32_t QSize() const { return this->size; }
};

// Binary search of a sorted array: the index of an element equal to arValue, otherwise the index of the first
// element greater than arValue. The result doubles as the found index while the search runs.
// src: PC_PDB_2019 0x1400cddf0
template <class T, class Functor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& arValue, Functor& arFunctor);

typedef BSTTuple<const BGSKeyword*, bool> KwTuple;
typedef int (&KwCompare)(const KwTuple&, const KwTuple&);

template <>
unsigned int FindFirstGreaterEqualSorted<KwTuple, int(const KwTuple&, const KwTuple&), BSTArrayHeapAllocator, KwTuple>(
    const BSTArray<KwTuple, BSTArrayHeapAllocator>& arArray, const KwTuple& arValue, int (&arFunctor)(const KwTuple&, const KwTuple&))
{
    unsigned int uiResult = (unsigned int)-1;
    int iLow = 0;
    if (arArray.QSize() == 0) {
        uiResult = iLow;
    } else {
        int iHigh = arArray.QSize() - 1;
        while (iLow <= iHigh && uiResult == (unsigned int)-1) {
            unsigned int uiMid = iLow + ((iHigh - iLow) >> 1);
            int iCmp = arFunctor(arValue, arArray.QData()[uiMid]);
            if (iCmp > 0) {
                iLow = uiMid + 1;
            } else if (iCmp < 0) {
                iHigh = uiMid - 1;
            } else {
                uiResult = uiMid;
            }
        }
        if (uiResult == (unsigned int)-1) {
            uiResult = iLow;
        }
    }
    return uiResult;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_BGSKeyword_bool_ExtraDataObjects

// @f4 0x1400cde90  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_BGSKeyword_bool_ExtraDataObjects_2 {
class BGSKeyword;

// src: PC_PDB_2019 BSTTuple<BGSKeyword const *,bool>
template <class FirstType, class SecondType>
struct BSTTuple {
    FirstType First;
    SecondType Second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

typedef BSTTuple<const BGSKeyword*, bool> KeywordFlag;
typedef int CompareKeywordFlags(const KeywordFlag&, const KeywordFlag&);

// src: PC_PDB_2019 0x1400cde90
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted<KeywordFlag, CompareKeywordFlags, BSTArrayHeapAllocator, KeywordFlag>(
    const BSTArray<KeywordFlag, BSTArrayHeapAllocator>& arArray,
    const KeywordFlag& arValue, CompareKeywordFlags& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_BGSKeyword_bool_ExtraDataObjects_2

// @f4 0x1400cdf30  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_BGSKeyword_bool_ExtraDataObjects_3 {
class BGSKeyword;

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    T* pData;
    unsigned int uiCapacity;
    uint8_t pad0[4];
    unsigned int uiSize;

    unsigned int size() const { return uiSize; }
    const T& operator[](unsigned int auiIndex) const { return pData[auiIndex]; }
};

// src: PC_PDB_2019 0x1400cdf30
unsigned int FindFirstGreaterEqualSorted_BSTTuple_BGSKeyword_bool_ExtraDataObjects_2(
    const BSTArray<BSTTuple<const BGSKeyword*, bool>, BSTArrayHeapAllocator>& arArray,
    const BGSKeyword* const& arValue,
    int (&arFunctor)(const BGSKeyword*, const BSTTuple<const BGSKeyword*, bool>&),
    bool& arbFoundExact)
{
    int iFound = -1;
    arbFoundExact = false;

    if (arArray.size() == 0) {
        iFound = 0;
    } else {
        int iLow = 0;
        int iHigh = static_cast<int>(arArray.size()) - 1;

        while (iLow <= iHigh && iFound == -1) {
            int iMid = ((iHigh - iLow) >> 1) + iLow;
            int iComp = arFunctor(arValue, arArray[static_cast<unsigned int>(iMid)]);
            if (iComp > 0) {
                iLow = iMid + 1;
            } else if (iComp < 0) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        }

        if (iFound == -1) {
            iFound = iLow;
        }
    }

    return static_cast<unsigned int>(iFound);
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_BGSKeyword_bool_ExtraDataObjects_3

// @f4 0x1400cdfd0  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_BGSRefAliasInstanceData {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        const T* elements = static_cast<const T*>(this->data);
        return *(index + elements);
    }
};

class TESQuest;
class BGSRefAlias;
class TESPackage;

// src: PC_PDB_2019 BGSRefAliasInstanceData
struct BGSRefAliasInstanceData {
    TESQuest* pQuest;
    const BGSRefAlias* pAlias;
    const BSTArray<TESPackage*, BSTArrayHeapAllocator>* pInstancedPackagesA;
};

typedef int CompareAliasInstanceData(const BGSRefAliasInstanceData&, const BGSRefAliasInstanceData&);

// src: PC_PDB_2019 0x1400cdfd0
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted<BGSRefAliasInstanceData, CompareAliasInstanceData,
    BSTArrayHeapAllocator, BGSRefAliasInstanceData>(
    const BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>& arArray,
    const BGSRefAliasInstanceData& arValue, CompareAliasInstanceData& arFunctor) {
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            unsigned int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BGSRefAliasInstanceData

// @f4 0x1400ce070  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BGSRefAliasInstanceData_int_bool {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        const T* elements = static_cast<const T*>(this->data);
        return *(index + elements);
    }
};

class ActorValueInfo;

namespace BGSBodyPartDefs {
enum LIMB_ENUM : int;
}

class Explosion {
public:
    // src: PC_PDB_2019 Explosion::ExplodedLimb
    struct ExplodedLimb {
        BGSBodyPartDefs::LIMB_ENUM eLimb;
        const ActorValueInfo* pLimbCondition;
        float fDistance;
    };
};

typedef int CompareExplodedLimbs(const Explosion::ExplodedLimb&, const Explosion::ExplodedLimb&);

// src: PC_PDB_2019 0x1400ce070
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted<Explosion::ExplodedLimb, CompareExplodedLimbs,
    BSTArrayHeapAllocator, Explosion::ExplodedLimb>(
    const BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>& arArray,
    const Explosion::ExplodedLimb& arValue, CompareExplodedLimbs& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            unsigned int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BGSRefAliasInstanceData_int_bool

// @f4 0x1400ce110  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_04931961 {
extern "C" void AnimationClipDataSingleton_QueueSubgraphAndOffsetData(void* manager, void** item, void* value);

extern "C" void* BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton;

class ItemList
{
public:
    uint8_t unknown000[0x8];
    void** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

class Value
{
public:
    uint8_t unknown000[0x18];
    void* unknown018;
};

uint32_t BSTArray_ForEach_lambda_04931961(ItemList* list, Value* const& functor)
{
    void** begin = list->count == 0 ? 0 : list->items;
    void** end = list->count == 0 ? 0 : list->items + list->count;
    for (void** item = begin; item != end; ++item)
    {
        AnimationClipDataSingleton_QueueSubgraphAndOffsetData(BSTSingletonSDMBase_pinstanceS_AnimationClipDataSingleton, item, functor->unknown018);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_04931961

// @f4 0x1400ce190  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_BreakableFXManager {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }
    void Deallocate(void* apObject, bool abAligned);
protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);
};

class BSMagicShaderParticles
{
public:
    void Remove();
    ~BSMagicShaderParticles();
};

struct Element
{
    BSMagicShaderParticles* p; // +0x00
    char pad008[0x20];         // total 0x28
};

struct ElementArray
{
    Element* data;     // +0x00
    void* pad008;
    uint32_t count;    // +0x10

    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }
};

int BSTArray_ForEach_BreakableFXManager(ElementArray* self)
{
    Element* it = self->begin();
    Element* end = self->end();
    while (it != end) {
        BSMagicShaderParticles* p = it->p;
        p->Remove();
        BSMagicShaderParticles* doomed = it->p;
        if (doomed) {
            doomed->~BSMagicShaderParticles();
            MemoryManager::GetSingleton().Deallocate(doomed, false);
        }
        ++it;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_BreakableFXManager

// @f4 0x1400ce230  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_4842ca24 {
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefrHandle;

// src: PC_PDB_2019 0x140411410 (TESObjectREFR::GetHandle)
RefrHandle* TESObjectREFR_GetHandle(TESObjectREFR* reference, RefrHandle* result) throw(); // Q14: The handle query does not throw.

// src: RTTI
class RefrInteraction
{
public:
    virtual ~RefrInteraction() throw();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    long DecRefCount() { return _InterlockedDecrement(&refCount); }
    void Destroy() { delete this; }

    // src: reasoned accessor for the interaction target handle.
    RefrHandle GetTarget() const { return targetHandle; }

    // src: reasoned from the actor and target reference handles.
    long refCount;
    RefrHandle actorHandle;
    RefrHandle targetHandle;
};

// src: PC_PDB_2019 smart pointer specialization for RefrInteraction.
template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class RefCountPolicy> class BSTSmartPointer;

template<>
class BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            other.pPtr->IncRefCount();
    }

    ~BSTSmartPointer()
    {
        if (pPtr && pPtr->DecRefCount() == 0)
            pPtr->Destroy();
    }

    bool operator!() const { return pPtr == nullptr; }
    RefrInteraction* operator->() const { return pPtr; }

    RefrInteraction* pPtr;
};

typedef BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> InteractionPtr;
typedef BSTArray<InteractionPtr, BSTArrayHeapAllocator> InteractionArray;

// src: PC_PDB_2019 enum name, with values inferred from traversal.
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// src: PC_PDB_2019 iterator type name.
template<class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* element = nullptr) : element(element) {}

    bool operator!=(const T* finish) const { return element != finish; }
    T& operator*() const { return *element; }
    BSTArrayIterator& operator++()
    {
        ++element;
        return *this;
    }

private:
    T* element;
};

typedef BSTArrayIterator<InteractionPtr> InteractionIterator;

// src: reasoned names for the array's first and past-the-end iterators.
inline InteractionIterator begin(InteractionArray& interactions)
{
    InteractionPtr* first;
    if (!interactions.size)
        first = nullptr;
    else
        first = static_cast<InteractionPtr*>(interactions.data);
    return InteractionIterator(first);
}

inline const InteractionPtr* end(InteractionArray& interactions)
{
    if (!interactions.size)
        return nullptr;
    return static_cast<InteractionPtr*>(interactions.data) + interactions.size;
}

// src: reasoned comparison of encoded reference handles.
inline bool operator!=(const RefrHandle& left, const RefrHandle& right)
{
    return left.iBits != right.iBits;
}

// src: PC_PDB_2019 closure name, with captures inferred from the target check.
struct lambda_4842ca247b187856c2181cd44d8d30bd
{
    TESObjectREFR*& target;
    bool& allTargetsMatch;

    BSContainer::ForEachResult operator()(RefrInteraction* interaction) const
    {
        RefrHandle handle;
        if (!interaction || interaction->GetTarget() != *TESObjectREFR_GetHandle(target, &handle))
            allTargetsMatch = false;
        return allTargetsMatch ? BSContainer::Continue : BSContainer::Stop;
    }
};

// src: reasoned name for the retained interaction in one callback.
class RetainedInteraction
{
public:
    RetainedInteraction(RefrInteraction*& entry, const InteractionPtr& source) : entry(entry)
    {
        entry = source.pPtr;
        if (source.pPtr)
            source.pPtr->IncRefCount();
    }

    ~RetainedInteraction()
    {
        if (entry && entry->DecRefCount() == 0)
            entry->Destroy();
    }

private:
    RefrInteraction*& entry;
};

// src: PC_PDB_2019 0x1400ce230
BSContainer::ForEachResult BSTArray_ForEach_lambda_4842ca24(
    InteractionArray* interactions, const lambda_4842ca247b187856c2181cd44d8d30bd& functor)
{
    RefrInteraction* interaction;
    // Q14: Retain the iterator temporary through the traversal.
    InteractionIterator&& current = begin(*interactions);
    const InteractionPtr* const finish = end(*interactions);
    if (current != finish)
    {
        BSContainer::ForEachResult result;
        do
        {
            {
                RetainedInteraction retained(interaction, *current);
                result = functor(interaction);
            }
            if (result != BSContainer::Continue)
                break;
            ++current;
        } while (current != finish);
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_4842ca24

// @f4 0x1400ce340  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_BSMagicShaderParticles {
extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, bool);
void BSMagicShaderParticles_Remove(void*);
void BSMagicShaderParticles_dtor(void*);
}

struct Functor {};

class Array
{
public:
    int BSTArray_ForEach_BSMagicShaderParticles(const Functor& functor);

    uint32_t flags;
    uint8_t pad4[0x4];
    void* data;
    uint8_t pad10[0x20];
    uint32_t count;
};

int Array::BSTArray_ForEach_BSMagicShaderParticles(const Functor& functor)
{
    (void)functor;

    uint8_t* begin;
    if (count == 0)
        begin = 0;
    else if ((flags & 0x80000000u) != 0)
        begin = (uint8_t*)this + 8;
    else
        begin = (uint8_t*)data;

    uint8_t* end = 0;
    if (count != 0)
    {
        uint8_t* base;
        if ((flags & 0x80000000u) != 0)
            base = (uint8_t*)this + 8;
        else
            base = (uint8_t*)data;
        end = base + (uint64_t)count * 8;
    }

    if (begin != end)
    {
        uint8_t* current = begin;
        do
        {
            void* particle = *(void**)current;
            if (particle != 0)
            {
                BSMagicShaderParticles_Remove(particle);
                BSMagicShaderParticles_dtor(particle);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, particle, false);
            }
            current += 8;
        } while (current != end);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_BSMagicShaderParticles

// @f4 0x1400ce400  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BGSRefAliasInstanceData {
struct Record;

struct RecordEntry
{
    uint64_t key;
    Record* record;
    uint64_t attributes;
};

struct RecordArray
{
    RecordEntry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    const RecordEntry* Begin() const
    {
        const RecordEntry* entry = 0;
        if (count)
            entry = entries;
        return entry;
    }

    const RecordEntry* End() const
    {
        const RecordEntry* end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

enum VisitResult
{
    ContinueVisit = 1
};

class IAliasFunctor
{
public:
    virtual ~IAliasFunctor();
    virtual VisitResult Visit(Record* record);
};

struct AliasInstanceDataTranslator
{
    IAliasFunctor* rkFunctor;
};

VisitResult BSTArray_ForEach_BGSRefAliasInstanceData(const RecordArray* records, const AliasInstanceDataTranslator& functor)
{
    const RecordEntry* entry = records->Begin();
    const RecordEntry* end = records->End();

    if (entry != end)
    {
        VisitResult result;
        do
        {
            if (entry->record)
            {
                VisitResult callbackResult = functor.rkFunctor->Visit(entry->record);
                result = callbackResult;
                if (callbackResult != ContinueVisit)
                    return callbackResult;
            }
            else
            {
                result = ContinueVisit;
            }
            ++entry;
        }
        while (entry != end);
        return result;
    }

    return ContinueVisit;
}
}   // namespace ns_BSTArray_ForEach_BGSRefAliasInstanceData

// @f4 0x1400ce490  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_ExtraAttachedArrows3D {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A scene graph object.  src: RTTI

// The arrows stuck in a reference.  src: RTTI
class ExtraAttachedArrows3D {
public:
    // One arrow.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct DataItem {
        // ExtraAttachedArrows3D::DataItem::FinishLoadGame  // src: modding community (Buffout 4 PDB)
        void FinishLoadGame(NiAVObject* root);

        uint8_t storage[0x18];
    };
};

// Finishes loading each arrow, attached to the reference's 3D.  src: modding community (Buffout 4 PDB, name); layout
// src: reasoned
struct DataItemTraversalFunctor {
    BSContainer::ForEachResult operator()(ExtraAttachedArrows3D::DataItem& item)
    {
        item.FinishLoadGame(root);
        return BSContainer::kContinue;
    }

    NiAVObject* root;
};

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<ExtraAttachedArrows3D::DataItem, BSTArrayHeapAllocator>::ForEach<DataItemTraversalFunctor>(DataItemTraversalFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (ExtraAttachedArrows3D::DataItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_ExtraAttachedArrows3D

// @f4 0x1400ce4f0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_41d616da {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int ExtraDataObjects_lambda_41d616da_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && ExtraDataObjects_lambda_41d616da_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_41d616da

// @f4 0x1400ce560  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_a9e2bb6b {
// TESDataHandler::ForEachFormOfType<lambda> (0x1400ce560): collects the qualifying animation subgraphs of every race.

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* pItem;
    };

    const_iterator begin() const { const T* p = 0; if (size) p = static_cast<const T*>(data); return const_iterator(p); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (*it && !arFunctor(*it))
                break;
        }
    }
};

class TESRace;
class IKeywordFormBase;

template <class T>
class BSScrapArray
{
public:
    char cData[0x20];
};

namespace BGSAnimationSubGraphDataSingleton
{
    enum Role {};
}

namespace InteractionUtils
{
    bool CollectQualifyingSubgraphsForRace(const TESRace& arRace, BGSAnimationSubGraphDataSingleton::Role aeRole, bool abFemale,
                                           const IKeywordFormBase* apKeywords, const BSScrapArray<const IKeywordFormBase*>& arKeywords,
                                           BSScrapArray<SubgraphIdentifier>& arSubgraphs);
}

class TESDataHandler
{
public:
    char cPad00[0x68];
    BSTArray<TESForm*> FormArrayA[159];   // 68
};

// The lambda: collects the qualifying subgraphs of each race (and of its female, for playable races).
struct CollectRaceSubgraphsLambda
{
    const BSScrapArray<const IKeywordFormBase*>& rKeywords;
    BSScrapArray<SubgraphIdentifier>& rSubgraphs;

    __forceinline bool operator()(TESForm* apForm) const
    {
        if (apForm->cFormType == 0x11)
        {
            const TESRace& rRace = *reinterpret_cast<const TESRace*>(apForm);
            InteractionUtils::CollectQualifyingSubgraphsForRace(rRace, BGSAnimationSubGraphDataSingleton::Role(2), false, 0, rKeywords, rSubgraphs);
            if (apForm->GetPlayable(0))
                InteractionUtils::CollectQualifyingSubgraphsForRace(rRace, BGSAnimationSubGraphDataSingleton::Role(2), true, 0, rKeywords, rSubgraphs);
        }
        return true;
    }
};

// src: PC_PDB_2019 0x1400ce560 (TESDataHandler::ForEachFormOfType<lambda>)
void TESDataHandler_ForEachFormOfType_lambda_a9e2bb6b(TESDataHandler* apThis, ENUM_FORM_ID aeType, const CollectRaceSubgraphsLambda& arFunc)
{
    apThis->FormArrayA[aeType].ForEach(arFunc);
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_a9e2bb6b

// @f4 0x1400ce630  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_16ee2c42 {
struct BGSSaveGameBuffer;

// src: PDB 1.10.155 - BGSSaveGameBuffer::SaveString
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* aBuffer, const char* aString, bool a_bHash);
// src: PDB 1.10.155 - BGSSaveGameBuffer::ExpandBuffer
void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* aBuffer, unsigned int aSize);
// src: PDB 1.10.155 - BSFixedString::QString
const char* BSFixedString_QString(const BSFixedString* aString);

// src: PDB 1.10.155 - BGSSaveGameBuffer: the growable buffer a save writes its records into.
struct BGSSaveGameBuffer
{
	void** __vftable;              // 00
	char* pBuffer;                 // 08
	unsigned int iBufferSize;      // 10
	unsigned int iBufferPosition;  // 14

	void SaveString(const char* aString)
	{
		BGSSaveGameBuffer_SaveString(this, aString, false);
	}

	template <class T>
	void Write(T aValue)
	{
		unsigned int uiPosition = iBufferPosition + sizeof(T);
		if (uiPosition > iBufferSize)
			BGSSaveGameBuffer_ExpandBuffer(this, uiPosition);
		*reinterpret_cast<T*>(&pBuffer[iBufferPosition]) = aValue;
		iBufferPosition = uiPosition;
	}
};

// src: PDB 1.10.155 - ExtraAnimSounds::SoundData: the sound one node name maps to.
struct SoundData
{
	unsigned int refCount;      // 00
	unsigned int pad04;         // 04
	BSFixedString NodeName;     // 08
	unsigned int DescriptorID;  // 10
};

// src: PDB 1.10.155 - BSTScatterTableEntry<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData>, ...>
struct ScatterEntry
{
	BSFixedString Key;      // 00
	SoundData* pValue;      // 08
	ScatterEntry* pNext;    // 10
};

// The value reaches Write through a forwarder so that its own load stays where the
// buffer reads put it.  // Q14: declared shaping
template <class T>
static void WriteValue(BGSSaveGameBuffer* aBuffer, const volatile T& aValue)
{
	aBuffer->Write(aValue);
}

// src: PDB 1.10.155 - the functor ExtraAnimSounds::SaveGame hands to ForEach.
class SaveSoundDataFunctor
{
public:
	BGSSaveGameBuffer** apSaveGameBuffer;   // 00

	void operator()(const ScatterEntry& aEntry) const
	{
		(*apSaveGameBuffer)->SaveString(BSFixedString_QString(&aEntry.Key));
		(*apSaveGameBuffer)->SaveString(BSFixedString_QString(&aEntry.pValue->NodeName));
		WriteValue(*apSaveGameBuffer, aEntry.pValue->DescriptorID);
	}
};

// src: PDB 1.10.155 - BSTScatterTableKernel<...>: slot count, free-slot bookkeeping and terminator.
class ScatterTableKernel
{
public:
	unsigned char gap0;         // 00
	unsigned int uiSize;        // 04
	unsigned int uiFree;        // 08
	unsigned int uiLastFree;    // 0C
	ScatterEntry* pTerminator;  // 10
};

// src: PDB 1.10.155 - BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<ExtraAnimSounds::SoundData>, ...> >
class SoundDataTable : public ScatterTableKernel
{
public:
	// src: PC_PDB_2019 0x1400ce630 - ForEachImpl
	void BSTScatterTableBase_ForEachImpl_lambda_16ee2c42(const SaveSoundDataFunctor& aFunctor) const;

	unsigned char gap18[8];   // 18  the table's allocator base
	ScatterEntry* pTable;     // 20
};

// A reading position over the slot array: the slot reached and the end of the array.
struct ScatterCursor
{
	ScatterEntry* entry;   // 00
	ScatterEntry* stop;    // 08

	ScatterCursor() : entry(nullptr), stop(nullptr) {}

	void seek()
	{
		while (keepSeeking(entry, stop))
			++entry;
	}

private:
	static bool keepSeeking(ScatterEntry* current, ScatterEntry* stop)
	{
		return current < stop && current->pNext == nullptr;
	}
};

static ScatterCursor tableBegin(const SoundDataTable* table)
{
	ScatterEntry* entries = table->pTable;
	ScatterCursor it;
	if (entries != nullptr) {
		it.entry = entries;
		it.stop = entries + table->uiSize;
		it.seek();
	}
	return it;
}

static ScatterCursor tableEnd(const SoundDataTable* table)
{
	ScatterEntry* entries = table->pTable;
	ScatterCursor it;
	if (entries != nullptr) {
		it.entry = entries + table->uiSize;
		it.stop = it.entry;
	}
	return it;
}

// src: PC_PDB_2019 0x1400ce630 - BSTScatterTableBase<...>::ForEachImpl<<lambda_16ee2c427cd40dc5fd65c8f5d03528f0> >
void SoundDataTable::BSTScatterTableBase_ForEachImpl_lambda_16ee2c42(const SaveSoundDataFunctor& aFunctor) const
{
	ScatterCursor current = tableBegin(this);
	ScatterCursor last = tableEnd(this);
	for (;;)
	{
		if (current.entry == last.entry)
			break;
		aFunctor(*current.entry);
		do
		{
			++current.entry;
		} while (current.entry < current.stop && current.entry->pNext == nullptr);
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_16ee2c42

// @f4 0x1400ce750  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_59bfd909 {
int ExtraDataObjects_lambda_59bfd909_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_59bfd909(Table* table, void* aFunctor)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = ExtraDataObjects_lambda_59bfd909_operator_call(aFunctor, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_59bfd909

// @f4 0x1400ce920  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_ExtraDataObjects {
// A chained hash-table bucket: the stored key, its value, and the next node.
struct MapNode {
    const void* key;
    void* value;
    MapNode* next;
};

// The table header: bucket count, and the sentinel that terminates a chain.
struct HashMapHeader {
    uint32_t reserved00;
    uint32_t count;
    uint64_t reserved08;
    MapNode* sentinel;
};

// Looks up a key in the bucket array and, on success, writes out its value.
// src: reasoned from the chained-bucket lookup with a sentinel-terminated chain.
bool FindChainedMapValue(HashMapHeader* table, MapNode* apTable, uint32_t auiHashValue,
                         const void* const* aKey, void** aValue)
{
    MapNode* found = nullptr;
    if (apTable != nullptr) {
        uintptr_t slot = (uintptr_t)auiHashValue & (uintptr_t)(table->count - 1);
        MapNode* node = &apTable[slot];
        if (node != nullptr && node->next != nullptr) {
            const void* searchKey = *aKey;
            do {
                if (node->key == searchKey) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != nullptr && node != table->sentinel);
        }
    }
    bool result = (found != nullptr);
    if (result) {
        *aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BSTArray_ExtraDataObjects

// @f4 0x1400ce990  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t freeCount;
    uint32_t capacity;
    Entry* entries;
    Entry* chainEnd;
};

inline bool FindEntry(const ScatterTable* table, Entry* entries, uint32_t hash,
                      const void* const& key, Entry*& found)
{
    found = 0;
    if (entries)
    {
        const size_t mask = table->capacity - 1;
        Entry* entry = entries + (mask & hash);
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    return found != 0;
}

bool BSTScatterTableKernel_GetAt_ExtraDataObjects(const ScatterTable* table, Entry* apTable, uint32_t auiHashValue,
                   const void* const& aKey, void*& aValue)
{
    Entry* found;
    const bool exists = FindEntry(table, apTable, auiHashValue, aKey, found);
    if (exists)
        aValue = found->value;
    return exists;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects

// @f4 0x1400cea00  bscore/BSTScatterTable.h:342
struct HashNode
{
    uint64_t key;
    uint64_t value;
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    HashNode* endMarker;
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSRefAlias_BGSKeywordForm_ExtraDataObjects(HashTable* table, HashNode* buckets, uint32_t index, uint64_t* key, uint64_t* valueOut)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint64_t slot = (uint64_t)(table->bucketCount - 1) & index;
        HashNode* node = &buckets[slot];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *key;
            do
            {
                if (node->key == searchKey)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->endMarker);
        }
    }
    bool result = (found != NULL);
    if (result)
        *valueOut = found->value;
    return result;
}

// @f4 0x1400cea70  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_2 {
bool BSTScatterTableKernel_GetAt_ExtraDataObjects_2(HashMapCtl* map, BucketNode** apTable, unsigned int auiHashValue,
                   const unsigned long long* aKey, unsigned long long* aValue)
{
    BucketNode* hit = NULL;
    if (apTable != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & auiHashValue);
        BucketNode* nd = (BucketNode*)((unsigned char*)apTable + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *aKey;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *aValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_2

// @f4 0x1400ceae0  bscore/BSTScatterTable.h:342

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_ExtraDataObjects_3(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}

// @f4 0x1400ceb50  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_4 {
struct LookupNode
{
    uint64_t key;
    void* value;
    LookupNode* next;
};

struct LookupTable
{
    uint8_t unknown000[4];
    uint32_t bucketCount;
    uint8_t unknown008[8];
    LookupNode* endNode;
};

void BSTSmartPointer_operator_assign_ExtraAnimSounds(void* context, void** value);

bool BSTScatterTableKernel_GetAt_ExtraDataObjects_4(LookupTable* table, LookupNode* apTable, uint32_t auiHashValue, uint64_t* aKey, void* aValue)
{
    LookupNode* found = NULL;

    if (apTable != NULL)
    {
        uint32_t index = (table->bucketCount - 1) & auiHashValue;
        LookupNode* node = &apTable[index];
        if (node != NULL && node->next != NULL)
        {
            uint64_t searchKey = *aKey;
            LookupNode* current = node;
            do
            {
                if (current->key == searchKey)
                {
                    found = current;
                    break;
                }
                current = current->next;
            } while (current != NULL && current != table->endNode);
        }
    }

    bool matched = (found != NULL);
    if (matched)
        BSTSmartPointer_operator_assign_ExtraAnimSounds(aValue, &found->value);
    return matched;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ExtraDataObjects_4

// @f4 0x1400cf140  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESForm_ArrayEqualFunctor {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESForm*, TESForm*>: tells whether two items are the same.
struct TESFormEqualFunctor {
    bool operator()(const TESForm* a, const TESForm* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESForm_ArrayEqualFunctor(TESFormPtrArray& arArray, TESForm*& arValue, TESFormEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<TESForm**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESForm_ArrayEqualFunctor

// @f4 0x1400cf1a0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_TESForm_BSTArrayHeapAllocator_TESForm {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESForm_BSTArrayHeapAllocator_TESForm(TESFormPtrArray& arArray, TESForm*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESForm**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESForm_BSTArrayHeapAllocator_TESForm

// @f4 0x1400cf200  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TupleUtils_FirstObjectComparisonFunctor {
struct Object;
struct ObjectEntry
{
    Object* object;
    void* metadata;
};

struct ObjectEntries
{
    ObjectEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    bool IsInArray_TupleUtils_FirstObjectComparisonFunctor(Object* const& object) const;
};

bool ObjectEntries::IsInArray_TupleUtils_FirstObjectComparisonFunctor(Object* const& arValue) const
{
    uint32_t found = UINT32_MAX;
    for (uint32_t index = 0; index < count && found == UINT32_MAX; ++index)
    {
        if (arValue == entries[index].object)
            found = index;
    }
    return found != UINT32_MAX;
}
}   // namespace ns_IsInArray_TupleUtils_FirstObjectComparisonFunctor

// @f4 0x1400cf250  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BSMagicShaderParticles {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BSMagicShaderParticles(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSMagicShaderParticles
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1400cf310  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BGSActionData {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSFixedString_dtor(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BSFixedString_BGSActionData(Container* container, void (*aFunctor)(Slot*, void**), bool abFreeMemory)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    aFunctor(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSFixedString_dtor(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_BGSActionData

// @f4 0x1400cf3d0  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSKeyword_ExtraDataObjects {

bool BGSLoadGameBuffer_LoadFormID(void* a_stream, uint32_t* a_formID);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

bool BGSLoadGameBuffer_LoadFormID_BGSKeyword_ExtraDataObjects(void* a_stream, BGSKeyword** a_spell)
{
	uint32_t formID = 0;
	bool result = BGSLoadGameBuffer_LoadFormID(a_stream, &formID);
	*a_spell = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(formID));
	return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSKeyword_ExtraDataObjects

// @f4 0x1400cf430  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSKeyword_ExtraDataObjects_2 {

bool BGSLoadGameBuffer_LoadFormID(void* a_stream, uint32_t* a_formID);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

bool BGSLoadGameBuffer_LoadFormID_BGSKeyword_ExtraDataObjects_2(void* a_stream, BGSKeyword** a_spell)
{
	uint32_t formID = 0;
	bool result = BGSLoadGameBuffer_LoadFormID(a_stream, &formID);
	*a_spell = dynamic_cast<BGSKeyword*>(TESForm_GetFormByNumericID(formID));
	return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSKeyword_ExtraDataObjects_2

// @f4 0x1400cf490  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSProjectile {
// Reads a form ID from the function's variable (a_form receives the BGSProjectile it resolves to, null when it is not
// a projectile) and returns whether the read succeeded.


class BGSProjectile : public TESForm  // src: RTTI
{
public:
	uint64_t unk10;  // 10
};

TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

struct BGSLoadGameBuffer
{
	bool BGSLoadGameBuffer_LoadFormID(uint32_t* a_formID);

	uint64_t unk00;  // 00
    bool LoadFormID(BGSProjectile** a_projectile);
};

bool BGSLoadGameBuffer::LoadFormID(BGSProjectile** a_projectile)
{
	uint32_t formID = 0;
	bool ok = BGSLoadGameBuffer_LoadFormID(&formID);
	*a_projectile = dynamic_cast<BGSProjectile*>(TESForm_GetFormByNumericID(formID));
	return ok;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSProjectile

// @f4 0x1400cf4f0  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSSoundOutput_ExtraDataObjects {

bool BGSLoadGameBuffer_LoadFormID(void* a_stream, uint32_t* a_formID);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

bool BGSLoadGameBuffer_LoadFormID_BGSSoundOutput_ExtraDataObjects(void* a_stream, BGSSoundOutput** a_spell)
{
	uint32_t formID = 0;
	bool result = BGSLoadGameBuffer_LoadFormID(a_stream, &formID);
	*a_spell = dynamic_cast<BGSSoundOutput*>(TESForm_GetFormByNumericID(formID));
	return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSSoundOutput_ExtraDataObjects

// @f4 0x1400cf550  game/savegame/buffers/BGSLoadGameBuffer.h:123
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSVoiceType {
class BGSVoiceType : public TESForm
{
public:
	virtual ~BGSVoiceType();
};

bool BGSLoadGameBuffer_LoadFormID(void* a_stream, uint32_t* a_formID);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

bool BGSLoadGameBuffer_LoadFormID_BGSVoiceType(void* a_stream, BGSVoiceType** a_spell)
{
	uint32_t formID = 0;
	bool result = BGSLoadGameBuffer_LoadFormID(a_stream, &formID);
	*a_spell = dynamic_cast<BGSVoiceType*>(TESForm_GetFormByNumericID(formID));
	return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSVoiceType

// @f4 0x1400cf5b0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_bool {
uint32_t ArrayPartitionRecursive_bool(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_bool(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_bool(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_bool(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_bool(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_bool(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_bool

// @f4 0x1400cf630  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_ExtraLinkedRef {
uint32_t ArrayPartitionRecursive_ExtraLinkedRef(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_ExtraLinkedRef(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_ExtraLinkedRef(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_ExtraLinkedRef(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_ExtraLinkedRef(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_ExtraLinkedRef(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_ExtraLinkedRef

// @f4 0x1400cf6b0  bscore/bstarrayalg.inl:107
namespace ns_QuickSort_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16 {
template <unsigned N> class BSTSmallArrayHeapAllocator {};

template <class T, class Allocator>
class BSTArray
{
public:
	uint8_t storage[0x18];
	uint32_t uiSize;  // 18
};


class ExtraLinkedRef
{
public:
	struct LinkedRef { uint64_t raw[2]; };
};

template <class T, class F, class A> unsigned ArrayPartitionRecursive(BSTArray<T, A>& arArray, const F& arFunctor, unsigned auiLow, unsigned auiHigh);
template <class T, class F, class A> void ArrayQuickSortRecursive(BSTArray<T, A>& arArray, const F& arFunctor, unsigned auiLow, unsigned auiHigh);

template <class T, class A> void QuickSort(BSTArray<T, A>& arArray);

// src: PC_PDB_2019 0x1400cf6b0
template <>
void QuickSort<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16> >(BSTArray<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16> >& arArray)
{
	typedef ExtraLinkedRef::LinkedRef T;
	typedef BSTSmallArrayHeapAllocator<16> A;
	ArrayQuickSortFunctor<T> kFunctor = {};
	const unsigned uiSize = arArray.uiSize;
	if (uiSize > 1) {
		const unsigned uiHigh = uiSize - 1;
		if (uiHigh > 0) {
			const unsigned uiPivot = ArrayPartitionRecursive<T, ArrayQuickSortFunctor<T>, A>(arArray, kFunctor, 0, uiHigh);
			if (uiPivot > 0)
				ArrayQuickSortRecursive<T, ArrayQuickSortFunctor<T>, A>(arArray, kFunctor, 0, uiPivot - 1);
			if (uiPivot < arArray.uiSize - 1)
				ArrayQuickSortRecursive<T, ArrayQuickSortFunctor<T>, A>(arArray, kFunctor, uiPivot + 1, uiHigh);
		}
	}
}
}   // namespace ns_QuickSort_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16

// @f4 0x1400cf730  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_FirstObjectComparisonFunctor {
// src: reasoned (a 16-byte entry keyed at 0x00)
struct Entry
{
    void*    key;
    uint64_t value;
};

// src: reasoned
struct List
{
    bool RemoveFirstEqual_FirstObjectComparisonFunctor(void* const* key);
    void BSTArray_Remove_BSTTuple_BSFixedString(uint32_t index, uint32_t count); // removes entries

    Entry* data; // 0x00
    uint64_t         unk08;
    uint32_t         size; // 0x10
};

// Removes the entry with the key; returns whether there was one.
bool List::RemoveFirstEqual_FirstObjectComparisonFunctor(void* const* arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
    {
        if (*arValue == data[i].key)
            index = i;
    }
    if (index != 0xFFFFFFFF)
        BSTArray_Remove_BSTTuple_BSFixedString(index, 1);
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_FirstObjectComparisonFunctor

// @f4 0x1400cf7a0  bscore/bstarrayalg.h:454
namespace ns_RemoveFirstEqualFast_BSScrapArrayAllocator {
// The container this remove belongs to is not modelled by the shared headers yet.
// Its element buffer sits at 0x08 and its BSTArrayBase count at 0x18.
struct ItemArray
{
    void* unknown00;
    void** data;
    uint32_t capacity;
    uint32_t unknown14;
    BSTArrayBase base;
};

// Removes one element equal to item by moving the last element into its
// slot, then reports whether the element was present.
bool RemoveFirstEqualFast_BSScrapArrayAllocator(ItemArray* arArray, void* const& arValue)
{
    uint32_t size = arArray->base.size;
    uint32_t index = static_cast<uint32_t>(-1);

    for (uint32_t i = 0; i < size && index == -1; ++i)
    {
        if (arArray->data[i] == arValue)
        {
            index = i;
        }
    }

    if (index != -1)
    {
        uint32_t count = 1;
        if (size - index - 1 < count)
        {
            count = size - index - 1;
        }
        arArray->base.MoveItems(arArray->data, index, size - count, count, static_cast<uint32_t>(sizeof(void*)));
        --arArray->base.size;
    }

    return index != -1;
}
}   // namespace ns_RemoveFirstEqualFast_BSScrapArrayAllocator

// @f4 0x1400cf840  bscore/bstarrayalg.h:462
namespace ns_RemoveFirstEqualFast_BGSKeyword_BSScrapArrayAllocator_BGSKeyword {
// The container this remove belongs to is not modelled by the shared headers yet.
// Its element buffer sits at 0x08 and its BSTArrayBase count at 0x18.
struct ItemArray
{
    void* unknown00;
    void** data;
    uint32_t capacity;
    uint32_t unknown14;
    BSTArrayBase base;
};

// Removes one element equal to item by moving the last element into its
// slot, then reports whether the element was present.
bool RemoveFirstEqualFast_BGSKeyword_BSScrapArrayAllocator_BGSKeyword(ItemArray* arArray, void* const& arValue)
{
    uint32_t size = arArray->base.size;
    uint32_t index = static_cast<uint32_t>(-1);

    for (uint32_t i = 0; i < size && index == -1; ++i)
    {
        if (arArray->data[i] == arValue)
        {
            index = i;
        }
    }

    if (index != -1)
    {
        uint32_t count = 1;
        if (size - index - 1 < count)
        {
            count = size - index - 1;
        }
        arArray->base.MoveItems(arArray->data, index, size - count, count, static_cast<uint32_t>(sizeof(void*)));
        --arArray->base.size;
    }

    return index != -1;
}
}   // namespace ns_RemoveFirstEqualFast_BGSKeyword_BSScrapArrayAllocator_BGSKeyword

// @f4 0x1400cf8e0  shared/misc/GlobalFunc.h:166
namespace ns_ReplaceTagsWithText_BaseNameParserFunc {
class MemoryManager {
public:
  static void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
  ScrapHeap *GetThreadScrapHeap();
};
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager &GetMemoryManager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager::MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return *reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer);
}

extern const char str_Cap[];
extern const char str_empty_9[];

class BSString {
public:
  char *pString;
  unsigned short usLen;
  unsigned short usMaxLen;
  bool BSStringT_char_1_DynamicMemoryManagementPol_Set(const char *apString, uint64_t auiMaxLen);
  BSString &BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(const char *apString);
  uint64_t BSStringT_char_1_DynamicMemoryManagementPol_QLength() const;
  __forceinline const char *c_str() const { return pString ? pString : ""; }
  __forceinline unsigned length() const {
    if (usLen == 0xFFFF)
      return (unsigned)strlen(pString);
    return usLen;
  }
  __forceinline void SetAt(uint64_t i, char c) {
    if (pString && i < length()) {
      pString[i] = c;
      if (!c)
        usLen = (unsigned short)(i <= 0xFFFF ? i : 0xFFFF);
    }
  }
};

namespace {
struct BaseNameParserFunc {
  BSString cBaseName;
  __forceinline const char *operator()(const char *apTag) {
    if (apTag && cBaseName.length() && !_stricmp(apTag, "BaseName"))
      return cBaseName.c_str();
    return 0;
  }
};
} // namespace

// src: PC_PDB_2019 0x1400cf8e0
template <class F> void ReplaceTagsWithText(BSString &aInOutText, F &arReplaceFunc) {
  if (!strchr(aInOutText.c_str(), '<'))
    return;
  unsigned size = aInOutText.length() + 1;
  char *copy = (char *)GetMemoryManager().GetThreadScrapHeap()->Allocate(size, 8);
  strcpy_s(copy, size, aInOutText.c_str());
  aInOutText.BSStringT_char_1_DynamicMemoryManagementPol_Set("", 0);
  char *cursor = copy;
  char *open = strchr(copy, '<');
  while (open) {
    char *close = strchr(open, '>');
    if (close) {
      *close = 0;
      char *dot = strchr(open, '.');
      if (dot && dot > close)
        dot = 0;
      char *eq = strchr(open, '=');
      if (eq && eq > close)
        eq = 0;
      if (dot) {
        *dot = 0;
        ++dot;
      }
      if (eq) {
        *eq = 0;
        ++eq;
      }
      bool capitalize = false;
      if (dot) {
        char *flag = strstr(dot, str_Cap);
        if (flag) {
          capitalize = true;
          *flag = 0;
        }
      }
      const unsigned char *text = (const unsigned char *)arReplaceFunc(open + 1);
      if (text) {
        *open = 0;
        aInOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(cursor);
        unsigned pos = 0;
        if (capitalize)
          pos = (unsigned)aInOutText.BSStringT_char_1_DynamicMemoryManagementPol_QLength();
        aInOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign((const char *)text);
        if (capitalize && *text && !isupper(*text))
          aInOutText.SetAt(pos, (char)toupper(*text));
        cursor = close + 1;
        open = strchr(cursor, '<');
        continue;
      }
      *close = '>';
      if (dot)
        dot[-1] = '.';
      if (eq)
        eq[-1] = '=';
    }
    *open = 0;
    aInOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(cursor);
    aInOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(str_empty_9);
    cursor = open + 1;
    open = strchr(cursor, '<');
  }
  aInOutText.BSStringT_char_1_DynamicMemoryManagementPol_operator_add_assign(cursor);
  GetMemoryManager().GetThreadScrapHeap()->Deallocate(copy);
}

template void ReplaceTagsWithText<BaseNameParserFunc>(BSString &, BaseNameParserFunc &);
}   // namespace ns_ReplaceTagsWithText_BaseNameParserFunc

// @f4 0x1400cfc50  shared/misc/GlobalFunc.h:166
namespace ns_ReplaceTagsWithText_TextPairParserFunc {
// ReplaceTagsWithText<TextPairParserFunc> (src: PDB 1.10.155, function name): copies the text into a scrap
// buffer, then rebuilds it with each <tag.member=label> replaced by what the functor gives for it ("Cap" in the member
// capitalizes the first letter of the replacement); a tag the functor does not know, and any other '<', is copied as
// it is. The functor is a class in an anonymous namespace of the game's source, so the target keeps its placeholder.
// src: f4decomp symbol map (ScrapHeap::Allocate and Deallocate, MemoryManager::GetThreadScrapHeap and
//      UpdateInitState, BSStringT::Set, QLength and operator+=)
// src: PDB 1.10.155 (MemoryManager::Instance, BSStringT's template arguments, members and member functions,
//      TextPairParserFunc and its operator(), the parameter names)


extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);
};


template <>
class BSStringT<char, -1, DynamicMemoryManagementPol>
{
public:
    bool Set(const char* apString, size_t aMaxLength);
    const char* QString() const { return pString ? pString : ""; }
    size_t QByteLength() const { return sLen == 0xFFFF ? strlen(pString) : sLen; }
    size_t QByteLengthWithNull() const { return QByteLength() + 1; }
    size_t QLength() const { return sLen == 0xFFFF ? static_cast<unsigned int>(strlen(pString)) : sLen; }
    void SetLength(size_t auiLength) { sLen = static_cast<unsigned short>(auiLength <= 0xFFFF ? auiLength : 0xFFFF); }
    void SetChar(size_t auiIndex, const char& arChar)
    {
        if (pString && auiIndex < QLength())
        {
            pString[auiIndex] = arChar;
            if (arChar == 0)
                SetLength(auiIndex);
        }
    }
    BSStringT& operator+=(const char* apString);

    char* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class TextPairParserFunc
{
public:
    // TextPairParserFunc::operator() (src: PDB 1.10.155), local to the game's ExtraDataObjects.cpp
    const char* TextPairParserFunc_operator_call(const char* apTag, const char* apSubTag, const char* apLabel);
};

void ReplaceTagsWithText_TextPairParserFunc(BSString& aInOutText, TextPairParserFunc& arReplaceFunc)
{
    if (!strchr(aInOutText.QString(), '<'))
        return;

    unsigned int uiBufferSize = static_cast<unsigned int>(aInOutText.QByteLengthWithNull());
    char* pBuffer = static_cast<char*>(MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uiBufferSize, 8));
    strcpy_s(pBuffer, uiBufferSize, aInOutText.QString());
    aInOutText.Set("", 0);

    char* pText = pBuffer;
    char* pTagStart = strchr(pBuffer, '<');
    while (pTagStart)
    {
        bool bReplaced = false;
        char* pTagEnd = strchr(pTagStart, '>');
        if (pTagEnd)
        {
            *pTagEnd = 0;
            char* pMember = strchr(pTagStart, '.');
            if (pMember && pMember > pTagEnd)
                pMember = NULL;
            char* pLabel = strchr(pTagStart, '=');
            if (pLabel && pLabel > pTagEnd)
                pLabel = NULL;
            if (pMember)
                *pMember++ = 0;
            if (pLabel)
                *pLabel++ = 0;

            bool bCapitalize = false;
            if (pMember)
            {
                char* pCap = strstr(pMember, "Cap");
                if (pCap)
                {
                    bCapitalize = true;
                    *pCap = 0;
                }
            }

            const char* pReplacement = arReplaceFunc.TextPairParserFunc_operator_call(pTagStart + 1, pMember, pLabel);
            if (pReplacement)
            {
                *pTagStart = 0;
                aInOutText += pText;
                unsigned int uiStart = 0;
                if (bCapitalize)
                    uiStart = static_cast<unsigned int>(aInOutText.QLength());
                aInOutText += pReplacement;
                if (bCapitalize && *pReplacement && !isupper(static_cast<unsigned char>(*pReplacement)))
                    aInOutText.SetChar(uiStart, static_cast<char>(toupper(static_cast<unsigned char>(*pReplacement))));
                pText = pTagEnd + 1;
                bReplaced = true;
            }
            else
            {
                *pTagEnd = '>';
                if (pMember)
                    pMember[-1] = '.';
                if (pLabel)
                    pLabel[-1] = '=';
            }
        }
        if (!bReplaced)
        {
            *pTagStart = 0;
            aInOutText += pText;
            aInOutText += "<";
            pText = pTagStart + 1;
        }
        pTagStart = strchr(pText, '<');
    }
    aInOutText += pText;
    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pBuffer);
}
}   // namespace ns_ReplaceTagsWithText_TextPairParserFunc

// @f4 0x1400cff80  game/savegame/buffers/BGSSaveGameBuffer.h:147
namespace ns_BGSSaveGameBuffer_SaveSimpleData_NiColorA {
struct BGSSaveGameBuffer
{
    char pad00[8];
    uint8_t* Buffer;              // 0x08
    uint32_t iBufferSize;          // 0x10
    uint32_t iBufferPosition;              // 0x14
};

struct Quad
{
    uint32_t a, b, c, d;
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* writer, uint32_t newCapacity);

void BGSSaveGameBuffer_SaveSimpleData_NiColorA(BGSSaveGameBuffer* writer, const Quad* aData)
{
    uint32_t newSize = writer->iBufferPosition + 16;
    if (newSize > writer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(writer, newSize);
    Quad* dst = (Quad*)(writer->Buffer + writer->iBufferPosition);
    *dst = *aData;
    writer->iBufferPosition = newSize;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_NiColorA

// @f4 0x1400cffe0  game/savegame/buffers/BGSSaveGameBuffer.h:147
namespace ns_BGSSaveGameBuffer_SaveSimpleData_int64 {
struct BGSSaveGameBuffer
{
	void* unk00;
	uint8_t* Buffer;
	uint32_t iBufferSize;
	uint32_t iBufferPosition;
    void SaveSimpleData(uint64_t value);
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t requiredSize);

// Appends an 8-byte value, growing the buffer first when it would not fit.
void BGSSaveGameBuffer::SaveSimpleData(uint64_t aData)
{
	uint32_t end = iBufferPosition + sizeof(uint64_t);
	if (end > iBufferSize)
		BGSSaveGameBuffer_ExpandBuffer(this, end);
	*reinterpret_cast<uint64_t*>(Buffer + iBufferPosition) = aData;
	iBufferPosition = end;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_int64

// @f4 0x1400d0030  game/savegame/buffers/BGSSaveGameBuffer.h:147
namespace ns_BGSSaveGameBuffer_SaveSimpleData_unsigned_int64 {
struct BGSSaveGameBuffer
{
	void* unk00;
	uint8_t* Buffer;
	uint32_t iBufferSize;
	uint32_t iBufferPosition;
    void SaveSimpleData(uint64_t value);
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, uint32_t requiredSize);

// Appends an 8-byte value, growing the buffer first when it would not fit.
void BGSSaveGameBuffer::SaveSimpleData(uint64_t aData)
{
	uint32_t end = iBufferPosition + sizeof(uint64_t);
	if (end > iBufferSize)
		BGSSaveGameBuffer_ExpandBuffer(this, end);
	*reinterpret_cast<uint64_t*>(Buffer + iBufferPosition) = aData;
	iBufferPosition = end;
}
}   // namespace ns_BGSSaveGameBuffer_SaveSimpleData_unsigned_int64

// @f4 0x1400d0080  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_ExtraDataObjects {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSMagicShaderParticles(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_ExtraDataObjects(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_ExtraDataObjects(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSMagicShaderParticles(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ExtraDataObjects

// @f4 0x1400d01f0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_ExtraDataObjects_2 {
struct BSFixedString;
extern "C" void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);

struct BSFixedString {
    void* pData;
    __forceinline BSFixedString(const BSFixedString& o) { BSFixedString_ctor_2(this, &o); }
};

struct SoundData {
    volatile long refCount;
    uint32_t unk04;
    uint64_t NodeName;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSFixedString_dtor(uint64_t* m);
}

struct SmartPtr {
    SoundData* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        SoundData* old = ptr;
        SoundData* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSFixedString_dtor(&old->NodeName);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_ExtraAnimSounds(ScatterEntry* dst, ScatterEntry* next, const BSFixedString* key, const SmartPtr* value);

struct ScatterEntry {
    BSFixedString key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const BSFixedString& newKey, const SmartPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_ExtraAnimSounds(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const BSFixedString* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x1400d01f0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const BSFixedString* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ExtraAnimSounds(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_ExtraAnimSounds(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_ExtraAnimSounds(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ExtraDataObjects_2

// @f4 0x1400d03c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_ExtraDataObjects {
void BSTScatterTableBase_Rehash_BSMagicShaderParticles(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_ExtraDataObjects(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_ExtraDataObjects(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_ExtraDataObjects(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSMagicShaderParticles(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ExtraDataObjects

// @f4 0x1400d0450  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_ExtraDataObjects_2 {
void BSTScatterTableBase_Rehash_ExtraAnimSounds(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_ExtraDataObjects_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_ExtraDataObjects_2(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_ExtraDataObjects_2(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_ExtraAnimSounds(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ExtraDataObjects_2

// @f4 0x1400d04e0  bscore/bstarrayalg.inl:372
namespace ns_SortedFind_BGSKeyword {
struct Element
{
    char bytes[0x10];
};
typedef int (*Compare)(void* key, Element* element);
struct SortedArray
{
    Element* data;    // 0x00
    char pad08[0x8];
    uint32_t size;              // 0x10
    uint32_t SortedFind_BSTTuple(void** key, Compare compare);
};

uint32_t SortedArray::SortedFind_BSTTuple(void** arValue, Compare arFunctor)
{
    uint32_t index = 0xffffffff;
    bool found = false;
    int lo = 0;
    if (size == 0)
    {
        index = lo;
    }
    else
    {
        int hi = size - 1;
        if (hi >= 0)
        {
            do
            {
                if (index != 0xffffffff)
                    break;
                uint32_t mid = lo + ((hi - lo) >> 1);
                int c = arFunctor(*arValue, &data[mid]);
                if (c > 0)
                    lo = mid + 1;
                else if (c < 0)
                    hi = mid - 1;
                else
                {
                    index = mid;
                    found = true;
                }
            } while (lo <= hi);
        }
        if (index == 0xffffffff)
            index = lo;
    }
    return found ? index : 0xffffffff;
}
}   // namespace ns_SortedFind_BGSKeyword

// @f4 0x1400d0590  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_BGSKeyword_bool {
struct SortedArray16;
struct SortEntry16;
typedef int (*CompareEntry16)(const SortEntry16* value, const SortEntry16* existing);

int FindFirstGreaterEqualSorted_BSTTuple_BGSKeyword_bool_ExtraDataObjects(const SortedArray16* array, const SortEntry16* value, CompareEntry16 compare);
bool BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Insert(SortedArray16* array, unsigned int position, const SortEntry16* value);

int SortedInsert_BGSKeyword_bool(SortedArray16* arArray, const SortEntry16* arValue, CompareEntry16 arFunctor)
{
    const int position = FindFirstGreaterEqualSorted_BSTTuple_BGSKeyword_bool_ExtraDataObjects(arArray, arValue, arFunctor);
    if (position != -1) {
        BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Insert(arArray, position, arValue);
    }
    return position;
}
}   // namespace ns_SortedInsert_BGSKeyword_bool

// @f4 0x1400d05d0  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_BGSRefAliasInstanceData {
struct SortedArray24;
struct SortEntry24;
typedef int (*CompareEntry24)(const SortEntry24* value, const SortEntry24* existing);

int FindFirstGreaterEqualSorted_BGSRefAliasInstanceData(const SortedArray24* array, const SortEntry24* value, CompareEntry24 compare);
bool BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Insert(SortedArray24* array, unsigned int position, const SortEntry24* value);

int SortedInsert_BGSRefAliasInstanceData(SortedArray24* arArray, const SortEntry24* arValue, CompareEntry24 arFunctor)
{
    const int position = FindFirstGreaterEqualSorted_BGSRefAliasInstanceData(arArray, arValue, arFunctor);
    if (position != -1) {
        BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_Insert(arArray, position, arValue);
    }
    return position;
}
}   // namespace ns_SortedInsert_BGSRefAliasInstanceData

// @f4 0x1400d0610  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d2bf2f59 {
struct Node;

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(int flag);
};

struct Node {
    uint8_t field00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

int BSVisit_TraverseScenegraphAVObjects_lambda_d2bf2f59(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        apAVObject->UpdateWorldData(0);
        Node* node = apAVObject->unk20();
        if (node) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_d2bf2f59(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d2bf2f59

// @f4 0x1400d06c0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_164968e4 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int ExtraDataObjects_lambda_164968e4_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_164968e4(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = ExtraDataObjects_lambda_164968e4_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_164968e4(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_164968e4

// @f4 0x1400d07a0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4aba0cd2 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int ExtraDataObjects_lambda_4aba0cd2_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_4aba0cd2(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = ExtraDataObjects_lambda_4aba0cd2_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_4aba0cd2(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4aba0cd2

// @f4 0x1400d0880  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_6cca8e7b {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int ExtraDataObjects_lambda_6cca8e7b_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_6cca8e7b(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = ExtraDataObjects_lambda_6cca8e7b_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_6cca8e7b(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_6cca8e7b

// @f4 0x1400d0960  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_75d33986 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int ExtraDataObjects_lambda_75d33986_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_75d33986(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = ExtraDataObjects_lambda_75d33986_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_75d33986(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_75d33986

// @f4 0x1400d0a40  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c0aa17bd {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int ExtraDataObjects_lambda_c0aa17bd_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_c0aa17bd(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = ExtraDataObjects_lambda_c0aa17bd_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_c0aa17bd(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_c0aa17bd

// @f4 0x1400d0b20  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e8289b39 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int ExtraDataObjects_lambda_e8289b39_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_e8289b39(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = ExtraDataObjects_lambda_e8289b39_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_e8289b39(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e8289b39

// @f4 0x1400d0c00  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_eee3c07a {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int ExtraDataObjects_lambda_eee3c07a_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_eee3c07a(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = ExtraDataObjects_lambda_eee3c07a_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_eee3c07a(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_eee3c07a

// @f4 0x1400d0ce0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_fc3a8d3d {
struct CollisionObject;
struct CollisionVisitor;
struct NiAVObject;
struct SceneNode;

struct CollisionVisitContext
{
    CollisionVisitor* visitor;

    void Visit(CollisionObject* collision) const;
};

struct SceneChild
{
    NiAVObject* object;

    NiAVObject* Get() const { return object; }
};

struct CollisionDispatch
{
    void (*objectCallbacks[25])();
    const void* (*PhysicsObject)(CollisionObject*);
};

struct CollisionObject
{
    const CollisionDispatch* dispatch;
};

struct SceneDispatch
{
    void (*objectCallbacks[4])();
    SceneNode* (*AsNode)(NiAVObject*);
};

struct NiAVObject
{
    const SceneDispatch* dispatch;

    CollisionObject* Collision()
    {
        return *reinterpret_cast<CollisionObject**>(reinterpret_cast<uint8_t*>(this) + 0x100);
    }
};

struct SceneNode
{
    SceneChild* Children()
    {
        return *reinterpret_cast<SceneChild**>(reinterpret_cast<uint8_t*>(this) + 0x128);
    }

    uint16_t ChildCount()
    {
        return *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(this) + 0x132);
    }
};

enum VisitResult
{
    ContinueVisit,
    StopVisit
};

void ExtraObjectBreakable_BreakOffBody(CollisionVisitor* visitor, CollisionObject* collision);

inline void CollisionVisitContext::Visit(CollisionObject* collision) const
{
    ExtraObjectBreakable_BreakOffBody(visitor, collision);
}

VisitResult BSVisit_TraverseScenegraphNPCollision_lambda_fc3a8d3d(NiAVObject* apAVObject, const CollisionVisitContext& visitor)
{
    VisitResult result = ContinueVisit;
    if (apAVObject)
    {
        CollisionObject* collision = apAVObject->Collision();
        if (collision && collision->dispatch->PhysicsObject(collision))
        {
            visitor.Visit(collision);
            result = StopVisit;
        }

        SceneNode* node = apAVObject->dispatch->AsNode(apAVObject);
        if (node)
        {
            const uint32_t count = node->ChildCount();
            for (uint32_t index = 0; index < count && result != StopVisit; ++index)
                result = BSVisit_TraverseScenegraphNPCollision_lambda_fc3a8d3d(node->Children()[index].Get(), visitor);
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_fc3a8d3d

// @f4 0x1400d0df0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hknpBodyId {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct StackAllocator
{
    void* allocatorVtable;
    void* slabState;
    int32_t slabSize;
    char* cursor;
    char* end;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;
void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* allocator, int32_t bytes);

void* hkAllocateStack_hknpBodyId(int32_t n)
{
    StackAllocator* allocator = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (n * 4 + 127) & ~127;
    char* start = allocator->cursor;
    char* next = start + bytes;
    if (bytes > allocator->slabSize || next > allocator->end)
        return hkLifoAllocator_allocateFromNewSlab(allocator, bytes);
    allocator->cursor = next;
    return start;
}
}   // namespace ns_hkAllocateStack_hknpBodyId

// @f4 0x1400d0e40  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hknpBodyId {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hknpBodyId>(hknpBodyId* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hknpBodyId)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_hknpBodyId

// @f4 0x1400d0f00  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_bhkNPCollisionObject_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_bhkNPCollisionObject_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_bhkNPCollisionObject_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1400d0f70  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_IKeywordFormBase_ctor_uint {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_IKeywordFormBase_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_IKeywordFormBase_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1400d0fe0  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_SubgraphIdentifier_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_SubgraphIdentifier_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_SubgraphIdentifier_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1400d1050  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSStaticStringT_260_ctor_uint {
// Scrap-heap allocator of the array: heap pointer, entry pointer, capacity.
class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* scrapHeap;
    void* entries;
    uint32_t capacity;

    void Initialize()
    {
        scrapHeap = 0;
        entries = 0;
        capacity = 0;
    }
};

// The array: the scrap allocator followed by the element count.
struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
};

void BSTArrayBase_ctor(uint32_t* count);
bool BSTArrayBase_InitialReserve(uint32_t* count, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Clears the array, then reserves room for capacity elements of 0x118 bytes.
ScrapArray* BSScrapArray_BSStaticStringT_260_ctor_uint(ScrapArray* array, uint32_t auiReserveSize)
{
    array->Initialize();
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->size, &reserve, auiReserveSize, 0x118);
    return array;
}
}   // namespace ns_BSScrapArray_BSStaticStringT_260_ctor_uint

// @f4 0x1400d10c0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_bool_ctor_ExtraDataObjects {
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);
struct Obj {
    uint64_t f0;
    uint64_t f8;
    uint32_t f10;
    uint32_t pad14;
    BSTArrayBase base;
};
Obj* BSScrapArray_bool_ctor_ExtraDataObjects(Obj* self, uint32_t auiReserveSize)
{
    uint64_t z = 0;
    self->f0 = z;
    self->f8 = z;
    self->f10 = 0;
    BSTArrayBase_ctor(&self->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    BSTArrayBase_InitialReserve(&self->base, &functor, auiReserveSize, 1);
    return self;
}
}   // namespace ns_BSScrapArray_bool_ctor_ExtraDataObjects

// @f4 0x1400d1180  bscore/BSTArray.inl:43
namespace ns_BSTArray_CellGrassData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CellGrassData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CellGrassData_BSTArrayHeapAllocator_ctor

// @f4 0x1400d11a0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_ctor_uint {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);
struct Obj {
    uint64_t f0;
    uint64_t f8;
    BSTArrayBase base;
};
Obj* BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_ctor_uint(Obj* self, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    BSTArrayBase_InitialReserve(&self->base, &functor, aiReserveSize, 8);
    return self;
}
}   // namespace ns_BSTArray_BGSLocationRefType_BSTArrayHeapAllocator_ctor_uint

// @f4 0x1400d1200  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_ctor {
template <uint32_t InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndFlags;
    union
    {
        void* heapStorage;
        uint64_t inlineStorage[InlineBytes / sizeof(uint64_t)];
    };
};

template <class Allocator>
class BSTArrayAllocatorFunctor
{
public:
    virtual bool Reserve(uint32_t capacity, uint32_t elementSize);
    Allocator* allocator;
};

struct ArraySize
{
    uint32_t count;
};

ArraySize* BSTArrayBase_ctor(ArraySize* size);
bool BSTArrayBase_InitialReserve(ArraySize* size,
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40> >* allocator,
    uint32_t capacity, uint32_t elementSize);

struct SmallPointerArray
{
    BSTSmallArrayHeapAllocator<40> allocator;
    ArraySize size;
};

SmallPointerArray* BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_ctor(SmallPointerArray* array,
    uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    array->allocator.capacityAndFlags = 0x80000000u;
    BSTArrayBase_ctor(&array->size);

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40> > reserve;
    const uint32_t requiredCapacity = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    array->size.count = 0;
    reserve.allocator = &array->allocator;
    if (BSTArrayBase_InitialReserve(&array->size, &reserve, requiredCapacity, sizeof(void*)) && aiInitialSize)
        array->size.count = aiInitialSize;
    return array;
}
}   // namespace ns_BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_ctor

// @f4 0x1400d1290  bscore/BSTArray.inl:43
namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_DismemberedLimb_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_ctor

// @f4 0x1400d12b0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1400d1320  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_ctor_uint {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_IKeywordFormBase_BSScrapArrayAllocator_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1400d1390  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTTuple_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_uint

// @f4 0x1400d13b0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_BSFixedString_TESForm_BSTArrayHeapAllocator_ctor_uint {
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, uint32_t, uint32_t);
struct Obj {
    uint64_t f0;
    uint64_t f8;
    BSTArrayBase base;
};
Obj* BSTArray_BSTTuple_BSFixedString_TESForm_BSTArrayHeapAllocator_ctor_uint(Obj* self, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)self);
    BSTArrayBase_InitialReserve(&self->base, &functor, aiReserveSize, 0x10);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_BSFixedString_TESForm_BSTArrayHeapAllocator_ctor_uint

// @f4 0x1400d1410  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_BSFixedString_TESForm_BSTArrayHeapAllocator_ctor_ExtraDataObjects {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_BSFixedString_TESForm_BSTArrayHeapAllocator_ctor_ExtraDataObjects(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_BSFixedString_TESForm_BSTArrayHeapAllocator_ctor_ExtraDataObjects

// @f4 0x1400d1430  bscore/BSTArray.inl:43
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_ctor

// @f4 0x1400d1450  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_ctor

// @f4 0x1400d1470  bscore/BSTArray.inl:102
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_ctor_ExtraDataObjects {
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern bool BSTArrayBase_IAllocatorFunctor_vftable;

void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_InitialReserve(void*, void*, int, int);
uint32_t BSTArrayBase_AddUninitialized(void*, void*, int, int);

struct FACTION_RANK {
    uint64_t a;
    int64_t b;
};

class RankArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    FACTION_RANK* begin() const { return empty() ? 0 : static_cast<FACTION_RANK*>(data); }
    FACTION_RANK* end() const { return empty() ? 0 : static_cast<FACTION_RANK*>(data) + size; }
};

struct Functor {
    void* vtable;
    RankArray* array;
};

RankArray* BSTArray_FACTION_RANK_BSTArrayHeapAllocator_ctor_ExtraDataObjects(RankArray* thisArray, const RankArray* aCopy)
{
    BSTArrayHeapAllocator_ctor(thisArray);
    BSTArrayBase_ctor(((uint8_t*)thisArray) + 0x10);

    Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.array = thisArray;
    BSTArrayBase_InitialReserve((uint8_t*)thisArray + 0x10, &functor, aCopy->size, 0x10);

    uint32_t count = aCopy->size;
    FACTION_RANK* last = 0;
    FACTION_RANK* first = 0;
    if (count != 0) {
        first = (FACTION_RANK*)aCopy->data;
        last = count + first;
    }

    for (FACTION_RANK* it = first; it != last; ++it) {
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.array = thisArray;
        uint32_t index = BSTArrayBase_AddUninitialized((uint8_t*)thisArray + 0x10, &functor, (thisArray->capacity), 0x10);
        functor.vtable = &BSTArrayBase_IAllocatorFunctor_vftable;
        if (0xffffffff != index) {
            FACTION_RANK* dest = (FACTION_RANK*)thisArray->data + index;
            if (dest) {
                dest->a = it->a;
                dest->b = it->b;
            }
        }
    }
    return thisArray;
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_ctor_ExtraDataObjects

// @f4 0x1400d1560  bscore/BSTArray.inl:43
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_ctor_ExtraDataObjects_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_FACTION_RANK_BSTArrayHeapAllocator_ctor_ExtraDataObjects_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_ctor_ExtraDataObjects_2

// @f4 0x1400d1580  bscore/BSTArray.inl:43
namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_ctor

// @f4 0x1400d15a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_ctor {
void BSTArrayBase_ctor(uint8_t* object);

struct Object
{
    uint32_t unknown000;
    uint8_t unknown004[0x14];
    uint8_t unknown018;
};

Object* BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_ctor(Object* object)
{
    object->unknown000 = 0x80000000;
    BSTArrayBase_ctor(&object->unknown018);
    return object;
}
}   // namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_ctor

// @f4 0x1400d15d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ExtraLinkedRefChildren {
extern "C" void BSTArrayBase_ctor(void* p);

struct S { uint32_t f0; char pad[0x14]; };

S* BSTArray_ctor_ExtraLinkedRefChildren(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x18);
    return self;
}
}   // namespace ns_BSTArray_ctor_ExtraLinkedRefChildren

// @f4 0x1400d1600  bscore/BSTArray.inl:43
namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_MarkerUsedData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_ctor

// @f4 0x1400d1620  bscore/BSTArray.inl:43
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_ctor_ExtraDataObjects {
extern "C" void BSTArrayBase_ctor(void* p);

struct S { uint32_t f0; char pad[0x14]; };

S* BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_ctor_ExtraDataObjects(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x18);
    return self;
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_ctor_ExtraDataObjects

// @f4 0x1400d1650  bscore/BSTArray.inl:43
namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_ctor {
extern "C" void BSTArrayBase_ctor(void* p);

struct S { uint32_t f0; char pad[0x14]; };

S* BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_ctor(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x18);
    return self;
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_ctor

// @f4 0x1400d1680  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1400d16f0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_ctor_uint {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 280);
    return storage;
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1400d1760  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSTSmallArray_SubgraphHandle_2_BSTArrayHeapAllocator_ctor {
void BSTArray_InitialSetup_BSTSmallArray(void*, int, int);
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);

void* BSTArray_BSTSmallArray_SubgraphHandle_2_BSTArrayHeapAllocator_ctor(void* apArg1, int aiReserveSize, int aiInitialSize)
{
    BSTArrayHeapAllocator_ctor(apArg1);
    BSTArrayBase_ctor((uint8_t*)apArg1 + 0x10);
    BSTArray_InitialSetup_BSTSmallArray(apArg1, aiReserveSize, aiInitialSize);
    return apArg1;
}
}   // namespace ns_BSTArray_BSTSmallArray_SubgraphHandle_2_BSTArrayHeapAllocator_ctor

// @f4 0x1400d17b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_RefrInteraction {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_RefrInteraction(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_RefrInteraction

// @f4 0x1400d17d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_AITimeStamp_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_ctor

// @f4 0x1400d17f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_ctor_ExtraDataObjects {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPoint3_BSTArrayHeapAllocator_ctor_ExtraDataObjects(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_ctor_ExtraDataObjects

// @f4 0x1400d1810  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_bool_BSScrapArrayAllocator_ctor_ExtraDataObjects {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_bool_BSScrapArrayAllocator_ctor_ExtraDataObjects(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 1);
    return storage;
}
}   // namespace ns_BSTArray_bool_BSScrapArrayAllocator_ctor_ExtraDataObjects
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1400d1ae0  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_ctor_BGSMaterialType {
void BSTScatterTableBase_ctor_BGSMaterialType(void* apThis);

void* BSTDefaultScatterTable_ctor_BGSMaterialType(void* apThis)
{
	BSTScatterTableBase_ctor_BGSMaterialType(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_ctor_BGSMaterialType

// @f4 0x1400d1b20  bscore/bsthashmap.h:455
namespace ns_BSTHashMap_ctor_BGSMaterialType {
extern "C" void BSTScatterTableBase_ctor_BGSMaterialType(void* p);

struct S { char pad[8]; };

S* BSTHashMap_ctor_BGSMaterialType(S* self)
{
    BSTScatterTableBase_ctor_BGSMaterialType((char*)self + 8);
    return self;
}
}   // namespace ns_BSTHashMap_ctor_BGSMaterialType

// @f4 0x1400d1b60  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BGSMaterialType {
void BSTScatterTableBase_ctor_BGSMaterialType(void*);

void* BSTHashMapBase_ctor_BGSMaterialType(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BGSMaterialType(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BGSMaterialType

// @f4 0x1400d1bc0  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_BGSMaterialType {
void BSTScatterTableBase_ctor_BGSMaterialType(void* apThis);

void* BSTScatterTable_ctor_BGSMaterialType(void* apThis)
{
	BSTScatterTableBase_ctor_BGSMaterialType(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_BGSMaterialType

// @f4 0x1400d1c00  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BGSMaterialType {
extern char BSTScatterTableKernel_deadbeef_BSMagicShaderParticles;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_BGSMaterialType(Table* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < auiSize) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &BSTScatterTableKernel_deadbeef_BSMagicShaderParticles;
    Entry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_BGSMaterialType

// @f4 0x1400d1d30  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_ExtraAnimSounds {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_2(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_ExtraAnimSounds(TargetObject* object, void* aKey, void** aValue)
{
    BSFixedString_ctor_2(object, aKey);
    object->unknown008 = *aValue;
    if (*aValue != NULL)
        _InterlockedIncrement((long*)*aValue);
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_ExtraAnimSounds

// @f4 0x1400d1d90  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_ExtraAnimSounds {
extern "C" void BSFixedString_ctor_2(void* destination, const void* source);

// src: reasoned name; initializes three fields and retains the shared reference.
void* InitializeWithSharedReference(void** destination, void* apNext,
                                    const void* aKey, long* const* aValue)
{
    BSFixedString_ctor_2(destination, aKey);
    destination[1] = *aValue;
    long* count = *aValue;
    if (count)
        _InterlockedIncrement(count);
    destination[2] = apNext;
    return destination;
}
}   // namespace ns_BSTScatterTableEntry_ctor_ExtraAnimSounds

// @f4 0x1400d1e70  bscore/BSTSmallArray.inl:154
namespace ns_BSTSmallArray_BSMagicShaderParticles_5_ctor {
void BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_ctor(void* apThis);

void* BSTSmallArray_BSMagicShaderParticles_5_ctor(void* apThis)
{
	BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSTSmallArray_BSMagicShaderParticles_5_ctor

// @f4 0x1400d1e90  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ExtraLinkedRef_LinkedRef_1_ctor {
void BSTArrayBase_ctor(void*);

struct S { uint32_t f0; char pad[0x14]; };

void* BSTSmallArray_ExtraLinkedRef_LinkedRef_1_ctor(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x18);
    return self;
}
}   // namespace ns_BSTSmallArray_ExtraLinkedRef_LinkedRef_1_ctor

// @f4 0x1400d1ec0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ExtraLinkedRefChildren_LinkedRefChild_1_ctor {
void BSTArrayBase_ctor(void*);

struct S { uint32_t f0; char pad[0x14]; };

void* BSTSmallArray_ExtraLinkedRefChildren_LinkedRefChild_1_ctor(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x18);
    return self;
}
}   // namespace ns_BSTSmallArray_ExtraLinkedRefChildren_LinkedRefChild_1_ctor

// @f4 0x1400d1ef0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_SubgraphHandle_2_ctor_ExtraDataObjects {
void BSTArrayBase_ctor(void*);

struct S { uint32_t f0; char pad[0x14]; };

void* BSTSmallArray_SubgraphHandle_2_ctor_ExtraDataObjects(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x18);
    return self;
}
}   // namespace ns_BSTSmallArray_SubgraphHandle_2_ctor_ExtraDataObjects

// @f4 0x1400d1f20  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_SubgraphIdentifier_2_ctor {
void BSTArrayBase_ctor(void*);

struct S { uint32_t f0; char pad[0x14]; };

void* BSTSmallArray_SubgraphIdentifier_2_ctor(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor((char*)self + 0x18);
    return self;
}
}   // namespace ns_BSTSmallArray_SubgraphIdentifier_2_ctor

// @f4 0x1400d20a0  bscore/bsttuple.h:31
namespace ns_BSTTuple_BSFixedString_TESForm_ctor_ExtraDataObjects {
void BSFixedString_ctor_2(void*, void*);

struct S { char pad[8]; void* p8; };

void* BSTTuple_BSFixedString_TESForm_ctor_ExtraDataObjects(S* self, void* arOtherPair)
{
    BSFixedString_ctor_2(self, arOtherPair);
    self->p8 = *(void**)((char*)arOtherPair + 8);
    return self;
}
}   // namespace ns_BSTTuple_BSFixedString_TESForm_ctor_ExtraDataObjects

// @f4 0x1400d20d0  bscore/bsttuple.h:29
namespace ns_BSTTuple_BSFixedString_TESForm_ctor_ExtraDataObjects_2 {
void BSFixedString_ctor(void* apThis);

void* BSTTuple_BSFixedString_TESForm_ctor_ExtraDataObjects_2(void* apThis)
{
	BSFixedString_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSTTuple_BSFixedString_TESForm_ctor_ExtraDataObjects_2

// @f4 0x1400d20f0  bscore/bsttuple.h:30
namespace ns_BSTTuple_BSFixedString_BSFixedString_ctor_ExtraDataObjects {
void BSFixedString_ctor_2(NiObject* object1, NiObject* object2);

NiObject* BSTTuple_BSFixedString_BSFixedString_ctor_ExtraDataObjects(NiObject* object1, NiObject* arFirst, NiObject* arSecond)
{
    BSFixedString_ctor_2(object1, arFirst);
    BSFixedString_ctor_2(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8), arSecond);
    return object1;
}
}   // namespace ns_BSTTuple_BSFixedString_BSFixedString_ctor_ExtraDataObjects

// @f4 0x1400d2120  bscore/bsttuple.h:29
namespace ns_BSTTuple_BSFixedString_BSFixedString_ctor_ExtraDataObjects_2 {
void BSFixedString_ctor(void*);

void* BSTTuple_BSFixedString_BSFixedString_ctor_ExtraDataObjects_2(char* self)
{
    BSFixedString_ctor(self);
    BSFixedString_ctor(self + 8);
    return self;
}
}   // namespace ns_BSTTuple_BSFixedString_BSFixedString_ctor_ExtraDataObjects_2

// @f4 0x1400d2280  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_hknpBodyId_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ScratchAllocator
{
    void* dispatch;
    void* slab;
    int32_t maximumInlineSize;
    uintptr_t cursor;
    uintptr_t limit;
};

void* hkLifoAllocator_allocateFromNewSlab(ScratchAllocator* allocator, int32_t bytes);

inline void* AllocateScratch(uint32_t count)
{
    ScratchAllocator* allocator = static_cast<ScratchAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (count * sizeof(uint32_t) + 127u) & ~127u;
    const uintptr_t cursor = allocator->cursor;
    const uintptr_t next = cursor + bytes;
    if (bytes > allocator->maximumInlineSize || next > allocator->limit)
        return hkLifoAllocator_allocateFromNewSlab(allocator, bytes);
    allocator->cursor = next;
    return reinterpret_cast<void*>(cursor);
}

struct ScratchArray
{
    void* data;
    uint32_t size;
    int32_t capacityAndFlags;
    void* allocation;
    uint32_t initialCapacity;
};

ScratchArray* hkLocalArray_hknpBodyId_ctor(ScratchArray* array, int32_t capacity)
{
    const int32_t externalStorage = INT32_MIN;
    array->capacityAndFlags = externalStorage;
    array->initialCapacity = capacity;
    array->data = 0;
    array->size = 0;

    void* storage = capacity ? AllocateScratch(capacity) : 0;
    array->data = storage;
    array->allocation = storage;
    array->capacityAndFlags = capacity | externalStorage;
    return array;
}
}   // namespace ns_hkLocalArray_hknpBodyId_ctor

// @f4 0x1400d23e0  bspathfinding/BSPathingSpline.h:161
namespace ns_BSPathingSpline_ctor {
class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;  // origin point (0, 0, 0)

// Five points followed by a distance that starts out as the largest float.
struct BSPathingSpline
{
    NiPoint3 points[5];
    float fOneOverDeltaSqrXYLength;
};

// Constructor: resets every point to the origin and the distance to FLT_MAX.
BSPathingSpline* BSPathingSpline_ctor(BSPathingSpline* self)
{
    for (int i = 0; i < 5; ++i)
        self->points[i] = NiPoint3_ZERO;
    self->fOneOverDeltaSqrXYLength = 3.402823466e+38F;
    return self;
}
}   // namespace ns_BSPathingSpline_ctor

// @f4 0x1400d24b0  bspathfinding/BSPathingSpline.h:50
namespace ns_BSPathingSplineKey_ctor {
struct NiPoint3;
struct BSPathingSplineKey;
struct Arg2;

struct NiPoint3
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct BSPathingSplineKey
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int Tangent_x;
	unsigned int Tangent_y;
	unsigned int Tangent_z;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

BSPathingSplineKey* BSPathingSplineKey_ctor(BSPathingSplineKey* apThis, const NiPoint3& aLocation, Arg2* aTangent)
{
	apThis->u0 = aLocation.u0;
	apThis->u4 = aLocation.u4;
	apThis->u8 = aLocation.u8;
	apThis->Tangent_x = aTangent->u0;
	apThis->Tangent_y = aTangent->u4;
	apThis->Tangent_z = aTangent->u8;
	return apThis;
}
}   // namespace ns_BSPathingSplineKey_ctor

// @f4 0x1400d24e0  bsmain/BSSpline.h:118
namespace ns_BSSpline_ctor {
// src: PDB 1.10.155
enum SPLINE_TYPE {
    SPLINE_TYPE_BEZIER = 0,
    SPLINE_TYPE_HERMITE = 1,
    SPLINE_TYPE_CATMULLROM = 2,
    SPLINE_TYPE_BSPLINE = 3,
    SPLINE_TYPE_COUNT = 4
};

// src: D3DX9 math library: the game's matrix type.
struct D3DXMATRIX {
    float m[4][4];
};

// src: PDB 1.10.155  BSTArray<T, Allocator> is the heap block and the element count.
template <class T, class Allocator>
struct __declspec(align(8)) BSTArray {
    Allocator allocator;
    BSTArrayBase elements;
};

// src: PC_PDB_2019 0x1400d24e0
class BSSpline {
public:
    BSSpline(SPLINE_TYPE splineType);

    BSTArray<NiPoint3, BSTArrayHeapAllocator> ControlPoints;
    SPLINE_TYPE eSplineType;
    D3DXMATRIX fBasisMatrix;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

extern __declspec(align(16)) D3DXMATRIX MatBezier;  // MatBezier
extern __declspec(align(16)) D3DXMATRIX MatHermite_ExtraDataObjects;  // MatHermite
extern __declspec(align(16)) D3DXMATRIX MatCatMullRom;  // MatCatMullRom
extern __declspec(align(16)) D3DXMATRIX MatBSpline;  // MatBSpline

BSSpline::BSSpline(SPLINE_TYPE aeSplineType)
{
    BSTArrayHeapAllocator_ctor(&ControlPoints.allocator);
    BSTArrayBase_ctor(&ControlPoints.elements);
    eSplineType = aeSplineType;
    switch (aeSplineType) {
    case SPLINE_TYPE_BEZIER:
        memcpy(&fBasisMatrix, &MatBezier, sizeof(D3DXMATRIX));
        break;
    case SPLINE_TYPE_HERMITE:
        memcpy(&fBasisMatrix, &MatHermite_ExtraDataObjects, sizeof(D3DXMATRIX));
        break;
    case SPLINE_TYPE_CATMULLROM:
        memcpy(&fBasisMatrix, &MatCatMullRom, sizeof(D3DXMATRIX));
        break;
    case SPLINE_TYPE_BSPLINE:
        memcpy(&fBasisMatrix, &MatBSpline, sizeof(D3DXMATRIX));
        break;
    default:
        memcpy(&fBasisMatrix, &MatCatMullRom, sizeof(D3DXMATRIX));
        break;
    }
}
}   // namespace ns_BSSpline_ctor

// @f4 0x1400d2640  shared/extradata/ExtraDataObjects.cpp:4518
namespace ns_BaseNameParserFunc_ctor {
extern "C" void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSTArrayHeapAllocator* allocator, const char* text, uint32_t flags);

// src: reasoned name from the zero initialization and nonempty string check.
BSTArrayHeapAllocator* InitializeAllocatorFromString(BSTArrayHeapAllocator* allocator, const char* apName)
{
    allocator->data = 0;
    allocator->capacity = 0;
    if (apName && *apName)
        BSStringT_char_1_DynamicMemoryManagementPol_Set(allocator, apName, 0);
    return allocator;
}
}   // namespace ns_BaseNameParserFunc_ctor

// @f4 0x1400d2870  shared/extradata/ExtraDataObjects.h:3846
namespace ns_ExtraAnimSounds_SoundData_ctor_ExtraDataObjects {
void BSFixedString_ctor(void*);

struct SoundData { uint32_t f0; char pad[4]; char arr[8]; uint32_t f10; };

void* ExtraAnimSounds_SoundData_ctor(SoundData* self)
{
    self->f0 = 0;
    BSFixedString_ctor((char*)self + 8);
    self->f10 = 0;
    return self;
}
}   // namespace ns_ExtraAnimSounds_SoundData_ctor_ExtraDataObjects

// @f4 0x1400d28d0
namespace ns_BSScrapArray_bhkNPCollisionObject_dtor {
struct BhkNPCollisionObject;  // bhkNPCollisionObject
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<bhkNPCollisionObject*, BSScrapArrayAllocator>
struct BhkNPCollisionObjectPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_bhkNPCollisionObject_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BhkNPCollisionObjectPtrArrayScrap::BSScrapArray_bhkNPCollisionObject_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_bhkNPCollisionObject_dtor

// @f4 0x1400d2900
namespace ns_BSScrapArray_IKeywordFormBase_dtor {
struct IKeywordFormBase;  // IKeywordFormBase
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<IKeywordFormBase*, BSScrapArrayAllocator>
struct IKeywordFormBasePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_IKeywordFormBase_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void IKeywordFormBasePtrArrayScrap::BSScrapArray_IKeywordFormBase_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_IKeywordFormBase_dtor

// @f4 0x1400d2930
namespace ns_BSScrapArray_SubgraphIdentifier_dtor {
struct SubgraphIdentifier;  // SubgraphIdentifier
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>
struct SubgraphIdentifierArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_SubgraphIdentifier_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void SubgraphIdentifierArrayScrap::BSScrapArray_SubgraphIdentifier_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_SubgraphIdentifier_dtor

// @f4 0x1400d2960
namespace ns_BSScrapArray_BSStaticStringT_260_dtor {
extern void BSTArrayBase_dtor(uint64_t);
extern void BSScrapArrayAllocator_Deallocate(uint64_t);

void BSScrapArray_BSStaticStringT_260_dtor(int64_t self)
{
  int64_t *value1;
  uint64_t value2;

  if (*(int64_t *)(self + 8) != 0) {
    if (*(uint32_t *)(self + 0x18) != 0) {
      value1 = (int64_t *)(*(int64_t *)(self + 8) + 0x108);
      value2 = (uint64_t)*(uint32_t *)(self + 0x18);
      do {
        if (*value1 != 0) {
          *value1 = 0;
        }
        value1 = value1 + 0x23;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSScrapArrayAllocator_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 0x18) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 0x18));
  return;
}
}   // namespace ns_BSScrapArray_BSStaticStringT_260_dtor

// @f4 0x1400d29c0
namespace ns_BSScrapArray_bool_dtor {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<bool, BSScrapArrayAllocator>
struct BoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_bool_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BoolArrayScrap::BSScrapArray_bool_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_bool_dtor

// @f4 0x1400d29f0  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_SayOnceTopicInfos_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_SayOnceTopicInfos_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_SayOnceTopicInfos_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_SayOnceTopicInfos_dtor

// @f4 0x1400d2a90  bscore/BSTArray.inl:155
namespace ns_BSTArray_CellGrassData_BSTArrayHeapAllocator_dtor {
struct CellGrassData;  // CellGrassData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CellGrassData*, BSTArrayHeapAllocator>
struct CellGrassDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CellGrassData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CellGrassDataPtrArray::BSTArray_CellGrassData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CellGrassData_BSTArrayHeapAllocator_dtor

// @f4 0x1400d2ad0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_dtor {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);
struct S { uint32_t flags; char pad4[4]; void* field08; char pad10[32]; uint32_t count; };
void BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_dtor(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->count = 0;
    }
    return BSTArrayBase_dtor(&self->count);
}
}   // namespace ns_BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_dtor

// @f4 0x1400d2b10  bscore/BSTArray.inl:155
namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_dtor {
struct DismemberedLimb;  // DismemberedLimb
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<DismemberedLimb*, BSTArrayHeapAllocator>
struct DismemberedLimbPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_DismemberedLimb_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DismemberedLimbPtrArray::BSTArray_DismemberedLimb_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_dtor

// @f4 0x1400d2b50  bscore/BSTArray.inl:155
namespace ns_BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_dtor {
struct ScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArrayStorage {
    ScrapArrayAllocator allocator;
    BSTArrayBase elements;
};

void BSScrapArrayAllocator_Deallocate(ScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* elements);

// src: reasoned name from releasing the scrap allocation and destroying the array base.
void DestroyScrapArrayStorage(ScrapArrayStorage* array)
{
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->elements.size = 0;
    }
    BSTArrayBase_dtor(&array->elements);
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_dtor

// @f4 0x1400d2b80  bscore/BSTArray.inl:155
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_dtor {
struct ScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArrayStorage {
    ScrapArrayAllocator allocator;
    BSTArrayBase elements;
};

void BSScrapArrayAllocator_Deallocate(ScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* elements);

// src: reasoned name from releasing the scrap allocation and destroying the array base.
void DestroyScrapArrayStorage(ScrapArrayStorage* array)
{
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->elements.size = 0;
    }
    BSTArrayBase_dtor(&array->elements);
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_dtor

// @f4 0x1400d2bb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TESObjectREFR_uint {
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215Uint;  // BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,uint>, BSTArrayHeapAllocator>
struct BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_TESObjectREFR_uint();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleBSPointerHandleTESObjectREFRBSUntypedPointerHandle215UintArray::BSTArray_dtor_TESObjectREFR_uint()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_TESObjectREFR_uint

// @f4 0x1400d2bf0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_dtor {
struct BreakableFXManager_ActiveFX;  // BreakableFXManager::ActiveFX
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>
struct BreakableFXManager_ActiveFXArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BreakableFXManager_ActiveFXArray::BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_dtor

// @f4 0x1400d2c30  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_dtor {
struct BGSRefAliasInstanceData;  // BGSRefAliasInstanceData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSRefAliasInstanceData, BSTArrayHeapAllocator>
struct BGSRefAliasInstanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSRefAliasInstanceDataArray::BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSRefAliasInstanceData_BSTArrayHeapAllocator_dtor

// @f4 0x1400d2c70  bscore/BSTArray.inl:155
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_dtor {
struct FACTION_RANK;  // FACTION_RANK
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<FACTION_RANK, BSTArrayHeapAllocator>
struct FACTION_RANKArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_FACTION_RANK_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void FACTION_RANKArray::BSTArray_FACTION_RANK_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_dtor

// @f4 0x1400d2cb0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_dtor {
struct ExtraGuardedRefData_GuardInfo;  // ExtraGuardedRefData::GuardInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<ExtraGuardedRefData::GuardInfo, BSTArrayHeapAllocator>
struct ExtraGuardedRefData_GuardInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void ExtraGuardedRefData_GuardInfoArray::BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_dtor

// @f4 0x1400d2cf0  bscore/BSTArray.inl:155
namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_dtor {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace ns_BSTArray_ExtraLinkedRef_LinkedRef_BSTSmallArrayHeapAllocator_16_dtor

// @f4 0x1400d2d30  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ExtraLinkedRefChildren {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);
struct S { uint32_t flags; char pad4[4]; void* field08; char pad10[8]; uint32_t count; };
void BSTArray_dtor_ExtraLinkedRefChildren(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->count = 0;
    }
    return BSTArrayBase_dtor(&self->count);
}
}   // namespace ns_BSTArray_dtor_ExtraLinkedRefChildren

// @f4 0x1400d2d70  bscore/BSTArray.inl:155
namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_dtor {
struct MarkerUsedData;  // MarkerUsedData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<MarkerUsedData, BSTArrayHeapAllocator>
struct MarkerUsedDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_MarkerUsedData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void MarkerUsedDataArray::BSTArray_MarkerUsedData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_MarkerUsedData_BSTArrayHeapAllocator_dtor

// @f4 0x1400d2db0  bscore/BSTArray.inl:155
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_dtor {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);
struct S { uint32_t flags; char pad4[4]; void* field08; char pad10[8]; uint32_t count; };
void BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_dtor(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->count = 0;
    }
    return BSTArrayBase_dtor(&self->count);
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_16_dtor

// @f4 0x1400d2df0  bscore/BSTArray.inl:155
namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_dtor {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
extern "C" void BSTArrayBase_dtor(void*);
struct S { uint32_t flags; char pad4[4]; void* field08; char pad10[8]; uint32_t count; };
void BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_dtor(S* self)
{
    void* p = (self->flags & 0x80000000) ? (void*)&self->field08 : self->field08;
    if (p) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->count = 0;
    }
    return BSTArrayBase_dtor(&self->count);
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSTSmallArrayHeapAllocator_16_dtor

// @f4 0x1400d2e30  bscore/BSTArray.inl:155
namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_dtor {
struct ScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArrayStorage {
    ScrapArrayAllocator allocator;
    BSTArrayBase elements;
};

void BSScrapArrayAllocator_Deallocate(ScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* elements);

// src: reasoned name from releasing the scrap allocation and destroying the array base.
void DestroyScrapArrayStorage(ScrapArrayStorage* array)
{
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->elements.size = 0;
    }
    BSTArrayBase_dtor(&array->elements);
}
}   // namespace ns_BSTArray_SubgraphIdentifier_BSScrapArrayAllocator_dtor

// @f4 0x1400d2e60  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_dtor {
struct Entry
{
    char pad00[0x108];
    void* object;                   // 0x108
    char pad110[8];
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

struct Owner
{
    void* unknown00;                // 0x00
    Entry* data;          // 0x08
    uint32_t capacity;              // 0x10
    uint32_t pad14;
    BSTArrayBase_dtor_ base;    // 0x18
};

void BSScrapArrayAllocator_Deallocate(Owner* owner) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

void BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_dtor(Owner* owner)
{
    Entry* entry = owner->data;
    if (entry)
    {
        uint32_t count = owner->base.size;
        for (uint32_t i = 0; i < count; ++i)
        {
            if (entry[i].object)
                entry[i].object = 0;
        }
        BSScrapArrayAllocator_Deallocate(owner);
        owner->base.size = 0;
    }
    BSTArrayBase_dtor(&owner->base);
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_dtor

// @f4 0x1400d2ec0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTSmallArray_SubgraphHandle_2_BSTArrayHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400d2ec0
// BSTArray<BSTSmallArray<SubgraphHandle,2>, BSTArrayHeapAllocator>::~BSTArray() (Shared/ExtraData/ExtraDataObjects.cpp):
// destroys the inner arrays, frees the heap block, then the BSTArrayBase and BSTArrayHeapAllocator parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};


template class BSTArray<BSTSmallArray<SubgraphHandle, 2>, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_BSTSmallArray_SubgraphHandle_2_BSTArrayHeapAllocator_dtor

// @f4 0x1400d2f60  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_RefrInteraction {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct RefrInteraction {
    virtual ~RefrInteraction();

    long uiRefCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_RefrInteraction(RefCountedItemArray* array)
{
    RefrInteraction** items = static_cast<RefrInteraction**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                RefrInteraction* item = *items;
                if (item && _InterlockedDecrement(&item->uiRefCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_RefrInteraction

// @f4 0x1400d2fe0  bscore/BSTArray.inl:155
namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_dtor {
struct AITimeStamp;  // AITimeStamp
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<AITimeStamp, BSTArrayHeapAllocator>
struct AITimeStampArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_AITimeStamp_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void AITimeStampArray::BSTArray_AITimeStamp_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_dtor

// @f4 0x1400d3020  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_dtor {
struct NiPoint3;  // NiPoint3
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NiPoint3, BSTArrayHeapAllocator>
struct NiPoint3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiPoint3_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NiPoint3Array::BSTArray_NiPoint3_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_dtor

// @f4 0x1400d3060  bscore/BSTArray.inl:155
namespace ns_BSTArray_bool_BSScrapArrayAllocator_dtor {
struct ScrapArrayAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

struct ScrapArrayStorage {
    ScrapArrayAllocator allocator;
    BSTArrayBase elements;
};

void BSScrapArrayAllocator_Deallocate(ScrapArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* elements);

// src: reasoned name from releasing the scrap allocation and destroying the array base.
void DestroyScrapArrayStorage(ScrapArrayStorage* array)
{
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->elements.size = 0;
    }
    BSTArrayBase_dtor(&array->elements);
}
}   // namespace ns_BSTArray_bool_BSScrapArrayAllocator_dtor

// @f4 0x1400d3290  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSFixedString_bool_SubgraphIdentifier_BSTObjectArenaHeapAlloc {
struct BSFixedString {
    const char* data;
    ~BSFixedString();
};
struct QueueElem {
    BSFixedString name;
    uint64_t payload[2];
};

struct QueuePage {
    QueueElem items[32];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy BSFixedString-keyed paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 32) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_BSFixedString_bool_SubgraphIdentifier_BSTObjectArenaHeapAlloc

// @f4 0x1400d33b0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSMagicShaderParticles {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSMagicShaderParticles(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSMagicShaderParticles(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSMagicShaderParticles(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSMagicShaderParticles

// @f4 0x1400d3470  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSActionData {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BGSActionData(TableEntry* entry, void** value);
void BSFixedString_dtor(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BGSActionData(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BGSActionData(entry, &entry->value);
                entry->next = NULL;
                BSFixedString_dtor(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSActionData

// @f4 0x1400d35c0
namespace ns_BSTSmallArray_BSMagicShaderParticles_5_dtor {
// BSTSmallArray_BSMagicShaderParticles_5_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_BSMagicShaderParticles_5_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray::BSTSmallArray_BSMagicShaderParticles_5_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_BSMagicShaderParticles_5_dtor

// @f4 0x1400d3600
namespace ns_BSTSmallArray_ExtraLinkedRef_LinkedRef_1_dtor {
// BSTSmallArray_ExtraLinkedRef_LinkedRef_1_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_ExtraLinkedRef_LinkedRef_1_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTSmallArray_ExtraLinkedRef_LinkedRef_1_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_ExtraLinkedRef_LinkedRef_1_dtor

// @f4 0x1400d3640
namespace ns_BSTSmallArray_ExtraLinkedRefChildren_LinkedRefChild_1_dtor {
// BSTSmallArray_ExtraLinkedRefChildren_LinkedRefChild_1_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_ExtraLinkedRefChildren_LinkedRefChild_1_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTSmallArray_ExtraLinkedRefChildren_LinkedRefChild_1_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_ExtraLinkedRefChildren_LinkedRefChild_1_dtor

// @f4 0x1400d3680
namespace ns_BSTSmallArray_SubgraphHandle_2_dtor {
// BSTSmallArray_SubgraphHandle_2_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_SubgraphHandle_2_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTSmallArray_SubgraphHandle_2_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_SubgraphHandle_2_dtor

// @f4 0x1400d36c0
namespace ns_BSTSmallArray_SubgraphIdentifier_2_dtor {
// BSTSmallArray_SubgraphIdentifier_2_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray {
    void BSTSmallArray_SubgraphIdentifier_2_dtor();

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray::BSTSmallArray_SubgraphIdentifier_2_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_SubgraphIdentifier_2_dtor

// @f4 0x1400d3810  bsresource/BSResourceEntryDB.h:351
namespace ns_BSResource_RHandleType_dtor_LipSynchAnim {
extern "C" bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(EntryNode* apEntry);
extern "C" void BSResource_EntryQueue_Push_LipSynchAnim(void* apQueue, EntryNode* apEntry);

struct QueueSlot {
    EntryNode* pHead;
    EntryNode** ppTail;
    uint64_t uiLock;

    void Push(EntryNode* apEntry) {
        BSResource_EntryQueue_Push_LipSynchAnim(this, apEntry);
    }
};

struct BucketQueue {
    QueueSlot Buckets[2];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryNode* apEntry) {
        uint32_t s = uiStep + (2U - 1U);
        Buckets[s & (2U - 1U)].Push(apEntry);
    }
};

struct EntryDBMgr {
    uint64_t aHeader[1248];
    BucketQueue ReleaseQueue;
};

extern "C" EntryDBMgr* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

struct RHandle {
    EntryNode* pEntry;
    ~RHandle();
};

// src: PC_PDB_2019 0x1400d3810
RHandle::~RHandle() {
    EntryNode* entry = pEntry;
    if (entry) {
        EntryDBMgr* db = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(entry)) {
            db->ReleaseQueue.Push(entry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_LipSynchAnim

// @f4 0x1400d3870  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// Frees the buffer's block and marks the buffer empty.
void hkArray_hknpBodyId_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hknpBodyId_hkContainerHeapAllocator_dtor

// @f4 0x1400d39c0  bsmain/BSSpline.h:146
namespace ns_BSSpline_dtor {
struct BSSpline : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSSpline* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSSpline_dtor(BSSpline* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSSpline_dtor

// @f4 0x1400d3a00
namespace ns_BaseNameParserFunc_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BaseNameParserFunc_dtor(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace ns_BaseNameParserFunc_dtor

// @f4 0x1400d3a80
namespace ns_DismemberedLimb_dtor {
extern void BSFixedString_dtor(void*);
extern void BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_dtor(void*);


void DismemberedLimb_dtor(DismemberedLimb* self)
{
    BSFixedString_dtor((char*)self + 0x18);
    BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_DismemberedLimb_dtor

// @f4 0x1400d3ae0
namespace ns_ExtraCellGrassData_dtor {
// addr: 0x1400d3ae0
// src: RTTI


extern void* BSExtraData_vftable[];
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);

struct IOTask
{
    virtual void Release(int flags);

    uint8_t unk08[0x28];
    long iRefCount;
};

template <class T>
struct SmartPtr
{
    ~SmartPtr()
    {
        T* p = ptr;
        if (p)
        {
            uint32_t newCount = _InterlockedDecrement(&p->iRefCount);
            if (newCount == 0)
                p->Release(1);
        }
    }

    T* ptr;
};

template <class T>
struct Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
    ~Array()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct BSExtraData
{
    void* vftable;
    BSExtraData* pNext;
    uint16_t flags;
    uint8_t type;

    ~BSExtraData()
    {
        vftable = BSExtraData_vftable;
    }
};

struct ExtraCellGrassData : BSExtraData
{
    Array<void*> items;
    SmartPtr<IOTask> task;

    void ExtraCellGrassData_dtor();
};

void ExtraCellGrassData::ExtraCellGrassData_dtor()
{
    task.~SmartPtr<IOTask>();
    items.~Array<void*>();
    BSExtraData::~BSExtraData();
}
}   // namespace ns_ExtraCellGrassData_dtor

// @f4 0x1400d3bb0
namespace ns_ExtraFriendHits_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct ExtraFriendHits_dtor_Array {
    ~ExtraFriendHits_dtor_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class ExtraFriendHits : public BSExtraData {
public:
    ExtraFriendHits_dtor_Array Hits;
};

void ExtraFriendHits_dtor(ExtraFriendHits* data)
{
    data->Hits.~ExtraFriendHits_dtor_Array();
    data->BSExtraData::~BSExtraData();
}
}   // namespace ns_ExtraFriendHits_dtor

// @f4 0x1400d3c00
namespace ns_ExtraFurnitureEntryData_dtor {
struct R { char pad[0x30]; long refs; };
void ExtraFurnitureEntryData_dtor(char* self)
{
    R* p = *(R* *)&((fields::ExtraFurnitureEntryData *)self)->spFurnitureTextData_pPtr;
    if (p) {
        if (_InterlockedDecrement(&p->refs) == 0) {
            delete reinterpret_cast<IOTask*>(p);
        }
    }
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace ns_ExtraFurnitureEntryData_dtor

// @f4 0x1400d3c50
namespace ns_ExtraGroupConstraint_dtor {
extern "C" void BSFixedString_dtor(void* a);
void ExtraGroupConstraint_dtor(char* self)
{
    BSFixedString_dtor(self + 0x28);
    BSFixedString_dtor(self + 0x20);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace ns_ExtraGroupConstraint_dtor

// @f4 0x1400d3c90
namespace ns_ExtraInputEnableLayer_dtor {
struct ExtraInputEnableLayer;

struct ExtraInputEnableLayer
{
	void** pVtable;
	char pad08[0x10];
	unsigned __int64 pLayer;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSExtraData_vftable[];
unsigned int BSInputEnableLayer_DecRef(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);

void ExtraInputEnableLayer_dtor(ExtraInputEnableLayer* apThis)
{
	unsigned __int64 u182 = apThis->pLayer;
	if (u182)
	{
	unsigned int decRef = BSInputEnableLayer_DecRef(u182);
	if (!(unsigned int)decRef)
	{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)u182, false);
	}
	apThis->pVtable = BSExtraData_vftable;
	return;
	}
	apThis->pVtable = BSExtraData_vftable;
}
}   // namespace ns_ExtraInputEnableLayer_dtor

// @f4 0x1400d3d10
namespace ns_ExtraInstanceData_dtor {
struct R { void* vt; long refs; };
void ExtraInstanceData_dtor(char* self)
{
    R* p = *(R* *)&((fields::ExtraInstanceData *)self)->spData_pPtr;
    if (p) {
        if (_InterlockedDecrement(&p->refs) == 0) {
            delete reinterpret_cast<TBO_InstanceData*>(p);
        }
    }
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace ns_ExtraInstanceData_dtor

// @f4 0x1400d3d50
namespace ns_ExtraInteraction_dtor {
extern "C" void BSTArray_dtor_RefrInteraction(void* a);
void ExtraInteraction_dtor(char* self)
{
    BSTArray_dtor_RefrInteraction(self + 0x18);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace ns_ExtraInteraction_dtor

// @f4 0x1400d3e20
namespace ns_ExtraLocationRefType_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct ExtraLocationRefType_dtor_Array {
    ~ExtraLocationRefType_dtor_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class ExtraLocationRefType : public BSExtraData {
public:
    ExtraLocationRefType_dtor_Array LocRefTypeA;
};

void ExtraLocationRefType_dtor(ExtraLocationRefType* data)
{
    data->LocRefTypeA.~ExtraLocationRefType_dtor_Array();
    data->BSExtraData::~BSExtraData();
}
}   // namespace ns_ExtraLocationRefType_dtor

// @f4 0x1400d3eb0
namespace ns_ExtraOcclusionShape_dtor {
struct R { void* vt; long refs; };
void ExtraOcclusionShape_dtor(char* self)
{
    R* p = *(R* *)&((fields::ExtraOcclusionShape *)self)->spShape_m_pObject;
    if (p) {
        if (_InterlockedDecrement(&p->refs) == 0) {
            void** vt = (void**)p->vt;
            ((void (*)(R*))vt[1])(p);
        }
    }
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}
}   // namespace ns_ExtraOcclusionShape_dtor

// @f4 0x1400d3f10
struct R { void* vt; long refs; };
void ExtraPortal_dtor(char* self)
{
    R* p = *(R* *)&((fields::ExtraPortal *)self)->spPortal_m_pObject;
    if (p) {
        if (_InterlockedDecrement(&p->refs) == 0) {
            void** vt = (void**)p->vt;
            ((void (*)(R*))vt[1])(p);
        }
    }
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}

// @f4 0x1400d3f50
namespace ns_ExtraPromotedRef_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct ExtraPromotedRef_dtor_Array {
    ~ExtraPromotedRef_dtor_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class ExtraPromotedRef : public BSExtraData {
public:
    ExtraPromotedRef_dtor_Array PromotedRefOwners;
};

void ExtraPromotedRef_dtor(ExtraPromotedRef* data)
{
    data->PromotedRefOwners.~ExtraPromotedRef_dtor_Array();
    data->BSExtraData::~BSExtraData();
}
}   // namespace ns_ExtraPromotedRef_dtor

// @f4 0x1400d3fd0
namespace ns_ExtraReservedMarkers_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class BSExtraData
{
public:
    virtual ~BSExtraData() throw() {}

    BSExtraData* next;        // 0x08
};

class ExtraWithArray : public BSExtraData
{
public:
    void ExtraReservedMarkers_dtor();

    char pad10[8];
    LocalBSTArray<void*> items;    // 0x18
};

void ExtraWithArray::ExtraReservedMarkers_dtor()
{
    this->ExtraWithArray::~ExtraWithArray();
}
}   // namespace ns_ExtraReservedMarkers_dtor

// @f4 0x1400d4020  shared/extradata/ExtraDataObjects.h:2360
extern "C" void ExtraRoomRefData_Clear(void* a);
void ExtraRoomRefData_dtor(char* self)
{
    ((ExtraRoomRefData*)self)->ExtraRoomRefData::ExtraRoomRefData();
    ExtraRoomRefData_Clear(self);
    ((BSExtraData*)self)->BSExtraData::BSExtraData();
}

// @f4 0x1400d4080
namespace ns_ExtraUsedMarkers_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Extra data attached to a form reference.  src: RTTI (vtable)
class BSExtraData {
public:
    virtual ~BSExtraData() {}

    BSExtraData* next;
    uint8_t type;
};

// A BSTArray whose element type needs no destruction.
struct ExtraUsedMarkers_dtor_Array {
    ~ExtraUsedMarkers_dtor_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An extra data entry holding a BSTArray.
class ExtraUsedMarkers : public BSExtraData {
public:
    ExtraUsedMarkers_dtor_Array UsedMarkerArray;
};

void ExtraUsedMarkers_dtor(ExtraUsedMarkers* data)
{
    data->UsedMarkerArray.~ExtraUsedMarkers_dtor_Array();
    data->BSExtraData::~BSExtraData();
}
}   // namespace ns_ExtraUsedMarkers_dtor

// @f4 0x1400d40d0
namespace ns_REFR_LIGHT_dtor {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// Two reference-counted pointers; REFR_LIGHT_dtor releases them last to first.
struct REFR_LIGHT
{
	NiPointer<NiRefObject> m_first;  // 00
	NiPointer<NiRefObject> m_second;  // 08

	void REFR_LIGHT_dtor();
};

void REFR_LIGHT::REFR_LIGHT_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_REFR_LIGHT_dtor

// @f4 0x1400d4120  bsanimation/BShkbAnimationGraph.h:114
namespace ns_BShkbAnimationGraph_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BShkbAnimationGraph_operator_new(uint64_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_BShkbAnimationGraph_operator_new

// @f4 0x1400d41d0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSAnimationGraphManager_ExtraDataObjects {
struct RefObject {
    void** vtable;
    int field_08;
};

struct RefHolder {
    RefObject* object;
};

// Assigns a reference-counted pointer, releasing the previous target.
RefHolder* BSTSmartPointer_operator_assign_BSAnimationGraphManager_ExtraDataObjects(RefHolder* holder, RefObject* apRhs) {
    RefObject* old = holder->object;
    if (apRhs != old) {
        if (apRhs) {
            _InterlockedIncrement(reinterpret_cast<long*>(&apRhs->field_08));
        }
        holder->object = apRhs;
        if (old) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&old->field_08)) == 0) {
                delete reinterpret_cast<BSAnimationGraphManager*>(old);
            }
        }
    }
    return holder;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSAnimationGraphManager_ExtraDataObjects

// @f4 0x1400d4210  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSInputEnableLayer_ExtraDataObjects {
extern "C" {
uint32_t BSInputEnableLayer_DecRef(void* object);
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void MemoryManager_Deallocate(void* manager, void* object, uint32_t flags);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

// src: reasoned name from the reference count update and zero-count cleanup.
void** AssignIntrusiveReference(void** reference, void* apRhs)
{
    void* previous = *reference;
    if (apRhs != previous) {
        if (apRhs) {
            _InterlockedIncrement(reinterpret_cast<long*>(
                static_cast<unsigned char*>(apRhs) + 4));
        }

        *reference = apRhs;
        if (previous && BSInputEnableLayer_DecRef(previous) == 0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }

    return reference;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSInputEnableLayer_ExtraDataObjects

// @f4 0x1400d4280  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BShkbAnimationGraph_ExtraDataObjects {
struct BShkbAnimationGraph
{
	virtual void* Dtor(unsigned int auiFlags);
	long uiRefCount;
};

BShkbAnimationGraph** BSTSmartPointer_operator_assign_BShkbAnimationGraph_ExtraDataObjects(BShkbAnimationGraph** apThis, BShkbAnimationGraph* apRhs)
{
	BShkbAnimationGraph* pOld = *apThis;
	if (apRhs != pOld)
	{
		if (apRhs)
			_InterlockedIncrement(&apRhs->uiRefCount);
		*apThis = apRhs;
		if (pOld && !_InterlockedDecrement(&pOld->uiRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BShkbAnimationGraph_ExtraDataObjects

// @f4 0x1400d42c0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BipedAnim_ExtraDataObjects {
// Intrusive ref-counted smart pointer assignment (refcount at offset 0); frees the old object when its count reaches zero.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

struct RefCountedObject
{
    volatile long refCount;
};

void BipedAnim_dtor(RefCountedObject* a_object);

struct RefCountedPtr
{
    RefCountedObject* ptr;
};

RefCountedPtr* BSTSmartPointer_operator_assign_BipedAnim_ExtraDataObjects(RefCountedPtr* a_this, RefCountedObject* apRhs)
{
    RefCountedObject* old = a_this->ptr;
    if (apRhs != old) {
        if (apRhs) {
            _InterlockedIncrement(&apRhs->refCount);
        }
        a_this->ptr = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            BipedAnim_dtor(old);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
        }
    }
    return a_this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BipedAnim_ExtraDataObjects

// @f4 0x1400d4330  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BShkbHkxDB {
struct IOTask
{
    virtual void unknown000(uint32_t decrement) = 0;
    uint8_t unknown008[0x28];
    long iRefCount;
};

struct RefPointerSlot
{
    IOTask* pointer;
};

RefPointerSlot* BSTSmartPointer_operator_assign_BShkbHkxDB(RefPointerSlot* self, IOTask* apRhs)
{
    IOTask* previous = self->pointer;
    if (apRhs != previous)
    {
        if (apRhs != NULL)
            _InterlockedIncrement(&apRhs->iRefCount);
        self->pointer = apRhs;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->iRefCount) == 0)
                previous->unknown000(1);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BShkbHkxDB

// @f4 0x1400d4370  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_ExtraDataObjects {
struct SharedPayload
{
    void* data;
};

struct SharedAllocation
{
    long references;
    SharedPayload payload;
};

struct SharedPointer
{
    SharedAllocation* allocation;

    SharedPointer& BSTSmartPointer_operator_assign_ExtraAnimSounds(const SharedPointer& source);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(SharedPayload* payload);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

SharedPointer& SharedPointer::BSTSmartPointer_operator_assign_ExtraAnimSounds(const SharedPointer& aRhs)
{
    SharedAllocation* incoming = aRhs.allocation;
    SharedAllocation* previous = allocation;
    if (incoming != previous)
    {
        if (incoming)
        {
            _InterlockedIncrement(&incoming->references);
        }
        allocation = incoming;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
        {
            BSFixedString_dtor(&previous->payload);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, false);
        }
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_ExtraDataObjects

// @f4 0x1400d43f0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_ExtraDataObjects_2 {
extern "C" {
void BSFixedString_dtor(void* payload);
void MemoryManager_UpdateInitState(void* allocator, uint32_t* state);
void MemoryManager_Deallocate(void* allocator, void* block, uint32_t flags);

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

// src: reasoned name from reference counting and allocator calls
long** AssignRefCountedBlock(long** slot, long* apRhs)
{
    long* previous = *slot;
    if (apRhs != previous) {
        if (apRhs)
            _InterlockedIncrement(apRhs);

        *slot = apRhs;

        if (previous && _InterlockedDecrement(previous) == 0) {
            BSFixedString_dtor(previous + 2);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return slot;
}
}   // namespace ns_BSTSmartPointer_operator_assign_ExtraDataObjects_2

// @f4 0x1400d4460  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_TBO_InstanceData_ExtraDataObjects {
struct Counted { void* vtbl; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* BSTSmartPointer_operator_assign_TBO_InstanceData_ExtraDataObjects(Holder* self, Holder* aRhs) {
    Counted* n = aRhs->ptr;
    Counted* o = self->ptr;
    if (n == o) return self;
    if (n) _InterlockedIncrement(&n->refs);
    self->ptr = n;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        delete reinterpret_cast<TBO_InstanceData*>(o);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TBO_InstanceData_ExtraDataObjects

// @f4 0x1400d44c0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSLines_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSLines_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSLines_operator_assign

// @f4 0x1400d4500  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_QueuedFile_operator_assign_ExtraDataObjects {
struct Counted { void* vtbl; char pad[0x28]; volatile long refs; };
struct Holder { Counted* ptr; };
Holder* NiPointer_QueuedFile_operator_assign_ExtraDataObjects(Holder* self, Counted* apObject) {
    Counted* o = self->ptr;
    if (o == apObject) return self;
    if (apObject) _InterlockedIncrement(&apObject->refs);
    self->ptr = apObject;
    if (o && _InterlockedDecrement(&o->refs) == 0) {
        delete reinterpret_cast<IOTask*>(o);
    }
    return self;
}
}   // namespace ns_NiPointer_QueuedFile_operator_assign_ExtraDataObjects

// @f4 0x1400d50c0  bscore/bstarrayalg.inl:29
namespace ns_ArrayQuickSortFunctor_ExtraLinkedRef_LinkedRef_operator_call {
// A 128-bit key: the primary field at 8 and the secondary at 0.
struct CompareKey
{
    uint64_t field0;
    uint64_t field8;
};

// Unsigned lexicographic comparison of two keys, primary field first.
inline bool IsGreater(const CompareKey* a, const CompareKey* b)
{
    return a->field8 == b->field8 ? a->field0 > b->field0 : a->field8 > b->field8;
}

// Stateless comparator object.
struct KeyComparator
{
    int ArrayQuickSortFunctor_ExtraLinkedRef_LinkedRef_operator_call(const CompareKey* a, const CompareKey* b);
};

// src: reasoned name; three-way comparison built from the greater-than test.
int KeyComparator::ArrayQuickSortFunctor_ExtraLinkedRef_LinkedRef_operator_call(const CompareKey* arP0, const CompareKey* arP1)
{
    int result = 0;
    if (IsGreater(arP0, arP1))
        return 1;
    if (IsGreater(arP1, arP0))
        result = -1;
    return result;
}
}   // namespace ns_ArrayQuickSortFunctor_ExtraLinkedRef_LinkedRef_operator_call

// @f4 0x1400d5160  shared/extradata/ExtraDataObjects.cpp:4529
namespace ns_BaseNameParserFunc_operator_call {
// src: reasoned name (from the "BaseName" key). Answers a "BaseName" lookup with the string's text when it is not
// empty; any other key, or an empty string, gives null.

extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* lhs, const char* rhs);

extern const char str_empty[];   // ""

// src: reasoned name (BSStringT-style string: data pointer, 16-bit length with 0xffff = not cached)
struct BaseNameString
{
    uint32_t length() const { return size == 0xffff ? (uint32_t)strlen(data) : size; }
    const char* c_str() const { return data ? data : str_empty; }

    const char* GetBaseName(const char* key) const;

    char* data;       // 00
    uint16_t size;    // 08
};

const char* BaseNameString::GetBaseName(const char* apTag) const
{
    if (apTag && length() && !_stricmp(apTag, "BaseName"))
        return c_str();
    return 0;
}
}   // namespace ns_BaseNameParserFunc_operator_call

// @f4 0x1400d51d0  shared/extradata/ExtraDataObjects.cpp:4257
extern "C" void ExtraAttachedArrows3D_DataItem_FinishLoadGame(void* a, void* b);
int DataItemTraversalFunctor_operator_call(void** self, void* p) { ExtraAttachedArrows3D_DataItem_FinishLoadGame(p, *self); return 1; }

// @f4 0x1400d5370
namespace ns_BSSimpleList_SayOnceTopicInfos_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSSimpleList_SayOnceTopicInfos_dtor(void* object);

void* BSSimpleList_SayOnceTopicInfos_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSSimpleList_SayOnceTopicInfos_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSSimpleList_SayOnceTopicInfos_scalar_deleting_dtor

// @f4 0x1400d53d0
namespace ns_BSStaticStringT_260_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x108];
    void* m108; // +0x108
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, Object*, int);
void MemoryManager_UpdateInitState(void*, void*);

Object* BSStaticStringT_260_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m108 != 0)
    {
        apArg1->m108 = 0;
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSStaticStringT_260_scalar_deleting_dtor

// @f4 0x1400d5430
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_40 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_40(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_40

// @f4 0x1400d5480
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_112 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_112(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSTSmallArrayHeapAllocator_112

// @f4 0x1400d54d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSMagicShaderParticles {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BGSMaterialType*, BSTSmallArray<BSMagicShaderParticles*,5>*>: one slot of the hash table.
struct BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry {
    void* key;
    void* value;
    BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* BSTScatterTableEntry_scalar_deleting_dtor_BSMagicShaderParticles(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry::BSTScatterTableEntry_scalar_deleting_dtor_BSMagicShaderParticles(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSMagicShaderParticles

// @f4 0x1400d5520
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSActionData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSActionData(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSActionData

// @f4 0x1400d5580
namespace ns_BSTSmallArray_BSMagicShaderParticles_5_scalar_deleting_dtor {
class ContainedObjectHolder {
public:
    uint32_t stateFlags;   // +0x00, bit 0x80000000 = object is inline
    void*    object;       // +0x08
    uint8_t  unknown_10[0x20];
    BSTArrayBase array;    // +0x30

    ContainedObjectHolder* BSTSmallArray_BSMagicShaderParticles_5_scalar_deleting_dtor(unsigned int a2);
};

extern int  MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

extern void BSTSmallArrayHeapAllocatorCore_Deallocate(ContainedObjectHolder* holder);
extern void BSTArrayBase_dtor(BSTArrayBase* array);
extern void MemoryManager_UpdateInitState(char* registry, int* state);
extern void MemoryManager_Deallocate(char* registry, ContainedObjectHolder* holder, void* arg3);

ContainedObjectHolder* ContainedObjectHolder::BSTSmallArray_BSMagicShaderParticles_5_scalar_deleting_dtor(unsigned int a2)
{
    void* obj;
    if ((stateFlags & 0x80000000u) != 0) {
        obj = &object;
    } else {
        obj = object;
    }
    if (obj != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        array.size = 0;
    }
    BSTArrayBase_dtor(&array);
    if ((a2 & 1u) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, nullptr);
    }
    return this;
}
}   // namespace ns_BSTSmallArray_BSMagicShaderParticles_5_scalar_deleting_dtor

// @f4 0x1400d5600
namespace ns_BSTSmallArray_SubgraphHandle_2_scalar_deleting_dtor {
struct MemoryManager;

struct SmallArrayStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapData;
        uint64_t inlineData[2];
    };

    const void* Data() const
    {
        return (capacityAndFlags & 0x80000000u) ? inlineData : heapData;
    }
};

struct ArraySize
{
    uint32_t count;
};

struct SmallArray
{
    SmallArrayStorage storage;
    ArraySize size;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayStorage* storage);
void BSTArrayBase_dtor(ArraySize* size);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

SmallArray* BSTSmallArray_SubgraphHandle_2_scalar_deleting_dtor(SmallArray* array, uint32_t flags)
{
    if (array->storage.Data())
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&array->storage);
        array->size.count = 0;
    }
    BSTArrayBase_dtor(&array->size);

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, array, false);
    }
    return array;
}
}   // namespace ns_BSTSmallArray_SubgraphHandle_2_scalar_deleting_dtor

// @f4 0x1400d5680
namespace ns_BSTTuple_scalar_deleting_dtor_bool {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSFixedString_dtor(void* object);

void* BSTTuple_scalar_deleting_dtor_bool(void* object, unsigned int flags)
{
    BSFixedString_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_bool

// @f4 0x1400d56e0
namespace ns_BGSAnimationSequencer_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSAnimationSequencer_dtor(void* object);

void* BGSAnimationSequencer_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BGSAnimationSequencer_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSAnimationSequencer_scalar_deleting_dtor

// @f4 0x1400d5740
namespace ns_BGSRefAliasInstanceData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSRefAliasInstanceData_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSRefAliasInstanceData_scalar_deleting_dtor

// @f4 0x1400d5790
namespace ns_BSMagicShaderParticles_scalar_deleting_dtor {
// BSMagicShaderParticles_scalar_deleting_dtor: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class BSMagicShaderParticles
{
public:
    virtual BSMagicShaderParticles* BSMagicShaderParticles_scalar_deleting_dtor(unsigned int a_flags);

    void BSMagicShaderParticles_dtor();
};

BSMagicShaderParticles* BSMagicShaderParticles::BSMagicShaderParticles_scalar_deleting_dtor(unsigned int a_flags)
{
    BSMagicShaderParticles_dtor();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSMagicShaderParticles_scalar_deleting_dtor

// @f4 0x1400d57f0
namespace ns_DismemberedLimb_scalar_deleting_dtor {
struct DismemberedLimb
{
    void* ObjectArray_pBuffer;
    uint8_t unk08[0x10];
    void* DismemberRoot;
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFixedString_dtor(void** member);
void BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_dtor(DismemberedLimb* object);
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Scalar deleting destructor: tears the object down and frees it when bit 0 of the flags is set.
DismemberedLimb* DismemberedLimb_scalar_deleting_dtor(DismemberedLimb* object, unsigned int deleteFlags)
{
    BSFixedString_dtor(&object->DismemberRoot);
    BSTArray_BGSObjectInstance_BSTArrayHeapAllocator_dtor(object);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, (int*)&MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_DismemberedLimb_scalar_deleting_dtor

// @f4 0x1400d5860
namespace ns_ExtraAcousticParent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSExtraData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ExtraAcousticParent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSExtraData_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_ExtraAcousticParent_scalar_deleting_dtor

// @f4 0x1400d58b0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraAction_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraAction_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraAction_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5900
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraActivateLoopSound_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraActivateLoopSound_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraActivateLoopSound_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5950
namespace ns_ExtraActivateRef_scalar_deleting_dtor {
struct ExtraActivateRef;

struct ExtraActivateRef
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSExtraData_vftable[];
extern unsigned char ExtraActivateRef_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSSimpleList_REF_ACTIVATE_DATA_dtor(void*);
void* FreeActivateList(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ExtraActivateRef_scalar_deleting_dtor(ExtraActivateRef* apArg1, int apArg2)
{
    apArg1->m0 = ExtraActivateRef_vftable;
    FreeActivateList(&apArg1->m20, apArg2);
    BSSimpleList_REF_ACTIVATE_DATA_dtor(&apArg1->m20);
    apArg1->m0 = BSExtraData_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ExtraActivateRef_scalar_deleting_dtor

// @f4 0x1400d59e0
namespace ns_ExtraActivateRefChildren_scalar_deleting_dtor {
struct ExtraActivateRefChildren;

struct ExtraActivateRefChildren
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSExtraData_vftable[];
extern unsigned char ExtraActivateRefChildren_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BSSimpleList_REF_ACTIVATE_DATA_dtor(void*);
void* FreeActivateList(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ExtraActivateRefChildren_scalar_deleting_dtor(ExtraActivateRefChildren* apArg1, int apArg2)
{
    apArg1->m0 = ExtraActivateRefChildren_vftable;
    FreeActivateList(&apArg1->m18, apArg2);
    BSSimpleList_REF_ACTIVATE_DATA_dtor(&apArg1->m18);
    apArg1->m0 = BSExtraData_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ExtraActivateRefChildren_scalar_deleting_dtor

// @f4 0x1400d5a70
namespace ns_ExtraAliasInstanceArray_scalar_deleting_dtor {
class ExtraAliasInstanceArray {
public:
    void* ExtraAliasInstanceArray_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraAliasInstanceArray_dtor(void* object);

void* ExtraAliasInstanceArray::ExtraAliasInstanceArray_scalar_deleting_dtor(unsigned int flags)
{
    ExtraAliasInstanceArray_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraAliasInstanceArray_scalar_deleting_dtor

// @f4 0x1400d5ad0
namespace ns_ExtraAnimGraphManager_scalar_deleting_dtor {
class ExtraAnimGraphManager {
public:
    void* ExtraAnimGraphManager_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraAnimGraphManager_dtor(void* object);

void* ExtraAnimGraphManager::ExtraAnimGraphManager_scalar_deleting_dtor(unsigned int flags)
{
    ExtraAnimGraphManager_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraAnimGraphManager_scalar_deleting_dtor

// @f4 0x1400d5b30
namespace ns_ExtraAnimGraphPreload_scalar_deleting_dtor {
class ExtraAnimGraphPreload {
public:
    void* ExtraAnimGraphPreload_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraAnimGraphPreload_dtor(void* object);

void* ExtraAnimGraphPreload::ExtraAnimGraphPreload_scalar_deleting_dtor(unsigned int flags)
{
    ExtraAnimGraphPreload_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraAnimGraphPreload_scalar_deleting_dtor

// @f4 0x1400d5b90
namespace ns_ExtraAnimationSequencer_scalar_deleting_dtor {
class ExtraAnimationSequencer {
public:
    void* ExtraAnimationSequencer_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraAnimationSequencer_dtor(void* object);

void* ExtraAnimationSequencer::ExtraAnimationSequencer_scalar_deleting_dtor(unsigned int flags)
{
    ExtraAnimationSequencer_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraAnimationSequencer_scalar_deleting_dtor

// @f4 0x1400d5bf0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraAshPileRef_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraAshPileRef_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraAshPileRef_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5c40
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraBendableSplineParams_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraBendableSplineParams_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraBendableSplineParams_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5c90
namespace ns_ExtraBiped_scalar_deleting_dtor {
class ExtraBiped {
public:
    void* ExtraBiped_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraBiped_dtor(void* object);

void* ExtraBiped::ExtraBiped_scalar_deleting_dtor(unsigned int flags)
{
    ExtraBiped_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraBiped_scalar_deleting_dtor

// @f4 0x1400d5cf0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraCanTalkToPlayer_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCanTalkToPlayer_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraCanTalkToPlayer_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5d40
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraCannotWear_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCannotWear_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraCannotWear_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5d90
namespace ns_ExtraCellGrassData_scalar_deleting_dtor {
// The engine memory manager with its one-time-init state.  src: reasoned name
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* manager, int* state);

// The BSExtraData vtable restored by the destructor.  src: RTTI
extern "C" char BSExtraData_vftable[];

// The array helpers the destructor calls.  src: reasoned name
extern "C" void BSTArrayBase_dtor(void* pArray);
extern "C" void BSTArrayHeapAllocator_dtor(void* pArray);

// A reference-counted object with its count at +0x30.  src: reasoned name
struct AddCellGrassTask
{
    virtual void DeleteThis(uint32_t uiFlags);
    uint8_t m_auGap08[0x28];
    volatile long m_iRefCount;   // +0x30
};

// ExtraCellGrassData: a grass reference plus a pointer array.  src: RTTI
struct ExtraCellGrassData
{
    void*                 m_pVtable;     // +0x00
    uint8_t               m_auGap08[0x10];
    BSTArrayHeapAllocator m_allocator;   // +0x18
    uint32_t              m_uiSize;      // +0x28
    uint32_t              m_uiPad2c;
    AddCellGrassTask*             m_pGrass;      // +0x30
};

// src: reasoned name — destroys the grass data and frees it when requested.
void* ExtraCellGrassData_scalar_deleting_dtor(ExtraCellGrassData* self, unsigned int flags)
{
    AddCellGrassTask* pGrass = self->m_pGrass;
    if (pGrass != NULL)
    {
        long count = _InterlockedDecrement(&pGrass->m_iRefCount);
        if (count == 0)
            pGrass->DeleteThis(1);
    }

    if (self->m_allocator.data != NULL)
    {
        self->m_allocator.Deallocate();
        self->m_uiSize = 0;
    }

    BSTArrayBase_dtor(&self->m_uiSize);
    BSTArrayHeapAllocator_dtor(&self->m_allocator);

    *(void**)self = BSExtraData_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(self, false);
    }

    return self;
}
}   // namespace ns_ExtraCellGrassData_scalar_deleting_dtor

// @f4 0x1400d5e40
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraCreatureMovementSound_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraCreatureMovementSound_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraCreatureMovementSound_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5e90
namespace ns_ExtraDecalGroup_scalar_deleting_dtor {
class ExtraDecalGroup {
public:
    void* ExtraDecalGroup_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraDecalGroup_dtor(void* object);

void* ExtraDecalGroup::ExtraDecalGroup_scalar_deleting_dtor(unsigned int flags)
{
    ExtraDecalGroup_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraDecalGroup_scalar_deleting_dtor

// @f4 0x1400d5ef0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraDirectAtTarget_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraDirectAtTarget_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraDirectAtTarget_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5f40
namespace ns_ExtraDismemberedLimbs_scalar_deleting_dtor {
class ExtraDismemberedLimbs {
public:
    void* ExtraDismemberedLimbs_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraDismemberedLimbs_dtor(void* object);

void* ExtraDismemberedLimbs::ExtraDismemberedLimbs_scalar_deleting_dtor(unsigned int flags)
{
    ExtraDismemberedLimbs_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraDismemberedLimbs_scalar_deleting_dtor

// @f4 0x1400d5fa0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraDistantData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraDistantData_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraDistantData_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d5ff0
namespace ns_ExtraDroppedItemList_scalar_deleting_dtor {
class ExtraDroppedItemList {
public:
    void* ExtraDroppedItemList_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraDroppedItemList_dtor(void* object);

void* ExtraDroppedItemList::ExtraDroppedItemList_scalar_deleting_dtor(unsigned int flags)
{
    ExtraDroppedItemList_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraDroppedItemList_scalar_deleting_dtor

// @f4 0x1400d6050
namespace ns_ExtraEditorRef3DData_scalar_deleting_dtor {
class ExtraEditorRef3DData {
public:
    void* ExtraEditorRef3DData_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraEditorRef3DData_dtor(void* object);

void* ExtraEditorRef3DData::ExtraEditorRef3DData_scalar_deleting_dtor(unsigned int flags)
{
    ExtraEditorRef3DData_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraEditorRef3DData_scalar_deleting_dtor

// @f4 0x1400d60b0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraEditorRefMoveData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraEditorRefMoveData_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraEditorRefMoveData_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6100
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraEmittanceSource_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraEmittanceSource_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraEmittanceSource_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6150
namespace ns_ExtraEnableStateChildren_scalar_deleting_dtor {
class ExtraEnableStateChildren {
public:
    void* ExtraEnableStateChildren_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraEnableStateChildren_dtor(void* object);

void* ExtraEnableStateChildren::ExtraEnableStateChildren_scalar_deleting_dtor(unsigned int flags)
{
    ExtraEnableStateChildren_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraEnableStateChildren_scalar_deleting_dtor

// @f4 0x1400d61b0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraEnableStateParent_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraEnableStateParent_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraEnableStateParent_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6200
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraEncounterZone_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraEncounterZone_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraEncounterZone_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6250
namespace ns_ExtraFactionChanges_scalar_deleting_dtor {
extern const void* const ExtraFactionChanges_vftable[];
extern const void* const BSExtraData_vftable[];

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* manager, int* state);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

struct ExtraDataArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct ExtraFactionChanges {
    const void* const* vtable;
    uint64_t pNext;
    uint64_t unk10;
    uint64_t unk18;
    ExtraDataArray changes;
};

void* ExtraFactionChanges_scalar_deleting_dtor(ExtraFactionChanges* object, uint32_t flags)
{
    object->vtable = ExtraFactionChanges_vftable;
    object->changes.Destroy();
    object->vtable = BSExtraData_vftable;

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(object, false);
    }

    return object;
}
}   // namespace ns_ExtraFactionChanges_scalar_deleting_dtor

// @f4 0x1400d62f0
namespace ns_ExtraFollowerSwimBreadcrumb_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ExtraFollowerSwimBreadcrumb_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ExtraFollowerSwimBreadcrumb_scalar_deleting_dtor

// @f4 0x1400d6340
namespace ns_ExtraFollowerSwimBreadcrumbs_scalar_deleting_dtor {
class ExtraFollowerSwimBreadcrumbs {
public:
    void* ExtraFollowerSwimBreadcrumbs_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraFollowerSwimBreadcrumbs_dtor(void* object);

void* ExtraFollowerSwimBreadcrumbs::ExtraFollowerSwimBreadcrumbs_scalar_deleting_dtor(unsigned int flags)
{
    ExtraFollowerSwimBreadcrumbs_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraFollowerSwimBreadcrumbs_scalar_deleting_dtor

// @f4 0x1400d63a0
namespace ns_ExtraFriendHits_scalar_deleting_dtor {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSExtraData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ExtraFriendHits {
    void* vtable;
    BSExtraData* pNext;
    void* field_10;
    BSTArrayHeapAllocator array;
    BSTArrayBase arrayBase;
};

void* ExtraFriendHits_scalar_deleting_dtor(ExtraFriendHits* extra, uint32_t flags)
{
    if (extra->array.data) {
        extra->array.Deallocate();
        extra->arrayBase.size = 0;
    }
    BSTArrayBase_dtor(&extra->arrayBase);
    BSTArrayHeapAllocator_dtor(&extra->array);
    extra->vtable = &BSExtraData_vftable;

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, extra, 0);
    }
    return extra;
}
}   // namespace ns_ExtraFriendHits_scalar_deleting_dtor

// @f4 0x1400d6430
namespace ns_ExtraFurnitureEntryData_scalar_deleting_dtor {
struct ExtraFurnitureEntryData;
struct IOTask;

struct ExtraFurnitureEntryData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    IOTask* spFurnitureTextData; // +0x18
};

struct IOTask
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSExtraData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ExtraFurnitureEntryData_scalar_deleting_dtor(ExtraFurnitureEntryData* apArg1, int apArg2)
{
    if (apArg1->spFurnitureTextData != 0)
    {
        IOTask* value = apArg1->spFurnitureTextData;
        if (_InterlockedDecrement((long*)&apArg1->spFurnitureTextData->iRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = BSExtraData_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ExtraFurnitureEntryData_scalar_deleting_dtor

// @f4 0x1400d64b0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraGhost_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraGhost_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraGhost_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6500
namespace ns_ExtraGroupConstraint_scalar_deleting_dtor {
struct ExtraGroupConstraint;

struct ExtraGroupConstraint
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    unsigned char m28; // +0x28
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSExtraData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* ExtraGroupConstraint_scalar_deleting_dtor(ExtraGroupConstraint* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m28);
    BSFixedString_dtor(&apArg1->m20);
    apArg1->m0 = BSExtraData_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ExtraGroupConstraint_scalar_deleting_dtor

// @f4 0x1400d6570
namespace ns_ExtraGuardedRefData_scalar_deleting_dtor {
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);
void MemoryManager_UpdateInitState(uint64_t* manager, int* state);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* const ExtraGuardedRefData_vftable[];
extern const void* const BSExtraData_vftable[];

struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct ExtraGuardedRefData {
    const void* const* vtable;
    uint64_t pNext;
    uint64_t unk10;
    ItemArray items;
};

void* ExtraGuardedRefData_scalar_deleting_dtor(ExtraGuardedRefData* object, uint32_t flags)
{
    object->vtable = ExtraGuardedRefData_vftable;
    object->items.Destroy();
    object->vtable = BSExtraData_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_ExtraGuardedRefData_scalar_deleting_dtor

// @f4 0x1400d6610
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraIgnoredBySandbox_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraIgnoredBySandbox_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraIgnoredBySandbox_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6660
namespace ns_ExtraInputEnableLayer_scalar_deleting_dtor {
class ExtraInputEnableLayer {
public:
    void* ExtraInputEnableLayer_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraInputEnableLayer_dtor(void* object);

void* ExtraInputEnableLayer::ExtraInputEnableLayer_scalar_deleting_dtor(unsigned int flags)
{
    ExtraInputEnableLayer_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraInputEnableLayer_scalar_deleting_dtor

// @f4 0x1400d66c0
namespace ns_ExtraInstanceData_scalar_deleting_dtor {
struct ExtraInstanceData;
struct TBO_InstanceData;

struct ExtraInstanceData
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    TBO_InstanceData* spData; // +0x20
};

struct TBO_InstanceData
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSExtraData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ExtraInstanceData_scalar_deleting_dtor(ExtraInstanceData* apArg1, int apArg2)
{
    if (apArg1->spData != 0)
    {
        TBO_InstanceData* value = apArg1->spData;
        if (_InterlockedDecrement((long*)&apArg1->spData->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = BSExtraData_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ExtraInstanceData_scalar_deleting_dtor

// @f4 0x1400d6740
namespace ns_ExtraInteraction_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member18
{
	char data[0x8];
};

struct ExtraInteraction
{
	void** pVtable;
	char pad08[0x10];
	Member18 InteractionsA;
};
void BSTArray_dtor_RefrInteraction(void* apThis);
extern void* BSExtraData_vftable[];

ExtraInteraction* ExtraInteraction_scalar_deleting_dtor(ExtraInteraction* apThis, unsigned int auiFlags)
{
	BSTArray_dtor_RefrInteraction(&apThis->InteractionsA);
	apThis->pVtable = BSExtraData_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_ExtraInteraction_scalar_deleting_dtor

// @f4 0x1400d67b0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraItemDropper_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraItemDropper_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraItemDropper_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6800
namespace ns_ExtraLastFinishedSequence_scalar_deleting_dtor {
struct ExtraLastFinishedSequence;

struct ExtraLastFinishedSequence
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSExtraData_vftable[];
extern unsigned char ExtraLastFinishedSequence_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

void* ExtraLastFinishedSequence_scalar_deleting_dtor(ExtraLastFinishedSequence* apArg1, int apArg2)
{
    apArg1->m0 = ExtraLastFinishedSequence_vftable;
    BSFixedString_dtor(&apArg1->m18, apArg2);
    apArg1->m0 = BSExtraData_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ExtraLastFinishedSequence_scalar_deleting_dtor

// @f4 0x1400d6870
namespace ns_ExtraLevCreaModifier_scalar_deleting_dtor {
class BSExtraData
{
public:
    virtual ~BSExtraData() {}
    virtual bool Differs(const BSExtraData* other) const;
};

class ExtraLevCreaModifier : public BSExtraData
{
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

ExtraLevCreaModifier* ExtraLevCreaModifier_scalar_deleting_dtor(ExtraLevCreaModifier* extra, uint32_t deleteFlags)
{
    extra->ExtraLevCreaModifier::~ExtraLevCreaModifier();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, extra, false);
    }
    return extra;
}
}   // namespace ns_ExtraLevCreaModifier_scalar_deleting_dtor

// @f4 0x1400d68c0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraLeveledCreature_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraLeveledCreature_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraLeveledCreature_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6910
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraLeveledItemBase_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraLeveledItemBase_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraLeveledItemBase_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6960
namespace ns_ExtraLight_scalar_deleting_dtor {
struct ExtraLight;
struct BSLight;
struct NiLight;

struct ExtraLight
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    NiLight* LightData_spLight; // +0x18
    BSLight* LightData_spBSLight; // +0x20
};

struct BSLight
{
    virtual void vf0();
    virtual void* DeleteThis(int);
    int m_uiRefCount; // +0x8
};

struct NiLight
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSExtraData_vftable[];
extern unsigned char ExtraLight_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ExtraLight_scalar_deleting_dtor(ExtraLight* apArg1, int apArg2)
{
    apArg1->m0 = ExtraLight_vftable;
    if (apArg1->LightData_spBSLight != 0)
    {
        BSLight* value = apArg1->LightData_spBSLight;
        long count0 = _InterlockedDecrement((long*)&apArg1->LightData_spBSLight->m_uiRefCount);
        if (count0 == 0)
        {
            value->DeleteThis(apArg2);
        }
    }
    if (apArg1->LightData_spLight != 0)
    {
        NiLight* value3 = apArg1->LightData_spLight;
        if (_InterlockedDecrement((long*)&apArg1->LightData_spLight->m_uiRefCount) == 0)
        {
            value3->DeleteThis();
        }
    }
    apArg1->m0 = BSExtraData_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ExtraLight_scalar_deleting_dtor

// @f4 0x1400d6a00
namespace ns_ExtraLinkedRef_scalar_deleting_dtor {
extern "C" {
extern const void* const BSExtraData_vftable[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* alloc);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
}

struct Arr {
    uint32_t cap;
    uint32_t pad04;
    void* data;
    uint64_t pad10;
    uint32_t size;

    __forceinline ~Arr() {
        void* p = (cap & 0x80000000u) ? &data : data;
        if (p) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};

struct Extra {
    const void* vftable;
    uint8_t pad08[0x10];
    Arr arr;

    // Destroys ExtraData array and optionally frees this object.
    // src: PC_PDB_2019 0x1400d6a00
    void* ScalarDtor(uint32_t flags);
};

void* Extra::ScalarDtor(uint32_t flags) {
    arr.~Arr();
    vftable = BSExtraData_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraLinkedRef_scalar_deleting_dtor

// @f4 0x1400d6b40
namespace ns_ExtraLocationRefType_scalar_deleting_dtor {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSExtraData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ExtraLocationRefType {
    void* vtable;
    BSExtraData* pNext;
    void* field_10;
    BSTArrayHeapAllocator array;
    BSTArrayBase arrayBase;
};

void* ExtraLocationRefType_scalar_deleting_dtor(ExtraLocationRefType* extra, uint32_t flags)
{
    if (extra->array.data) {
        extra->array.Deallocate();
        extra->arrayBase.size = 0;
    }
    BSTArrayBase_dtor(&extra->arrayBase);
    BSTArrayHeapAllocator_dtor(&extra->array);
    extra->vtable = &BSExtraData_vftable;

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, extra, 0);
    }
    return extra;
}
}   // namespace ns_ExtraLocationRefType_scalar_deleting_dtor

// @f4 0x1400d6bd0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraLockList_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraLockList_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraLockList_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6c20
namespace ns_ExtraMagicCaster_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// ExtraMagicCaster (src: RTTI)
struct ExtraMagicCaster {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableMagicCaster;
};

// src: RTTI vtable ??_7BSExtraData@@6B@
extern const void* const BSExtraData_vftable[];
// src: RTTI vtable ??_7ExtraMagicCaster@@6B@
extern const void* const ExtraMagicCaster_vftable_BSExtraData[];
// src: RTTI vtable ??_7ExtraMagicCaster@@6BMagicCaster@@@
extern const void* const ExtraMagicCaster_vftable_MagicCaster[];
void MagicCaster_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the ExtraMagicCaster vtable)
ExtraMagicCaster* ExtraMagicCaster_ScalarDeletingDestructor(ExtraMagicCaster* object, uint32_t flags)
{
    object->vtable = ExtraMagicCaster_vftable_BSExtraData;
    object->vtableMagicCaster = ExtraMagicCaster_vftable_MagicCaster;
    MagicCaster_dtor(&object->vtableMagicCaster);
    object->vtable = BSExtraData_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ExtraMagicCaster_scalar_deleting_dtor

// @f4 0x1400d6ca0
namespace ns_ExtraMapMarker_scalar_deleting_dtor {
class ExtraMapMarker {
public:
    void* ExtraMapMarker_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraMapMarker_dtor(void* object);

void* ExtraMapMarker::ExtraMapMarker_scalar_deleting_dtor(unsigned int flags)
{
    ExtraMapMarker_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraMapMarker_scalar_deleting_dtor

// @f4 0x1400d6d00
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraMasterFileCell_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraMasterFileCell_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraMasterFileCell_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6d50
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraMasterLocation_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraMasterLocation_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraMasterLocation_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6da0
namespace ns_ExtraMultiBound_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct ExtraMultiBound
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* spBound;
};
extern void* ExtraMultiBound_vftable[];
extern void* BSExtraData_vftable[];

ExtraMultiBound* ExtraMultiBound_scalar_deleting_dtor(ExtraMultiBound* apThis, unsigned int auiFlags)
{
	apThis->pVtable = ExtraMultiBound_vftable;
	if (NiRefObject* p18 = apThis->spBound)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = BSExtraData_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_ExtraMultiBound_scalar_deleting_dtor

// @f4 0x1400d6e20
namespace ns_ExtraMultiBoundData_scalar_deleting_dtor {
struct ExtraMultiBoundData;

class MultiBoundMarkerData;
struct ExtraMultiBoundData
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    MultiBoundMarkerData* pBound; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSExtraData_vftable[];
extern unsigned char ExtraMultiBoundData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

ExtraMultiBoundData* ExtraMultiBoundData_scalar_deleting_dtor(ExtraMultiBoundData* apArg1, int apArg2)
{
    void* value = apArg1->pBound;
    apArg1->m0 = ExtraMultiBoundData_vftable;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
    apArg1->m0 = BSExtraData_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_ExtraMultiBoundData_scalar_deleting_dtor

// @f4 0x1400d6ed0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraMultiBoundRef_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraMultiBoundRef_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraMultiBoundRef_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d6f20
namespace ns_ExtraOcclusionShape_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct ExtraOcclusionShape
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* spShape;
};
extern void* BSExtraData_vftable[];

ExtraOcclusionShape* ExtraOcclusionShape_scalar_deleting_dtor(ExtraOcclusionShape* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p18 = apThis->spShape)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = BSExtraData_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_ExtraOcclusionShape_scalar_deleting_dtor

// @f4 0x1400d6f90
namespace ns_ExtraPackage_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSExtraData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ExtraPackage_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSExtraData_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_ExtraPackage_scalar_deleting_dtor

// @f4 0x1400d6fe0
namespace ns_ExtraPackageStartLocation_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSExtraData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ExtraPackageStartLocation_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSExtraData_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_ExtraPackageStartLocation_scalar_deleting_dtor

// @f4 0x1400d7030
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraPatrolRefInUseData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraPatrolRefInUseData_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraPatrolRefInUseData_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7080
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraPersistentCell_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraPersistentCell_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraPersistentCell_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d70d0
namespace ns_ExtraPlayerCrimeList_scalar_deleting_dtor {
class ExtraPlayerCrimeList {
public:
    void* ExtraPlayerCrimeList_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraPlayerCrimeList_dtor(void* object);

void* ExtraPlayerCrimeList::ExtraPlayerCrimeList_scalar_deleting_dtor(unsigned int flags)
{
    ExtraPlayerCrimeList_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraPlayerCrimeList_scalar_deleting_dtor

// @f4 0x1400d7130
namespace ns_ExtraPortal_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct ExtraPortal
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* spPortal;
};
extern void* BSExtraData_vftable[];

ExtraPortal* ExtraPortal_scalar_deleting_dtor(ExtraPortal* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p18 = apThis->spPortal)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = BSExtraData_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_ExtraPortal_scalar_deleting_dtor

// @f4 0x1400d71a0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraPowerArmor_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraPowerArmor_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraPowerArmor_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d71f0
namespace ns_ExtraPowerArmorPreload_scalar_deleting_dtor {
class ExtraPowerArmorPreload {
public:
    void* ExtraPowerArmorPreload_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraPowerArmorPreload_dtor(void* object);

void* ExtraPowerArmorPreload::ExtraPowerArmorPreload_scalar_deleting_dtor(unsigned int flags)
{
    ExtraPowerArmorPreload_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraPowerArmorPreload_scalar_deleting_dtor

// @f4 0x1400d7250
namespace ns_ExtraPromotedRef_scalar_deleting_dtor {
// vftable of BSExtraData.  src: RTTI
extern const void* const BSExtraData_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);
// BSTArrayBase and BSTArrayHeapAllocator destructors.
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Stand-in for ExtraPromotedRef: BSExtraData, then a BSTArray of promoting references.
class BSExtraData;
struct ExtraPromotedRef {
    const void* const* vftable;       // 00
    BSExtraData* pNext;                       // 08
    char pad10[8];
    BSTArrayHeapAllocator allocator;  // 18
    BSTArrayBase base;                // 28

    ExtraPromotedRef* ExtraPromotedRef_scalar_deleting_dtor(uint32_t flags);
};

// src: RTTI - ExtraPromotedRef, virtual function slot 0: scalar deleting destructor.
ExtraPromotedRef* ExtraPromotedRef::ExtraPromotedRef_scalar_deleting_dtor(uint32_t flags)
{
    if (allocator.data != NULL)
    {
        allocator.Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
    BSTArrayHeapAllocator_dtor(&allocator);
    vftable = BSExtraData_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraPromotedRef_scalar_deleting_dtor

// @f4 0x1400d72e0
namespace ns_ExtraRaceData_scalar_deleting_dtor {
class ExtraRaceData {
public:
    void* ExtraRaceData_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraRaceData_dtor(void* object);

void* ExtraRaceData::ExtraRaceData_scalar_deleting_dtor(unsigned int flags)
{
    ExtraRaceData_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraRaceData_scalar_deleting_dtor

// @f4 0x1400d7340
namespace ns_ExtraRagDollData_scalar_deleting_dtor {
class ExtraRagDollData {
public:
    void* ExtraRagDollData_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraRagDollData_dtor(void* object);

void* ExtraRagDollData::ExtraRagDollData_scalar_deleting_dtor(unsigned int flags)
{
    ExtraRagDollData_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraRagDollData_scalar_deleting_dtor

// @f4 0x1400d73a0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraRandomTeleportMarker_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraRandomTeleportMarker_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraRandomTeleportMarker_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d73f0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraRefWeaponSounds_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraRefWeaponSounds_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraRefWeaponSounds_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7440
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraRefrPath_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraRefrPath_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraRefrPath_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7490
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraRefractionProperty_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraRefractionProperty_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraRefractionProperty_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d74e0
namespace ns_ExtraReservedMarkers_scalar_deleting_dtor {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSExtraData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ExtraReservedMarkers {
    void* vtable;
    BSExtraData* pNext;
    void* field_10;
    BSTArrayHeapAllocator array;
    BSTArrayBase arrayBase;
};

void* ExtraReservedMarkers_scalar_deleting_dtor(ExtraReservedMarkers* extra, uint32_t flags)
{
    if (extra->array.data) {
        extra->array.Deallocate();
        extra->arrayBase.size = 0;
    }
    BSTArrayBase_dtor(&extra->arrayBase);
    BSTArrayHeapAllocator_dtor(&extra->array);
    extra->vtable = &BSExtraData_vftable;

    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, extra, 0);
    }
    return extra;
}
}   // namespace ns_ExtraReservedMarkers_scalar_deleting_dtor

// @f4 0x1400d7570
namespace ns_ExtraRoom_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct ExtraRoom
{
	void** pVtable;
	char pad08[0x10];
	NiRefObject* spRoom;
};
extern void* ExtraRoom_vftable[];
extern void* BSExtraData_vftable[];

ExtraRoom* ExtraRoom_scalar_deleting_dtor(ExtraRoom* apThis, unsigned int auiFlags)
{
	apThis->pVtable = ExtraRoom_vftable;
	if (NiRefObject* p18 = apThis->spRoom)
	{
		if (_InterlockedDecrement(&p18->m_uiRefCount) == 0)
			p18->DeleteThis();
	}
	apThis->pVtable = BSExtraData_vftable;
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_ExtraRoom_scalar_deleting_dtor

// @f4 0x1400d75f0
namespace ns_ExtraRoomRefData_scalar_deleting_dtor {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char ExtraRoomRefData_vftable[];
    extern char BSExtraData_vftable[];
    extern int MemoryManager_Instance_uiinitFence;
    extern char MemoryManager_Instance_cbuffer[];
    void ExtraRoomRefData_Clear(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct ExtraRoomRefData_scalar_deleting_dtor {
    void* vptr;

    ExtraRoomRefData_scalar_deleting_dtor(int flag);
};

ExtraRoomRefData_scalar_deleting_dtor::ExtraRoomRefData_scalar_deleting_dtor(int flag)
{
    vptr = ExtraRoomRefData_vftable;
    ExtraRoomRefData_Clear(this);
    vptr = BSExtraData_vftable;
    if (flag & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
}
}   // namespace ns_ExtraRoomRefData_scalar_deleting_dtor

// @f4 0x1400d7660
namespace ns_ExtraRunOncePacks_scalar_deleting_dtor {
class ExtraRunOncePacks {
public:
    void* ExtraRunOncePacks_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraRunOncePacks_dtor(void* object);

void* ExtraRunOncePacks::ExtraRunOncePacks_scalar_deleting_dtor(unsigned int flags)
{
    ExtraRunOncePacks_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraRunOncePacks_scalar_deleting_dtor

// @f4 0x1400d76c0
namespace ns_ExtraSavedAnimation_scalar_deleting_dtor {
class ExtraSavedAnimation {
public:
    void* ExtraSavedAnimation_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraSavedAnimation_dtor(void* object);

void* ExtraSavedAnimation::ExtraSavedAnimation_scalar_deleting_dtor(unsigned int flags)
{
    ExtraSavedAnimation_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraSavedAnimation_scalar_deleting_dtor

// @f4 0x1400d7720
namespace ns_ExtraSavedHavokData_scalar_deleting_dtor {
class ExtraSavedHavokData {
public:
    void* ExtraSavedHavokData_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraSavedHavokData_dtor(void* object);

void* ExtraSavedHavokData::ExtraSavedHavokData_scalar_deleting_dtor(unsigned int flags)
{
    ExtraSavedHavokData_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraSavedHavokData_scalar_deleting_dtor

// @f4 0x1400d7780
namespace ns_ExtraSayToTopicInfo_scalar_deleting_dtor {
class ExtraSayToTopicInfo {
public:
    void* ExtraSayToTopicInfo_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraSayToTopicInfo_dtor(void* object);

void* ExtraSayToTopicInfo::ExtraSayToTopicInfo_scalar_deleting_dtor(unsigned int flags)
{
    ExtraSayToTopicInfo_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraSayToTopicInfo_scalar_deleting_dtor

// @f4 0x1400d77e0
namespace ns_ExtraSayTopicInfoOnceADay_scalar_deleting_dtor {
class ExtraSayTopicInfoOnceADay {
public:
    void* ExtraSayTopicInfoOnceADay_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraSayTopicInfoOnceADay_dtor(void* object);

void* ExtraSayTopicInfoOnceADay::ExtraSayTopicInfoOnceADay_scalar_deleting_dtor(unsigned int flags)
{
    ExtraSayTopicInfoOnceADay_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraSayTopicInfoOnceADay_scalar_deleting_dtor

// @f4 0x1400d7840
namespace ns_ExtraScriptedAnimDependence_scalar_deleting_dtor {
// ExtraScriptedAnimDependence deleting destructor: clears and destroys the array, runs the BSExtraData base
// destructor and, when bit 0 of the flags is set, frees the object to the game heap.  src: RTTI (vtable names)

struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);
	void MemoryManager_Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTArrayBase_dtor(BSTArrayBase* a_base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator) throw();

struct DependenceArray
{
	void Clear()
	{
		if (allocator.data) {
			allocator.Deallocate();
			base.size = 0;
		}
	}

	void Destroy()
	{
		Clear();
		BSTArrayBase_dtor(&base);
		BSTArrayHeapAllocator_dtor(&allocator);
	}

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

class BSExtraData  // src: RTTI
{
public:
	virtual ~BSExtraData() {}

	BSExtraData* next;  // 08
	uint64_t unk10;     // 10
};

// Modelled without its BSExtraData base (same layout) so that the base destructor runs as an explicit call after the
// array cleanup, as in the game's code.
class ExtraScriptedAnimDependence  // src: RTTI
{
public:
	virtual ~ExtraScriptedAnimDependence()
	{
		dependents.Destroy();
	}

	ExtraScriptedAnimDependence* ExtraScriptedAnimDependence_scalar_deleting_dtor(uint32_t a_flags);

	BSExtraData* next;                // 08
	uint64_t unk10;                   // 10
	DependenceArray dependents;       // 18
};

ExtraScriptedAnimDependence* ExtraScriptedAnimDependence::ExtraScriptedAnimDependence_scalar_deleting_dtor(uint32_t a_flags)
{
	this->ExtraScriptedAnimDependence::~ExtraScriptedAnimDependence();
	reinterpret_cast<BSExtraData*>(this)->BSExtraData::~BSExtraData();
	if (a_flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this, false);
	}
	return this;
}
}   // namespace ns_ExtraScriptedAnimDependence_scalar_deleting_dtor

// @f4 0x1400d78e0
namespace ns_ExtraSeed_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class BSExtraData
{
public:
    virtual ~BSExtraData() {}
};

class ExtraSeed : public BSExtraData
{
};

ExtraSeed* ExtraSeed_scalar_deleting_dtor(ExtraSeed* extra, uint32_t deleteFlags)
{
    extra->BSExtraData::~BSExtraData();
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, extra, false);
    }
    return extra;
}
}   // namespace ns_ExtraSeed_scalar_deleting_dtor

// @f4 0x1400d7930
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraShouldWear_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraShouldWear_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraShouldWear_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7980
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraSoul_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraSoul_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraSoul_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d79d0
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraSound_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraSound_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraSound_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7a20
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraSpawnContainer_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraSpawnContainer_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraSpawnContainer_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7a70
#pragma push_macro("BSExtraData_DESTRUCTOR_DECLARED")
namespace ns_ExtraStartingWorldOrCell_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef BSExtraData_DESTRUCTOR_DECLARED
#define BSExtraData_DESTRUCTOR_DECLARED
class BSExtraData {
public:
    virtual ~BSExtraData() {}
};
#endif

BSExtraData* ExtraStartingWorldOrCell_scalar_deleting_dtor(BSExtraData* object, unsigned int flags)
{
    object->BSExtraData::~BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ExtraStartingWorldOrCell_scalar_deleting_dtor
#pragma pop_macro("BSExtraData_DESTRUCTOR_DECLARED")

// @f4 0x1400d7ac0
namespace ns_ExtraUsedMarkers_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

class BSExtraData {
public:
    virtual ~BSExtraData() {}
};

struct Arr {
    void* data;
    uint64_t pad;
    uint32_t size;
};

struct ExtraUsedMarkers : BSExtraData {
    char pad[0x10];
    Arr UsedMarkerArray;
};

void* ExtraUsedMarkers_scalar_deleting_dtor(ExtraUsedMarkers* self, uint32_t flags)
{
    if (self->UsedMarkerArray.data) {
        BSTArrayHeapAllocator_Deallocate(&self->UsedMarkerArray);
        self->UsedMarkerArray.size = 0;
    }
    BSTArrayBase_dtor(&self->UsedMarkerArray.size);
    BSTArrayHeapAllocator_dtor(&self->UsedMarkerArray);
    self->BSExtraData::BSExtraData();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_ExtraUsedMarkers_scalar_deleting_dtor

// @f4 0x1400d7b50
namespace ns_ExtraWaterData_scalar_deleting_dtor {
class ExtraWaterData {
public:
    void* ExtraWaterData_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void ExtraWaterData_dtor(void* object);

void* ExtraWaterData::ExtraWaterData_scalar_deleting_dtor(unsigned int flags)
{
    ExtraWaterData_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ExtraWaterData_scalar_deleting_dtor

// @f4 0x1400d7bb0
namespace ns_PatrolRefData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void PatrolRefData_dtor(void* object);

void* PatrolRefData_scalar_deleting_dtor(void* object, unsigned int flags)
{
    PatrolRefData_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_PatrolRefData_scalar_deleting_dtor

// @f4 0x1400d7c10
namespace ns_RagDollData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void RagDollData_dtor(void* object);

void* RagDollData_scalar_deleting_dtor(void* object, unsigned int flags)
{
    RagDollData_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_RagDollData_scalar_deleting_dtor

// @f4 0x1400d7cd0  bscore/BSTArray.inl:584
namespace ns_BSTArray_float_BSTArrayHeapAllocator_Add {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_float_BSTArrayHeapAllocator_Add(UInt32Array* array, const uint32_t* aValue)
{
	return array->PushBack(*aValue);
}
}   // namespace ns_BSTArray_float_BSTArrayHeapAllocator_Add

// @f4 0x1400d7d30  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_Add {
// src: reasoned name (BSTSmallArray<T*, 40-byte inline buffer>::push_back): appends a copy of the pointer and
// returns its index, or -1 if the block could not grow.

// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

class PointerSmallArray : public BSTSmallArrayHeapAllocator<40>, public BSTArrayBase
{
public:
    uint32_t PushBack(void* const& item);
};

uint32_t PointerSmallArray::PushBack(void* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<40> > functor(this);
    uint32_t index = AddUninitialized(functor, capacity & 0x7FFFFFFF, sizeof(void*));
    if (index != 0xFFFFFFFF) {
        void** items = (capacity & 0x80000000) ? (void**)local : (void**)heap;
        new (&items[index]) (void*)(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSMagicShaderParticles_BSTSmallArrayHeapAllocator_40_Add

// @f4 0x1400d7db0  bscore/BSTArray.inl:584
namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_Add {
struct DismemberedLimb;  // DismemberedLimb

// BSTArray<DismemberedLimb*, BSTArrayHeapAllocator>
struct DismemberedLimbPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_DismemberedLimb_BSTArrayHeapAllocator_Add(DismemberedLimb* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t DismemberedLimbPtrArray::BSTArray_DismemberedLimb_BSTArrayHeapAllocator_Add(DismemberedLimb* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(DismemberedLimb*));
    if (index != (uint32_t)-1) {
        new (&static_cast<DismemberedLimb**>(data)[index]) DismemberedLimb*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_DismemberedLimb_BSTArrayHeapAllocator_Add

// @f4 0x1400d7e10  bscore/BSTArray.inl:584
namespace ns_BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_Add(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_bhkNPCollisionObject_BSScrapArrayAllocator_Add

// @f4 0x1400d7e70  bscore/BSTArray.inl:602
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_ExtraDataObjects {
// Vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.  // src: PDB 1.10.155
extern "C" const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

struct ScrapHeap;  // src: PDB 1.10.155


// BSTArray<IKeywordFormBase const *, BSScrapArrayAllocator>  // src: PDB 1.10.155
struct KeywordFormArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// The allocator callback value passed to AddUninitialized.  // src: PDB 1.10.155
struct AllocatorFunctorStorage
{
    const void* vftable;
    KeywordFormArray* allocator;
};

// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add  // src: PDB 1.10.155
uint32_t BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_ExtraDataObjects(KeywordFormArray* this_, const IKeywordFormBase** amValue)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    arFunctor.allocator = this_;
    uint32_t capacity = this_->capacity;
    uint32_t index = this_->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), capacity, 8);

    IKeywordFormBase const** slot =
        reinterpret_cast<IKeywordFormBase const**>(this_->data) + index;
    if (slot != nullptr)
        *slot = *amValue;
    return index;
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_ExtraDataObjects

// @f4 0x1400d7ed0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Add {
// BSTTuple<BGSKeyword*,bool>
struct BSTTupleBGSKeywordBool {
    BSTTupleBGSKeywordBool(const BSTTupleBGSKeywordBool& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint8_t value1;
};

// BSTArray<BSTTuple<BGSKeyword*,bool>, BSTArrayHeapAllocator>
struct BSTTupleBGSKeywordBoolArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSKeywordBool& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSKeywordBoolArray::Add(const BSTTupleBGSKeywordBool& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordBool));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSKeywordBool*>(data)[index]) BSTTupleBGSKeywordBool(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_BGSKeyword_bool_BSTArrayHeapAllocator_Add

// @f4 0x1400d7fe0  bscore/BSTArray.inl:602
namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_Add {
struct ActiveFX {
    uint64_t pBreakableParticles;
    uint64_t pMaterialType;
    uint64_t ullExpireTime;
    uint64_t ullStopTime;
    uint64_t e;
};

struct Functor {
    void* vt;
    void* alloc;
};

extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
uint32_t BSTArrayBase_AddUninitialized(void* base, Functor* f, uint32_t capacity, uint32_t itemSize);

class EntryArray {
public:
    void* data;
    uint32_t capacity;
    uint8_t padc[0x4];
    uint32_t size;
    uint32_t BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_Add(const ActiveFX* src);
};

uint32_t EntryArray::BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_Add(const ActiveFX* amValue)
{
    Functor functor;
    ((void**)&functor)[0] = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.alloc = this;
    uint32_t index = BSTArrayBase_AddUninitialized((uint8_t*)this + 0x10, &functor, capacity, 0x28);
    ActiveFX* dest = (ActiveFX*)((uint8_t*)data + (uint64_t)index * 0x28);
    if (dest) {
        *dest = *amValue;
    }
    return index;
}
}   // namespace ns_BSTArray_BreakableFXManager_ActiveFX_BSTArrayHeapAllocator_Add

// @f4 0x1400d8060  bscore/BSTArray.inl:584
namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTTuple<uint,uint>,BSTArrayHeapAllocator>::Add(BSTTuple<uint,uint>&) (0x1403890f0); the declarations below are named after that copy's types.

// BSTTuple<uint,uint>
struct Element {
    Element(const Element& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<uint,uint>, BSTArrayHeapAllocator>
struct BSTTupleUintUintArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_Add(const Element& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintUintArray::BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_Add(const Element& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Element));
    if (index != (uint32_t)-1) {
        new (&static_cast<Element*>(data)[index]) Element(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_ExtraPowerLinks_Element_BSTArrayHeapAllocator_Add

// @f4 0x1400d80d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_Add {
// One element of the array: two words.  src: reasoned name

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_FACTION_RANK_BSTArrayHeapAllocator_Add(PairEntryArray* array, const FACTION_RANK& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(aValue));
    if (index != uint32_t(-1))
        ::new (static_cast<FACTION_RANK*>(array->data) + index) FACTION_RANK(aValue);
    return index;
}
}   // namespace ns_BSTArray_FACTION_RANK_BSTArrayHeapAllocator_Add

// @f4 0x1400d8140  bscore/BSTArray.inl:616
namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_Add {
// BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_Add: makes room for one more element at the end of a heap array of 24-byte elements and returns its
// index (-1 when the array cannot grow). The array uses include/ BSTArray.h; the element is a private stand-in.

struct Element
{
    uint8_t unknown00[0x18];
};

template <class T>
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_Add();

    // Adds room for elements through this array's own allocator.
    uint32_t AddUninitialized(uint32_t capacity, uint32_t itemSize)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, itemSize);
    }
};

template <class T>
uint32_t HeapArray<T>::BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_Add()
{
    return AddUninitialized(capacity, sizeof(T));
}

template uint32_t HeapArray<Element>::BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_Add();
}   // namespace ns_BSTArray_ExtraGuardedRefData_GuardInfo_BSTArrayHeapAllocator_Add

// @f4 0x1400d8180  bscore/BSTArray.inl:584
namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_Add {
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_vftable;
extern const void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void SubGraphData_ctor_BGSAnimationSubGraphDataSingleton_2(void* a1, const void* a2);

struct Functor {
    const void* vftable;
    void* allocator;
};

uint32_t BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_Add(void* self, const void* aValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_112_vftable;
    functor.allocator = self;
    uint32_t cap = *reinterpret_cast<uint32_t*>(self) & 0x7FFFFFFF;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<char*>(self) + 0x78, &functor, cap, 0x70);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xFFFFFFFF) {
        char* base = (*reinterpret_cast<uint32_t*>(self) & 0x80000000) ? (static_cast<char*>(self) + 8) : *reinterpret_cast<char**>(static_cast<char*>(self) + 8);
        char* elem = base + static_cast<uint64_t>(idx) * 0x70;
        if (elem) {
            SubGraphData_ctor_BGSAnimationSubGraphDataSingleton_2(elem, aValue);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_SubGraphData_BSTSmallArrayHeapAllocator_112_Add

// @f4 0x1400d8210  bscore/BSTArray.inl:584
namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<8> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 1 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_Add(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_SubgraphHandle_BSTSmallArrayHeapAllocator_8_Add

// @f4 0x1400d8290  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_ExtraDataObjects {
class Array : public BSTArrayHeapAllocator
{
public:
    uint32_t BSTArray_Add_ExtraDataObjects(const uint32_t* item);

    BSTArrayBase base;
};

uint32_t Array::BSTArray_Add_ExtraDataObjects(const uint32_t* amValue)
{
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(uint32_t));
    new ((uint32_t*)data + index) uint32_t(*amValue);
    return index;
}
}   // namespace ns_BSTArray_Add_ExtraDataObjects

// @f4 0x1400d82f0  bscore/BSTArray.inl:584
namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_Add {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t BSTArray_AITimeStamp_BSTArrayHeapAllocator_Add(UInt32Array* array, const uint32_t* aValue)
{
	return array->PushBack(*aValue);
}
}   // namespace ns_BSTArray_AITimeStamp_BSTArrayHeapAllocator_Add
