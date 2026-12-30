// Functions of shared/pathfinding/builders/PathBuilderClosePoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "shared/PolymorphicObject.h"

// @f4 0x1407990d0  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_BSPathingNode {
struct Tag {};

struct Object;
struct Object2;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object2
{
    float m0;
    float m4;
    float m8;
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern unsigned char BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void* BSPathingLocation_ctor_2(void*, void*);
void* BSPathingLocation_dtor(void*);
void* BSPathingNode_ctor_BSPathingLocation_NiPoint3(void*, void*, void*);

int BSTArray_Add_BSPathingNode(Object* aP0, void* aP1, Object2* apArg1, Tag)
{
    StackObj30 tmp;
    unsigned char tmp2[48];
    StackObj20 tmp3;
    int value = aP0->m8;
    tmp.m8 = aP0;
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    unsigned int result = BSTArrayBase_AddUninitialized(&aP0->m10, &tmp, value, 0x48);
    tmp.m0 = BSTArrayBase_IAllocatorFunctor_vftable;
    void* value8 = apArg1;
    if (result != -1)
    {
        float value3 = apArg1->m4;
        tmp3.m0 = apArg1->m0;
        float value4 = apArg1->m8;
        tmp3.m4 = value3;
        tmp3.m8 = value4;
        void* result2 = BSPathingLocation_ctor_2(tmp2, aP1);
        uint64_t idx = result;
        void* target = (uint8_t*)aP0->m0 + idx * 72;
        if (target != 0)
        {
            BSPathingNode_ctor_BSPathingLocation_NiPoint3(target, result2, &tmp3);
        }
        BSPathingLocation_dtor(result2);
        value8 = result2;
    }
    BSPathingLocation_dtor(aP1);
    return result;
}
}   // namespace ns_BSTArray_Add_BSPathingNode

// @f4 0x1407991a0  bscore/BSTArray.inl:1366
namespace ns_BSTArray_ConstructItems_BSPathingNode_BSPathingLocation {
extern "C" void BSPathingNode_ctor_BSPathingLocation_NiPoint3(void* self, void* a, void* b);
extern "C" void BSPathingLocation_dtor(void* self);

struct Cls {
    void* data;
};

extern "C" void BSTArray_ConstructItems_BSPathingNode_BSPathingLocation(Cls* self, uint32_t aiStartIndex, uint32_t aiCount, void* aP0, void* aP1)
{
    uint8_t* rbx = static_cast<uint8_t*>(self->data) + static_cast<uint64_t>(aiStartIndex) * 0x48;
    if (aiCount != 0) {
        uint64_t edi = aiCount;
        do {
            if (rbx != nullptr) {
                BSPathingNode_ctor_BSPathingLocation_NiPoint3(rbx, aP0, aP1);
            }
            rbx += 0x48;
            --edi;
        } while (edi != 0);
    }
    BSPathingLocation_dtor(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSPathingNode_BSPathingLocation

// @f4 0x140799210  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestClosePoint {
class PathingRequestClosePoint;
namespace { class PathBuilderClosePointPath; }

char* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(char* registry, void* entries, unsigned int hash, unsigned int* key, void** factory, bool* inserted);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(char* registry);

extern const void* AutoRegisterPathBuilderFactory_vftable_PathingRequestClosePoint[];   // vtable of the close-point path builder factory

// Registers a close-point path builder factory under its type id, growing the registry until the insert succeeds.
void** AutoRegisterPathBuilderFactory_ctor_PathingRequestClosePoint(void** self, unsigned int aIdentifier)
{
    *self = AutoRegisterPathBuilderFactory_vftable_PathingRequestClosePoint;
    const unsigned int key = aIdentifier;
    void* factory = self;
    char* registry = BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8;
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, key, 0);
    const unsigned int hash = hashOut;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, *(void**)(registry + 0x618), hash, &aIdentifier, &factory, &inserted))
    {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);
    }
    return self;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestClosePoint

// @f4 0x1407992e0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestClosePoint {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestClosePoint(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestClosePoint

// @f4 0x140799330  bspathfinding/BSPathingSolution.h:417
namespace ns_BSPathingSolution_AddPathingNode {
struct PositionVector {
    float x;
    float y;
    float z;
};

struct PositionedEntryValue {
    float unknown00;
    float unknown04;
    float unknown08;
    float unknown0c;
    void* unknown10;
    void* unknown18;
    void* reference;
    uint16_t unknown28;
    uint8_t unknown2a;
    uint8_t unknown2b;
};

struct PositionedEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

class PositionedEntryOwner;

PositionedEntryValue* BSPathingLocation_ctor_2(PositionedEntryValue* destination, const PositionedEntryValue* source);
uint32_t BSTArray_Add_BSPathingNode(PositionedEntryArray* entries, PositionedEntryValue* value, const PositionVector* position);

// src: reasoned name from copying the value and appending it with its position.
uint32_t AddPositionedEntry(PositionedEntryOwner* owner, const PositionedEntryValue* arLocation,
                            const PositionVector& arTangent)
{
    PositionVector coordinates;
    coordinates.x = arTangent.x;
    coordinates.y = arTangent.y;
    coordinates.z = arTangent.z;

    PositionedEntryValue storage;
    PositionedEntryValue* copy = BSPathingLocation_ctor_2(&storage, arLocation);
    PositionedEntryArray* entries = reinterpret_cast<PositionedEntryArray*>(
        reinterpret_cast<unsigned char*>(owner) + 0x90);
    return BSTArray_Add_BSPathingNode(entries, copy, &coordinates);
}
}   // namespace ns_BSPathingSolution_AddPathingNode

// @f4 0x140799380  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_AddUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_BSPathingNode_BSTArrayHeapAllocator_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSPathingNode_BSTArrayHeapAllocator_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 72);
}
}   // namespace ns_BSTArray_BSPathingNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1407993c0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestClosePoint {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* pool, int* initFlag) throw();
void MemoryManager_Deallocate(void* pool, void* ptr, int flags) throw();

struct PathingRequest
{
    virtual void* DeleteThis(unsigned int flags) throw();
    virtual int GetTypeID() const throw();
    volatile long refCount;
};

struct PathingRequestClosePoint : PathingRequest
{
};

struct PathBuilderClosePointPath;
void BSPathingSolution_dtor(PathBuilderClosePointPath* path) throw();

struct PathBuilderClosePointPath
{
    volatile long refCount;
};

struct PathingRequestPtr
{
    PathingRequest* ptr;
};

struct ClosePointRequestPtr
{
    PathingRequestClosePoint* ptr;
    ClosePointRequestPtr(PathingRequestClosePoint* request) : ptr(request)
    {
        if (ptr)
            _InterlockedIncrement((long*)&ptr->refCount);
    }
    ~ClosePointRequestPtr()
    {
        PathingRequestClosePoint* request = ptr;
        if (request && _InterlockedDecrement((long*)&request->refCount) == 0)
            request->DeleteThis(1);
    }
};

struct ClosePointPathPtr
{
    PathBuilderClosePointPath* ptr;
    ClosePointPathPtr(const ClosePointPathPtr& other);
    ~ClosePointPathPtr()
    {
        PathBuilderClosePointPath* path = ptr;
        if (path && _InterlockedDecrement((long*)&path->refCount) == 0) {
            BSPathingSolution_dtor(path);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, path, 0);
        }
    }
};

int PathingRequestClosePoint_GetClassType() throw();
bool PathBuilderClosePointPath_BuildPath(void* builders, const ClosePointRequestPtr& request, ClosePointPathPtr& path) throw();

struct ClosePointPathBuilderFactory
{
    void* vtable;
    char builders;
    bool BuildPath(const PathingRequestPtr& request, ClosePointPathPtr path) throw();
};

// src: reasoned name; owner RTTI AutoRegisterPathBuilderFactory<PathingRequestClosePoint, PathBuilderClosePointPath>, slot 1
bool ClosePointPathBuilderFactory::BuildPath(const PathingRequestPtr& request, ClosePointPathPtr aspRetSolution) throw()
{
    bool result;
    if (request.ptr && request.ptr->GetTypeID() == PathingRequestClosePoint_GetClassType())
        result = PathBuilderClosePointPath_BuildPath(&builders, ClosePointRequestPtr(static_cast<PathingRequestClosePoint*>(request.ptr)), aspRetSolution);
    else
        result = false;
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequestClosePoint

// @f4 0x142a66640  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PathBuilderClosePoint {
extern float DEG_1_PathBuilderClosePoint;
extern float DEG_15_PathBuilderClosePoint;

// Derives one global setting from another at startup.
void init_DEG_15_PathBuilderClosePoint()
{
    DEG_15_PathBuilderClosePoint = DEG_1_PathBuilderClosePoint * 15.0f;
}
}   // namespace ns_init_DEG_15_PathBuilderClosePoint

// @f4 0x142a66660  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PathBuilderClosePoint {
extern float DEG_TO_RAD_PathBuilderClosePoint;
extern float DEG_1_PathBuilderClosePoint;

void init_DEG_1_PathBuilderClosePoint()
{
    DEG_1_PathBuilderClosePoint = DEG_TO_RAD_PathBuilderClosePoint;
}
}   // namespace ns_init_DEG_1_PathBuilderClosePoint

// @f4 0x142a66680  shared/pathfinding/builders/PathBuilderClosePoint.cpp:95
namespace ns_init_autoRegisterPathBuilderClosePointPath {
extern "C" {
int PathingRequestClosePoint_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_PathingRequestClosePoint(void* factory, int typeId);
int atexit_atonexit(void* obj);
extern char autoRegisterPathBuilderClosePointPath[];
extern char atexit_autoRegisterPathBuilderClosePointPath[];
}

int init_autoRegisterPathBuilderClosePointPath() {
    int typeId = PathingRequestClosePoint_GetClassType();
    AutoRegisterPathBuilderFactory_ctor_PathingRequestClosePoint(autoRegisterPathBuilderClosePointPath, typeId);
    return atexit_atonexit(atexit_autoRegisterPathBuilderClosePointPath);
}
}   // namespace ns_init_autoRegisterPathBuilderClosePointPath

// @f4 0x142a666b0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderClosePoint {
extern float DEG_15_PathBuilderClosePoint;
extern float fMaxAngleToConsiderForwardC_PathBuilderClosePoint;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderClosePoint()
{
    fMaxAngleToConsiderForwardC_PathBuilderClosePoint = DEG_15_PathBuilderClosePoint;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderClosePoint

// @f4 0x142a666d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PathBuilderClosePoint {
extern float DEG_1_PathBuilderClosePoint;
extern float fSmallAngleS_PathBuilderClosePoint;

void init_Movement_Constants_fSmallAngleS_PathBuilderClosePoint()
{
    fSmallAngleS_PathBuilderClosePoint = DEG_1_PathBuilderClosePoint;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PathBuilderClosePoint

// @f4 0x142a666f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathBuilderClosePoint {
extern float DEG_1_PathBuilderClosePoint;
extern float fSmallAngleSpeedS_PathBuilderClosePoint;

void init_Movement_Constants_fSmallAngleSpeedS_PathBuilderClosePoint()
{
    fSmallAngleSpeedS_PathBuilderClosePoint = DEG_1_PathBuilderClosePoint;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathBuilderClosePoint

// @f4 0x142bbe5f0
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* autoRegisterPathBuilderClosePointPath;

void atexit_autoRegisterPathBuilderClosePointPath()
{
    autoRegisterPathBuilderClosePointPath = &IPathBuilderFactoryBase_vftable;
}
