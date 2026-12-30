// Functions of shared/pathfinding/builders/PathBuilderLOS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "shared/PolymorphicObject.h"
#include "types/PathingRequestLOS.h"

// @f4 0x1407a5650  bspathfinding/BSPathfind.h:553
class PathBuilderLOS
{
public:
    class PathBuilderLOSPath;
};

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestLOS, PathBuilderLOS::PathBuilderLOSPath>)
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory
{
public:
    AutoRegisterPathBuilderFactory(unsigned int typeId);
    virtual ~AutoRegisterPathBuilderFactory();
    virtual void* CreateBuilder();
};

// Registers the factory under its type id, growing the registry until the
// insert succeeds.
template <class Request, class Builder>
AutoRegisterPathBuilderFactory<Request, Builder>::AutoRegisterPathBuilderFactory(unsigned int typeId)
{
    const unsigned int key = typeId;
    void* factory = this;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &typeId, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
}

template AutoRegisterPathBuilderFactory<PathingRequestLOS, PathBuilderLOS::PathBuilderLOSPath>::AutoRegisterPathBuilderFactory(unsigned int);

// @f4 0x1407a5710  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_ctor_PathBuilderLOS {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" bool BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

struct Cls {
    uint8_t unk00[0x10];
    uint32_t size;
};

extern "C" Cls* BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_ctor_PathBuilderLOS(Cls* self, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->size);
    self->size = 0;
    void* functor[2];
    functor[0] = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor[1] = self;
    uint32_t required = aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize;
    bool ok = BSTArrayBase_InitialReserve(&self->size, functor, required, 0x18);
    if (ok && aiInitialSize != 0) {
        self->size = aiInitialSize;
    }
    return self;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_ctor_PathBuilderLOS

// @f4 0x1407a57a0  bscore/BSTArray.inl:72
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_ctor_uint {
// The functor handed to BSTArrayBase::InitialReserve: the allocator functor's vtable pointer and
// the allocator whose heap block gets reserved.  // src: PDB 1.10.155
struct AllocatorFunctor {
    const void* vftable;               // 0x00
    BSTArrayHeapAllocator* allocator;  // 0x08
};

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>: the allocator's block first, the
// element count at 0x10.  // src: PDB 1.10.155
struct BSTArrayTriLocation {
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   unsigned int aiReserveSize, unsigned int aiItemSize);

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::BSTArray(unsigned int aiReserveSize,
// unsigned int aiInitialSize)  // src: PDB 1.10.155
BSTArrayTriLocation* BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_ctor_uint(BSTArrayTriLocation* array, unsigned int aiReserveSize,
                                   unsigned int aiInitialSize)
{
    AllocatorFunctor functor;

    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    array->base.size = 0;
    functor.allocator = &array->allocator;

    unsigned int reserveSize = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        reserveSize = aiReserveSize;

    if (BSTArrayBase_InitialReserve(&array->base, (BSTArrayBase::IAllocatorFunctor*)&functor, reserveSize, 0x20) &&
        aiInitialSize != 0)
    {
        array->base.size = aiInitialSize;
    }
    return array;
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_ctor_uint

// @f4 0x1407a58b0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestLOS {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestLOS(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPathBuilderFactoryBase_vftable;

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
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestLOS

// @f4 0x1407a5900  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestLOS {
struct ProcedureFragment {
    long count;
};
void BSPathingSolution_dtor(ProcedureFragment*) throw();

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct StoredHeapFragment {
    ProcedureFragment* value;
    ~StoredHeapFragment() throw()
    {
        ProcedureFragment* v = value;
        if (v && _InterlockedDecrement(&v->count) == 0) {
            BSPathingSolution_dtor(v);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(v, false);
        }
    }
};

class PathingRequestLOS {
public:
    virtual void* Delete(uint32_t) throw();
    virtual int GetType() throw();
    long uiRefCount;
};

struct PathTargetRef {
    PathingRequestLOS* value;
    PathTargetRef(const PathTargetRef& o) throw() : value(o.value)
    {
        if (value)
            _InterlockedIncrement(&value->uiRefCount);
    }
    ~PathTargetRef() throw()
    {
        PathingRequestLOS* v = value;
        if (v && _InterlockedDecrement(&v->uiRefCount) == 0)
            v->Delete(1);
    }
};

int PathingRequestLOS_GetClassType() throw();
bool PathBuilderLOS_BuildLOSPath(PathTargetRef*, StoredHeapFragment*) throw();

bool AutoRegisterPathBuilderFactory_BuildPath_PathingRequestLOS(void* self, PathTargetRef* target, StoredHeapFragment* aspRetSolution) throw()
{
    bool result;
    if (target->value && target->value->GetType() == PathingRequestLOS_GetClassType()) {
        PathTargetRef copy(*target);
        result = PathBuilderLOS_BuildLOSPath(&copy, aspRetSolution);
    } else {
        result = false;
    }
    aspRetSolution->~StoredHeapFragment();
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestLOS

// @f4 0x1407a5a70  bspathfinding/BSPathingSolution.h:511
struct BSPathingSolution {
    uint8_t unk00[8];
    uint32_t flags;
    uint32_t unk0c;
    void* VirtualPathingNodes_ExtendedBuffer_Core_Buffer;
};

extern "C" void* BSPathingSolution_GetVirtualNode(BSPathingSolution* self, uint32_t index)
{
    void* base;
    if (self->flags & 0x80000000U) {
        base = &self->VirtualPathingNodes_ExtendedBuffer_Core_Buffer;
    } else {
        base = self->VirtualPathingNodes_ExtendedBuffer_Core_Buffer;
    }
    return reinterpret_cast<uint8_t*>(base) + static_cast<uint64_t>(index) * 0x38;
}

// @f4 0x1407a5aa0  bspathfinding/BSPathingSolution.h:506
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    unsigned int unk80;
};

unsigned int BSPathingSolution_GetVirtualNodeCount(C* self)
{
    return self->unk80;
}

// @f4 0x1407a5ab0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 24);
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1407a5af0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 32);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_InitialReserve

// @f4 0x1407a5b30  bscore/BSTArray.inl:1495
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_InitialSetup {
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize); // allocates the block

// src: modding community (BSTArray of 24-byte elements)
class LocalBSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_InitialSetup(uint32_t capacity, uint32_t count);
};

// Empties the array, allocates room for max(capacity, count) elements and, on success, sets the size to count.
void LocalBSTArray::BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_InitialSetup(uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (BSTArrayBase_InitialReserve(this, functor, aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize, 0x18) && aiInitialSize)
    {
        size = aiInitialSize;
    }
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_InitialSetup

// @f4 0x1407a5b90  bscore/BSTArray.inl:1495
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveHeapArrayFor20ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x20) && count) {
        entries->size = count;
    }
}

// @f4 0x142a66e20  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PathBuilderLOS {
extern float DEG_1_PathBuilderLOS;
extern float DEG_15_PathBuilderLOS;

// Derives one global setting from another at startup.
void init_DEG_15_PathBuilderLOS()
{
    DEG_15_PathBuilderLOS = DEG_1_PathBuilderLOS * 15.0f;
}
}   // namespace ns_init_DEG_15_PathBuilderLOS

// @f4 0x142a66e40  bscore/bscoremath.h:44
extern float DEG_TO_RAD_PathBuilderLOS;
extern float DEG_1_PathBuilderLOS;

void init_DEG_1_PathBuilderLOS()
{
    DEG_1_PathBuilderLOS = DEG_TO_RAD_PathBuilderLOS;
}

// @f4 0x142a66e60  shared/pathfinding/builders/PathBuilderLOS.cpp:34
namespace ns_init_PathBuilderLOS_autoRegisterPathBuilderLOSPath {
extern char PathBuilderLOS_autoRegisterPathBuilderLOSPath;
int PathingRequestLOS_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_PathingRequestLOS(void* apThis, int aiValue);
void atexit_PathBuilderLOS_autoRegisterPathBuilderLOSPath();
int atexit_atonexit(void (*apFunc)());

void init_PathBuilderLOS_autoRegisterPathBuilderLOSPath()
{
	AutoRegisterPathBuilderFactory_ctor_PathingRequestLOS(&PathBuilderLOS_autoRegisterPathBuilderLOSPath, PathingRequestLOS_GetClassType());
	atexit_atonexit(atexit_PathBuilderLOS_autoRegisterPathBuilderLOSPath);
}
}   // namespace ns_init_PathBuilderLOS_autoRegisterPathBuilderLOSPath

// @f4 0x142a66e90  bspathfinding/MovementDefines.h:247
extern float DEG_15_PathBuilderLOS;
extern float fMaxAngleToConsiderForwardC_PathBuilderLOS;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderLOS()
{
    fMaxAngleToConsiderForwardC_PathBuilderLOS = DEG_15_PathBuilderLOS;
}

// @f4 0x142a66eb0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PathBuilderLOS {
extern float DEG_1_PathBuilderLOS;
extern float fSmallAngleS_PathBuilderLOS;

void init_Movement_Constants_fSmallAngleS_PathBuilderLOS()
{
    fSmallAngleS_PathBuilderLOS = DEG_1_PathBuilderLOS;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathBuilderLOS

// @f4 0x142a66ed0  bspathfinding/MovementDefines.h:208
extern float DEG_1_PathBuilderLOS;
extern float fSmallAngleSpeedS_PathBuilderLOS;

void init_Movement_Constants_fSmallAngleSpeedS_PathBuilderLOS()
{
    fSmallAngleSpeedS_PathBuilderLOS = DEG_1_PathBuilderLOS;
}

// @f4 0x142bbe7f0
namespace ns_atexit_PathBuilderLOS_autoRegisterPathBuilderLOSPath {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* PathBuilderLOS_autoRegisterPathBuilderLOSPath;

void atexit_PathBuilderLOS_autoRegisterPathBuilderLOSPath()
{
    PathBuilderLOS_autoRegisterPathBuilderLOSPath = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_PathBuilderLOS_autoRegisterPathBuilderLOSPath
