// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "hkcdRay.h"
#include "shared/CFilter.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"

// @f4 0x140105270  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_TESObjectCELL_ctor_uint {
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
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_TESObjectCELL_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_TESObjectCELL_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1401052e0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_NiPointer_TESObjectREFR_ctor_uint {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of pointers taken from a scrap heap.
class PointerScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
PointerScrapArray* BSScrapArray_NiPointer_TESObjectREFR_ctor_uint(PointerScrapArray* array, uint32_t auiReserveSize)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(&array->size, &functor, auiReserveSize, 0x8);
    return array;
}
}   // namespace ns_BSScrapArray_NiPointer_TESObjectREFR_ctor_uint

// @f4 0x140105350  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_NiPointer_TESObjectREFR_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_NiPointer_TESObjectREFR_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_NiPointer_TESObjectREFR_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_NiPointer_TESObjectREFR_ctor

// @f4 0x140105390  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_CellAttachDetachEvent_BSTArrayHeapAllocator_ctor

// @f4 0x1401053b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_LoadingStatusChanged {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_LoadingStatusChanged(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_LoadingStatusChanged

// @f4 0x1401053d0  bscore/BSTArray.inl:56
namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_ctor_uint {
class TESObjectREFR;
struct ScrapHeap;
struct AllocatorFunctorVTable;
struct ScrapReferenceArray;

extern const AllocatorFunctorVTable BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct ScrapReferenceStorage
{
    ScrapHeap* heap;
    TESObjectREFR** entries;
    uint32_t capacity;
};

struct ScrapReferenceArray
{
    ScrapReferenceStorage storage;
    uint32_t size;
};

struct AllocatorFunctor
{
    const AllocatorFunctorVTable* vtable;
    ScrapReferenceArray* array;
};

uint32_t* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, AllocatorFunctor* allocator,
                   uint32_t capacity, uint32_t elementSize);

ScrapReferenceArray* BSTArray_TESObjectCELL_BSScrapArrayAllocator_ctor_uint(ScrapReferenceArray* array, uint32_t aiReserveSize)
{
    array->storage.heap = 0;
    array->storage.entries = 0;
    array->storage.capacity = 0;
    BSTArrayBase_ctor(&array->size);

    AllocatorFunctor allocator = { &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, array };
    BSTArrayBase_InitialReserve(&array->size, &allocator, aiReserveSize, sizeof(TESObjectREFR*));
    return array;
}
}   // namespace ns_BSTArray_TESObjectCELL_BSScrapArrayAllocator_ctor_uint

// @f4 0x140105440  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESObjectCELL_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESObjectCELL_BSTArrayHeapAllocator_ctor

// @f4 0x140105460  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESObjectREFR_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESObjectREFR_BSTArrayHeapAllocator_ctor

// @f4 0x140105480  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_TESActorBase_unsigned_short_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_TESActorBase_unsigned_short_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_TESActorBase_unsigned_short_BSTArrayHeapAllocator_ctor

// @f4 0x1401054a0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_ctor_uint {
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
ArrayStorage<BSScrapArrayAllocator>* BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_ctor_uint(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_ctor_uint
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140105510  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_NiPointer_TESObjectREFR_BSScrapArrayAllocator_ctor

// @f4 0x140105620  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_CellAttachDetachEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_CellAttachDetachEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_CellAttachDetachEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140105690  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_LoadingStatusChanged_Event_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_LoadingStatusChanged_Event_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_LoadingStatusChanged_Event_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140105ad0  bsmain/Setting.h:1010
namespace ns_SettingT_INIPrefSettingCollection_ctor_float {
struct Object;
class Type;

struct Object
{
	void** pVtable;
	float f8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

class Type
{

public:
	virtual void V0();
	virtual void Add(Object*);
};

extern __declspec(thread) unsigned int etMemContextS;
extern Type* SettingT_INIPrefSettingCollection_pCollection;
extern void* SettingT_INIPrefSettingCollection_vftable[];
void SettingT_INIPrefSettingCollection_InitCollection();

Object* SettingT_INIPrefSettingCollection_ctor_float(Object* apThis, unsigned __int64 apID, float afValue)
{
	apThis->u10 = apID;
	apThis->f8 = afValue;
	apThis->pVtable = SettingT_INIPrefSettingCollection_vftable;
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x63;
	SettingT_INIPrefSettingCollection_InitCollection();
	SettingT_INIPrefSettingCollection_pCollection->Add(apThis);
	etMemContextS = v0;
	return apThis;
}
}   // namespace ns_SettingT_INIPrefSettingCollection_ctor_float

// @f4 0x140105b50  bsmain/Setting.h:998
extern "C" {
    extern void* SettingT_INISettingCollection_vftable[];
    extern __declspec(thread) uint32_t etMemContextS;
    extern void __fastcall SettingT_INISettingCollection_InitCollection();
}

struct Coll {
    virtual void v0() = 0;
    virtual void __fastcall Register(void* setting) = 0;
};

extern "C" Coll* SettingT_INISettingCollection_pCollection;

struct Setting {
    void* vtbl;
    uint32_t name;
    uint32_t pad0c;
    void* defVal;

    // src: reasoned name
    Setting(void* a2, uint32_t a3);
};

Setting::Setting(void* a2, uint32_t a3)
    : defVal(a2), name(a3), vtbl(SettingT_INISettingCollection_vftable)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(this);
    etMemContextS = saved;
}

// @f4 0x140105bd0  bsmain/Setting.h:1004
namespace ns_SettingT_INISettingCollection_ctor_uint {
// SettingT<INISettingCollection>::SettingT<INISettingCollection>  // src: PDB 1.10.155

union SettingTValue {  // src: PDB 1.10.155
    int i;
};

class INISettingCollection;

template <typename TCollection>
class SettingT {  // src: PDB 1.10.155
public:
    SettingT(const char* apID, int aiValue);
    const void** __vftable;
    SettingTValue uValue;
    const char* pKey;
};

class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void Add(SettingT<INISettingCollection>* apSetting);
};

extern const void* SettingT_INISettingCollection_vftable[];
extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern __declspec(thread) int etMemContextS;
extern void SettingT_INISettingCollection_InitCollection();  // SettingT<INISettingCollection>::InitCollection  // src: PDB 1.10.155

template <typename TCollection>
SettingT<TCollection>::SettingT(const char* apID, int aiValue)
{
    pKey = apID;
    uValue.i = aiValue;
    __vftable = SettingT_INISettingCollection_vftable;
    int previous = etMemContextS;
    etMemContextS = 99;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(this);
    etMemContextS = previous;
}

template class SettingT<INISettingCollection>;
}   // namespace ns_SettingT_INISettingCollection_ctor_uint

// @f4 0x140105c60  shared/misc/GridCell.h:248
struct AutoDisableQueuedCellAttachDetach;

struct AutoDisableQueuedCellAttachDetach
{
	unsigned __int64 rGrid;
};

void GridCellArray_EnableQueuedCellAttachDetach(unsigned __int64, unsigned int);

AutoDisableQueuedCellAttachDetach* GridCellArray_AutoDisableQueuedCellAttachDetach_ctor(AutoDisableQueuedCellAttachDetach* apThis, unsigned __int64 auiArg1)
{
	apThis->rGrid = auiArg1;
	GridCellArray_EnableQueuedCellAttachDetach(auiArg1, 0);
	return apThis;
}

// @f4 0x140105ca0  bsresource/BSResourceEntryDB.h:432
extern "C" {
    void BSFixedString_ctor(void* param);
}

void* BSResource_EntryDBTraits_CArgs_ctor_TES(void* self) {
    ((uint8_t*)self)[0] = 0;
    BSFixedString_ctor((uint8_t*)self + 8);
    return self;
}

// @f4 0x140105cc0
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_CellAttachDetachEventSource_CellAttachDetachEventSourceSingleton_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct CellAttachDetachEventSourceSingleton {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t Source_cNotifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        Source_cNotifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
CellAttachDetachEventSourceSingleton* CellAttachDetachEventSource_CellAttachDetachEventSourceSingleton_ctor(CellAttachDetachEventSourceSingleton* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_CellAttachDetachEventSource_CellAttachDetachEventSourceSingleton_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140105d70
namespace ns_GatherQueuedRefFunctor_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct GatherQueuedRefFunctor { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
GatherQueuedRefFunctor* GatherQueuedRefFunctor_ctor(GatherQueuedRefFunctor* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_GatherQueuedRefFunctor_ctor

// @f4 0x140105f20  bshavok/bhkWorld.h:706
// Real name (PC_PDB_2019 0x140105f20):
//   bhkPickData::bhkPickData(CFilter aiFilter, NiPoint3 const& arFrom, NiPoint3 const& arTo)
// Stand-in class/struct layouts from PC_PDB_2019 / Havok 2014.1 (not yet in include/).

class hknpBSWorld
{
public:
    void addReference() const;
    void removeReference() const;
};

class hknpCollisionQueryCollector;

typedef hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkPadSpu<hknpBSWorld*> hknpCollisionFilter;

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }

    hknpMaterialId m_materialId;                  // 00
    hkPadSpu<unsigned int> m_collisionFilterInfo; // 04
    hkPadSpu<unsigned __int64> m_userData;        // 08
};

struct hknpCollisionQuery
{
    __forceinline hknpCollisionQuery()
    {
        m_filter = (hknpBSWorld*)0;
        m_levelOfDetail = 0;
    }

    hknpCollisionFilter m_filter;     // 00
    hknpQueryFilterData m_filterData; // 08
    unsigned char m_levelOfDetail;    // 18
};

static __forceinline void SetRayDirection(hkVector4Parameter direction, hkSimdRealParameter fraction, hkcdRay* ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(directionV);
    ray->m_direction = directionV;
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_invDirection = invDirection;
}

static __forceinline void SetRayEndpoints(hkcdRay& ray, hkVector4fParameter start, hkVector4fParameter end, hkSimdFloat32 fraction)
{
    hkVector4f direction;
    direction.setSub(end, start);
    SetRayDirection(direction, fraction, &ray);
    ray.m_origin = start;
}

struct hknpRayCastQuery : public hknpCollisionQuery
{
    __forceinline hknpRayCastQuery()
    {
        m_flags = 0;
    }

    hkcdRay m_ray;                  // 20
    hkPadSpu<unsigned int> m_flags; // 50
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        __forceinline void reset()
        {
            m_bodyId = hknpBodyId::invalid();
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = hknpMaterialId::invalid();
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }

        hknpBodyId m_bodyId;                               // 00
        hknpMaterialId m_shapeMaterialId;                  // 04
        hkPadSpu<unsigned int> m_shapeKey;                 // 08
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo; // 0c
        hkPadSpu<unsigned __int64> m_shapeUserData;        // 10
    };

    __forceinline hknpCollisionResult()
    {
        reset();
    }

    __forceinline void reset()
    {
        m_queryType = 0;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }

    hkVector4f m_position;              // 00
    hkVector4f m_normal;                // 10
    hkPadSpu<float> m_fraction;         // 20
    BodyInfo m_queryBodyInfo;           // 28
    BodyInfo m_hitBodyInfo;             // 40
    int m_queryType;                    // 58
    hkPadSpu<unsigned int> m_hitResult; // 5c
};

struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

// Per-TU internal const float fBS2HkScaleSC (dynamically initialized to 1.0f / fHk2BSScale).
extern const float fHk2BSScaleSC_TES;
static const float fBS2HkScaleSC_TES = 1.0f / fHk2BSScaleSC_TES;

class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        ALL_HIT = 0,
        CLOSEST_HIT = 1,
        ALL_HIT_TEMP = 2,
        INVALID = 3
    };

    bhkPickData(CFilter aiFilter, const NiPoint3& arFrom, const NiPoint3& arTo);

    hknpRayCastQuery npCastQuery;              // 00
    hknpRayCastQueryResult npResult;           // 60
    hkRefPtr<const hknpBSWorld> spCastWorld;   // c0
    unsigned __int64 CustomCollideLayers;      // c8
    hknpCollisionQueryCollector* pnpCollector; // d0
    COLLECTOR_TYPE eCollectorType;             // d8
    bool IncrementPickTime;                    // dc
    bool AllowFailedPicks;                     // dd
    bool bPickFailed;                          // de
};

// src: PC_PDB_2019 0x140105f20
bhkPickData::bhkPickData(CFilter aiFilter, const NiPoint3& arFrom, const NiPoint3& arTo)
    : spCastWorld()
    , CustomCollideLayers(0)
    , pnpCollector(0)
    , eCollectorType(INVALID)
    , IncrementPickTime(true)
    , AllowFailedPicks(true)
    , bPickFailed(false)
{
    npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.uiFilter;

    hkVector4f start;
    start(0) = arFrom.x * fBS2HkScaleSC_TES;
    start(1) = arFrom.y * fBS2HkScaleSC_TES;
    start(2) = arFrom.z * fBS2HkScaleSC_TES;
    start(3) = 0.0f;

    hkVector4f end;
    end(0) = arTo.x * fBS2HkScaleSC_TES;
    end(1) = arTo.y * fBS2HkScaleSC_TES;
    end(2) = arTo.z * fBS2HkScaleSC_TES;
    end(3) = 0.0f;

    SetRayEndpoints(npCastQuery.m_ray, start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
}
