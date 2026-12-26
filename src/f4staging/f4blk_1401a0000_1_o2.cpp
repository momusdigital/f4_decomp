// src/f4staging/f4blk_1401a0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x1401a1040
namespace f4m_1401a1040 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_14002b010(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1401a1040(void* object, uint32_t flags)
{
    FUN_14002b010(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401a1040

// @f4 0x1401a10a0
namespace f4m_1401a10a0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1401a09d0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1401a10a0(void* object, uint32_t flags)
{
    FUN_1401a09d0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401a10a0

// @f4 0x1401a1100
namespace f4m_1401a1100 {
// src: PC_PDB_2019 0x1401a1100
// Shared/misc/BGSInteractionUtils.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    return DAT_1438cc980;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void FUN_141b10fc0(BSTArrayBase* pBase);

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    void* pScrapHeap;
    void* pBuffer;
    unsigned int uiCapacity;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    ~BSScrapArray()
    {
        if (pBuffer)
        {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
};

namespace InteractionUtils
{
    struct EntryPoint;

    struct MarkerData
    {
        unsigned int iMarkerId;
        BSScrapArray<EntryPoint> EntriesA;
    };
}

// InteractionUtils::MarkerData::`scalar deleting destructor'
void* FUN_1401a1100(InteractionUtils::MarkerData* p, unsigned int uiFlags)
{
    p->InteractionUtils::MarkerData::~MarkerData();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace f4m_1401a1100

// @f4 0x1401a1180
namespace f4m_1401a1180 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1407ff8b0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1401a1180(void* object, uint32_t flags)
{
    FUN_1407ff8b0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401a1180

// @f4 0x1401a11e0
namespace f4m_1401a11e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414d8570(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1401a11e0(hkObj* self, uint32_t flags) {
    FUN_1414d8570(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1401a11e0

// @f4 0x1401a1240
namespace f4m_1401a1240 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_1414d8570(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1401a1240(hkObj* self, uint32_t flags) {
    FUN_1414d8570(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1401a1240

// @f4 0x1401a12a0
namespace f4m_1401a12a0 {
// src: PC_PDB_2019 0x1401a12a0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern int DAT_145b02960;
extern void FUN_1414d8570(void* self);

class MemoryAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Free(void* p, unsigned int size);
};

class MemoryRouter {
public:
    char m_pad[0x58];
    MemoryAllocator* m_allocator;
};

class ShapeObject {
public:
    char m_pad[0xa];
    unsigned short m_memSizeAndFlags;
    char m_rest[0x34];
};

void* FUN_1401a12a0(ShapeObject* self, unsigned int flags) {
    FUN_1414d8570(self);
    if (flags & 1) {
        unsigned long long size = sizeof(ShapeObject);
        unsigned short stored = self->m_memSizeAndFlags;
        if (stored != 0xffff)
            size = stored;
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->m_allocator->Free(self, static_cast<unsigned int>(size));
    }
    return self;
}
}   // namespace f4m_1401a12a0

// @f4 0x1401a1310
namespace f4m_1401a1310 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1401a1310(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1401a1310

// @f4 0x1401a1370
namespace f4m_1401a1370 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_1401a1370(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1401a1370

// @f4 0x1401a13d0
namespace f4m_1401a13d0 {
struct HitRecord {
    __forceinline HitRecord(const HitRecord& rhs) : a(rhs.a), b(rhs.b), c(rhs.c), d(rhs.d), e(rhs.e), f(rhs.f), g(rhs.g), h(rhs.h) {}

    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint64_t d;
    uint64_t e;
    uint32_t f;
    uint32_t g;
    uint32_t h;
};

struct HitRecordArray {
    uint32_t FUN_1401a13d0(const HitRecord* record);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of record and returns its index (or -1).
uint32_t HitRecordArray::FUN_1401a13d0(const HitRecord* record) {
    uint32_t cap = allocator.capacity;
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&allocator), cap, sizeof(HitRecord));
    if (index != static_cast<uint32_t>(-1)) {
        new (&static_cast<HitRecord*>(allocator.data)[index]) HitRecord(*record);
    }
    return index;
}
}   // namespace f4m_1401a13d0

// @f4 0x1401a1460
namespace f4m_1401a1460 {
// vftable of BSTArrayBase::IAllocatorFunctor (what the functor's destructor leaves behind).  src: RTTI
extern const void* const DAT_142c496c8[];

// BSTArrayBase constructor (not declared in BSTArray.h yet).
void FUN_141b10d00(BSTArrayBase* array) throw();

// A 0x28-byte element: a key, then its own BSScrapArray.
struct Element1401a1460 {
    Element1401a1460()
    {
        list.heap = NULL;
        list.data = NULL;
        list.capacity = 0;
        FUN_141b10d00(&listBase);
    }

    uint64_t key;                // 00
    BSScrapArrayAllocator list;  // 08
    BSTArrayBase listBase;       // 20
};

// A BSScrapArray of elements.
struct ElementArray1401a1460 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    uint32_t FUN_1401a1460();
};

// emplace_back(): append a default-constructed element; returns its index, or -1.
uint32_t ElementArray1401a1460::FUN_1401a1460()
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Element1401a1460));
    // The functor's destructor.
    *reinterpret_cast<const void* const**>(&functor) = DAT_142c496c8;
    if (index != 0xffffffff)
    {
        new (static_cast<Element1401a1460*>(allocator.data) + index) Element1401a1460;
    }
    return index;
}
}   // namespace f4m_1401a1460

// @f4 0x1401a14e0
namespace f4m_1401a14e0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_1401a14e0(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1401a14e0

// @f4 0x1401a1540
namespace f4m_1401a1540 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t FUN_1401a1540();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1401a1540()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace f4m_1401a1540

// @f4 0x1401a1580
namespace f4m_1401a1580 {
struct BSTTupleIDLE_ANIM_ROOTUint;  // BSTTuple<IDLE_ANIM_ROOT*,uint>
class ScrapHeap;

// BSTArray<BSTTuple<IDLE_ANIM_ROOT*,uint>, BSScrapArrayAllocator>
struct BSTTupleIDLE_ANIM_ROOTUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleIDLE_ANIM_ROOTUintArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSTTuple<IDLE_ANIM_ROOT*,uint>) */);
}
}   // namespace f4m_1401a1580

// @f4 0x1401a15c0
namespace f4m_1401a15c0 {
struct BGSBehaviorRootData;  // BGSBehaviorRootData
class ScrapHeap;

// BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>
struct BGSBehaviorRootDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSBehaviorRootDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BGSBehaviorRootData) */);
}
}   // namespace f4m_1401a15c0

// @f4 0x1401a1600
namespace f4m_1401a1600 {
struct CollectQualifyingIdlesHelperData;  // CollectQualifyingIdlesHelperData
class ScrapHeap;

// BSTArray<CollectQualifyingIdlesHelperData, BSScrapArrayAllocator>
struct CollectQualifyingIdlesHelperDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CollectQualifyingIdlesHelperDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(CollectQualifyingIdlesHelperData) */);
}
}   // namespace f4m_1401a1600

// @f4 0x1401a1640
namespace f4m_1401a1640 {
struct CollectQualifyingSubgraphsHelperData;  // CollectQualifyingSubgraphsHelperData
class ScrapHeap;

// BSTArray<CollectQualifyingSubgraphsHelperData, BSScrapArrayAllocator>
struct CollectQualifyingSubgraphsHelperDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CollectQualifyingSubgraphsHelperDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(CollectQualifyingSubgraphsHelperData) */);
}
}   // namespace f4m_1401a1640

// @f4 0x1401a1680
namespace f4m_1401a1680 {
struct InteractionUtils_EntryPoint;  // InteractionUtils::EntryPoint
class ScrapHeap;

// BSTArray<InteractionUtils::EntryPoint, BSScrapArrayAllocator>
struct InteractionUtils_EntryPointArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t InteractionUtils_EntryPointArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(InteractionUtils::EntryPoint) */);
}
}   // namespace f4m_1401a1680

// @f4 0x1401a16c0
namespace f4m_1401a16c0 {
struct InteractionUtils_InteractionCombatData;  // InteractionUtils::InteractionCombatData
class ScrapHeap;

// BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>
struct InteractionUtils_InteractionCombatDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t InteractionUtils_InteractionCombatDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(InteractionUtils::InteractionCombatData) */);
}
}   // namespace f4m_1401a16c0

// @f4 0x1401a1700
namespace f4m_1401a1700 {
struct InteractionUtils_InteractionData;  // InteractionUtils::InteractionData
class ScrapHeap;

// BSTArray<InteractionUtils::InteractionData, BSScrapArrayAllocator>
struct InteractionUtils_InteractionDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t InteractionUtils_InteractionDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 56  /* sizeof(InteractionUtils::InteractionData) */);
}
}   // namespace f4m_1401a1700

// @f4 0x1401a1740
namespace f4m_1401a1740 {
struct InteractionUtils_MarkerData;  // InteractionUtils::MarkerData
class ScrapHeap;

// BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>
struct InteractionUtils_MarkerDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t InteractionUtils_MarkerDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(InteractionUtils::MarkerData) */);
}
}   // namespace f4m_1401a1740

// @f4 0x1401a1780
namespace f4m_1401a1780 {
struct SubgraphIdentifier;  // SubgraphIdentifier
class ScrapHeap;

// BSTArray<SubgraphIdentifier, BSScrapArrayAllocator>
struct SubgraphIdentifierArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SubgraphIdentifierArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(SubgraphIdentifier) */);
}
}   // namespace f4m_1401a1780

// @f4 0x1401a17c0
namespace f4m_1401a17c0 {
namespace BSContainer {
enum ForEachResult { kContinue = 1, kStop = 0 };
}

struct SubgraphIdentifier
{
    uint64_t id;
};

class AnimationClipDataSingleton
{
public:
    class AnimationClipData
    {
    public:
        uint64_t a;
        uint64_t b;
    };

    bool GetClipInformation(const SubgraphIdentifier& arIdentifier, const BSFixedString& arClipName, AnimationClipData& arData) const;
};

extern AnimationClipDataSingleton* DAT_1458d0770;   // AnimationClipDataSingleton::pInstance

namespace BGSAttackDataUtils {
bool IsCombatEvent(const char* acEvent);
}

namespace InteractionUtils {
struct InteractionCombatData
{
    char data[0x30];
};
}

class BSScrapArrayAllocator {};

template <class T, class A>
class BSTArray
{
public:
    template <class P1, class P2, class P3, class P4>
    uint32_t Add(P1 a, P2 b, P3 c, P4 d);
};

struct ImportantEventData
{
    BSFixedString EventName;                    // 0x00
    uint32_t capacity;                          // 0x08 (top bit: local storage)
    uint32_t pad0c;
    union
    {
        BSFixedString* heap;                    // 0x10
        BSFixedString local[1];
    };
    uint32_t size;                              // 0x18
    uint32_t pad1c;
    bool bMotionDriven;                         // 0x20

    const BSFixedString& First() const
    {
        if (capacity & 0x80000000)
            return local[0];
        return heap[0];
    }
};

class IAnimationEventDataForEachFunctor
{
public:
    virtual ~IAnimationEventDataForEachFunctor();
    virtual BSContainer::ForEachResult AnimationEventDataOperator(const ImportantEventData& arEventData) = 0;
};

class InteractionCombatDataCollectFunctor : public IAnimationEventDataForEachFunctor
{
public:
    virtual BSContainer::ForEachResult AnimationEventDataOperator(const ImportantEventData& arEventData);

    SubgraphIdentifier Identifier;                                                                  // 0x08
    BSTArray<InteractionUtils::InteractionCombatData, BSScrapArrayAllocator>& rCombatData;          // 0x10
    bool bSuccess;                                                                                  // 0x18
};

// src: PC_PDB_2019 0x1401a17c0
BSContainer::ForEachResult InteractionCombatDataCollectFunctor::AnimationEventDataOperator(const ImportantEventData& arEventData)
{
    AnimationClipDataSingleton::AnimationClipData clipData = {0, 0};
    if (arEventData.size && BGSAttackDataUtils::IsCombatEvent(arEventData.EventName.QString()))
    {
        if (DAT_1458d0770->GetClipInformation(Identifier, arEventData.First(), clipData))
        {
            rCombatData.Add<const AnimationClipDataSingleton::AnimationClipData&, const SubgraphIdentifier&, const BSFixedString&, bool>(clipData, Identifier, arEventData.EventName, arEventData.bMotionDriven);
            bSuccess = true;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1401a17c0

// @f4 0x1401a1880
namespace f4m_1401a1880 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1401a1880(bool enable);
};

void NiCamera::FUN_1401a1880(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1401a1880

// @f4 0x1401a18b0
namespace f4m_1401a18b0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1401a18b0(bool enable);
};

void NiCamera::FUN_1401a18b0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1401a18b0

// @f4 0x1401a18e0
namespace f4m_1401a18e0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b114b0(void* self);

struct Element_1401a18e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct Container_1401a18e0 {
    uint64_t unk00;
    Element_1401a18e0* data;
    uint64_t unk10;
    uint32_t size;
};

extern "C" void FUN_1401a18e0(Container_1401a18e0* self, uint8_t freeMemory)
{
    Element_1401a18e0* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element_1401a18e0* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                FUN_141b41e60(&p->unk08);
                FUN_141b41e60(p);
                ++p;
            }
        }
        if (freeMemory != 0) {
            FUN_141b114b0(self);
        }
        self->size = 0;
    }
}
}   // namespace f4m_1401a18e0

// @f4 0x1401a1960
namespace f4m_1401a1960 {
void FUN_141b41e60(uint64_t);
void FUN_141b114b0(uint64_t);

void FUN_1401a1960(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  if (*(int64_t *)(argument1 + 8) != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value1 = *(int64_t *)(argument1 + 8) + 8;
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        FUN_141b41e60((uint64_t)(value1 + 8));
        FUN_141b41e60((uint64_t)(value1));
        value1 = value1 + 0x20;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b114b0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_1401a1960

// @f4 0x1401a19e0
namespace f4m_1401a19e0 {
void FUN_141b114b0(uint64_t);
void FUN_141b10fc0(uint64_t);

void FUN_1401a19e0(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  
  value1 = *(int64_t *)(argument1 + 8);
  if (value1 != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        if (*(int64_t *)(value1 + 8) != 0) {
          FUN_141b114b0((uint64_t)(value1));
          *(uint32_t *)(value1 + 0x18) = 0;
        }
        FUN_141b10fc0((uint64_t)(value1 + 0x18));
        value1 = value1 + 0x30;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b114b0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_1401a19e0

// @f4 0x1401a1a70
namespace f4m_1401a1a70 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1401a1a70(bool enable);
};

void NiCamera::FUN_1401a1a70(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1401a1a70

// @f4 0x1401a1aa0
namespace f4m_1401a1aa0 {
void FUN_141b41e60(uint64_t);
void FUN_1407ff8b0(uint64_t);
void FUN_141b114b0(uint64_t);
void FUN_141b10fc0(uint64_t);

void FUN_1401a1aa0(int64_t argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  uint64_t value3;
  int64_t value4;
  
  value4 = *(int64_t *)(argument1 + 8);
  if (value4 != 0) {
    if (*(uint32_t *)(argument1 + 0x18) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);
      do {
        FUN_141b41e60((uint64_t)(value4 + 0x28));
        value1 = *(int64_t *)(value4 + 8);
        if (value1 != 0) {
          if (*(uint32_t *)(value4 + 0x18) != 0) {
            value3 = (uint64_t)*(uint32_t *)(value4 + 0x18);
            do {
              FUN_1407ff8b0((uint64_t)(value1));
              value1 = value1 + 0x20;
              value3 = value3 - 1;
            } while (value3 != 0);
          }
          FUN_141b114b0((uint64_t)(value4));
          *(uint32_t *)(value4 + 0x18) = 0;
        }
        FUN_141b10fc0((uint64_t)(value4 + 0x18));
        value4 = value4 + 0x38;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      FUN_141b114b0((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 0x18) = 0;
  }
  return;
}
}   // namespace f4m_1401a1aa0

// @f4 0x1401a1b60
namespace f4m_1401a1b60 {
struct MarkerDataElement {
    uint64_t first;
    uint8_t allocator[8];
    void* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    uint32_t tail;
};

struct MarkerDataArray {
    uint32_t reserved[2];
    MarkerDataElement* data;
    uint8_t pad[8];
    uint32_t size;
};

void FUN_141b10fc0(uint32_t* size);
void FUN_141b114b0(void* allocator);

// BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::Clear  // src: PDB 1.10.155
// Clears every element's inner array, optionally releases the outer storage, and resets the size.
void ClearMarkerDataArray(MarkerDataArray* array, bool release)
{
    MarkerDataElement* element = array->data;
    if (element) {
        uint32_t count = array->size;
        if (count) {
            uint64_t remaining = count;
            uint32_t* innerSize = &element->size;
        loop_top:
            if (*(uint64_t*)((char*)innerSize - 0x10) != 0) {
                FUN_141b114b0((char*)innerSize - 0x18);
                *innerSize = 0;
            }
            FUN_141b10fc0(innerSize);
            innerSize += 10;
            if (--remaining)
                goto loop_top;
        }
        if (release) {
            FUN_141b114b0(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_1401a1b60

// @f4 0x1401a1bf0
namespace f4m_1401a1bf0 {
extern "C" void FUN_1407ff8b0(void*);
extern "C" void FUN_141b114b0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_1401a1bf0(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_1407ff8b0(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b114b0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1401a1bf0

// @f4 0x1401a1c60
namespace f4m_1401a1c60 {
extern "C" void FUN_14019e650(void* self, void* item);

struct Cls_1401a1c60 {
    uint8_t unk00[0x38];
    void* ptr38;
    uint8_t unk40[0x8];
    void* ptr48;
    uint8_t unk50[0x8];
    uint32_t count58;
};

extern "C" void FUN_1401a1c60(Cls_1401a1c60* self)
{
    uint32_t i = 0;
    if (self->count58 > 0) {
        do {
            void* base = self->ptr48;
            void* items = self->ptr38;
            uint64_t offset = static_cast<uint64_t>(i) * 3;
            offset <<= 4;
            void* item = static_cast<uint8_t*>(base) + 0x20 + offset;
            FUN_14019e650(items, item);
            ++i;
        } while (i < self->count58);
    }
}
}   // namespace f4m_1401a1c60

// @f4 0x1401a1cc0
namespace f4m_1401a1cc0 {
void FUN_141b10d00(BSTArrayBase* base);

struct Slot {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    BSTArrayBase tail;
    uint32_t unk1C;
};

struct Entry {
    uint64_t unk00;
    Slot slot;
};

static inline void InitSlot(Slot* s)
{
    s->unk00 = 0;
    s->unk08 = 0;
    s->unk10 = 0;
    FUN_141b10d00(&s->tail);
}

struct EntryList {
    uint64_t unk00;
    Entry* data;

    void FUN_1401a1cc0(uint32_t index, uint32_t count);
};

void EntryList::FUN_1401a1cc0(uint32_t index, uint32_t count)
{
    Entry* e = data + index;
    if (count) {
        size_t n = count;
        do {
            if (e)
                InitSlot(&e->slot);
            ++e;
            --n;
        } while (n);
    }
}
}   // namespace f4m_1401a1cc0

// @f4 0x1401a1d50
namespace f4m_1401a1d50 {
struct BGSBehaviorRootData {
    BSFixedString idleManagerRootToUse;
    BSFixedString behaviorRootFilename;
    unsigned __int64 identifier;
    bool firstPerson;
};

class ScrapHeap;
extern void FUN_141b41e60(BSFixedString* string);

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1401a1d50
void BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    BGSBehaviorRootData* first = static_cast<BGSBehaviorRootData*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        FUN_141b41e60(&first[i].behaviorRootFilename);
        FUN_141b41e60(&first[i].idleManagerRootToUse);
    }
}
}   // namespace f4m_1401a1d50

// @f4 0x1401a1da0
namespace f4m_1401a1da0 {
void FUN_141b41e60(void* member);

struct Entry
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

struct Owner
{
    void* unk00;
    Entry* entries;
};

// Releases both members of each entry in the range [index, index + count).
void FUN_1401a1da0(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_141b41e60(&entry->unk10);
        FUN_141b41e60(&entry->unk08);
        ++entry;
    }
}
}   // namespace f4m_1401a1da0

// @f4 0x1401a1df0
namespace f4m_1401a1df0 {
struct InnerArray {
    uint64_t unk00;
    void* data;
    uint32_t capacity;
    uint32_t unk14;
    BSTArrayBase base;
    uint64_t unk20;
    uint64_t unk28;
};

void FUN_141b114b0(InnerArray* array);
void FUN_141b10fc0(BSTArrayBase* base);

struct InnerArrayList {
    uint64_t unk00;
    InnerArray* data;
};

// Destroys count inner arrays starting at index.
void FUN_1401a1df0(InnerArrayList* list, uint32_t index, uint32_t count) {
    InnerArray* inner = &list->data[index];
    for (uint32_t i = 0; i < count; ++i, ++inner) {
        if (inner->data) {
            FUN_141b114b0(inner);
            inner->base.size = 0;
        }
        FUN_141b10fc0(&inner->base);
    }
}
}   // namespace f4m_1401a1df0

// @f4 0x1401a1f00
namespace f4m_1401a1f00 {
// Destroys a run of interaction marker records in a scrap-heap array: each record's entry-point array gives its block
// back to the scrap heap and its base is destroyed.
// Names from the PDB (src: PDB 1.10.155): BSTArray::DestructItems and QBuffer, InteractionUtils::MarkerData with
// iMarkerId and EntriesA, EntryPoint, BSScrapArrayAllocator with its members. BSScrapArrayAllocator::Deallocate is
// bound by name; BSTArrayBase's destructor is called by placeholder as include/ BSTArray.h says. The types are private
// stand-ins over include/ BSTArray.h until include/ has them.

class ScrapHeap;   // src: RTTI

// src: PDB 1.10.155 (members)
class BSScrapArrayAllocator
{
public:
    void Deallocate();
    void* QBuffer() { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void*      pBuffer;
    uint32_t   uiAllocSize;
};

void FUN_141b10fc0(BSTArrayBase* base);   // BSTArrayBase's destructor

template <class T, class Allocator>
class BSTArray : protected Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->pBuffer)
        {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    T* QBuffer() { return static_cast<T*>(Allocator::QBuffer()); }

    void DestructItems(uint32_t startIndex, uint32_t count);
};

namespace InteractionUtils {

struct EntryPoint;   // src: PDB 1.10.155

// src: PDB 1.10.155 (members)
struct MarkerData
{
    uint32_t                                     iMarkerId;
    BSTArray<EntryPoint, BSScrapArrayAllocator>  EntriesA;
};

}

template <>
void BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>::DestructItems(uint32_t startIndex, uint32_t count)
{
    InteractionUtils::MarkerData* items = QBuffer() + startIndex;
    for (uint32_t i = 0; i < count; ++i)
        items[i].~MarkerData();
}
}   // namespace f4m_1401a1f00

// @f4 0x1401a1f70
namespace f4m_1401a1f70 {
void FUN_1407ff8b0(void* entry);

struct EntryOwner_1401a1f70
{
    uint8_t unk00[8];
    uint8_t* entries;
};

void FUN_1401a1f70(EntryOwner_1401a1f70* owner, uint32_t index, uint32_t count)
{
    uint8_t* entry = owner->entries + ((uint64_t)index << 5);
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_1407ff8b0(entry);
        entry += 0x20;
    }
}
}   // namespace f4m_1401a1f70
