// Functions of shared/pathfinding/builders/PathBuilderCommonRequests in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include "shared/PolymorphicObject.h"
#include "shared/IPathBuilderFactoryBase.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/RefCounted.h"
#include "types/PathingRequestStopMoving.h"
#include "types/PathingRequestRotate.h"

// @f4 0x140799960  shared/pathfinding/builders/PathBuilderCommonRequests.cpp:34
namespace ns_BuildZeroLengthPath {
// A point (three floats) passed by value.
struct P9960Point {
    float x;   // 00
    float y;   // 04
    float z;   // 08

    P9960Point(float x, float y, float z) : x(x), y(y), z(z) {}
};

// A key made from a name (0x30 bytes).
struct P9960Key {
    char unk00[0x30];   // 00
};

// The object being reset: a part at +0x08 and the point table at +0x90.
struct BSPathingSolution {
    char unk00[0x08];    // 00
    char part[0x88];     // 08
    char points[0x08];   // 90
};

// What the visitor captures: the source object (its name at +0x10).
struct P9960Capture {
    char* source;   // 00
};

extern float NiPoint3_ZERO;  // the default point's x
extern float NiPoint3_ZERO_y;  // the default point's y
extern float NiPoint3_ZERO_z;  // the default point's z

void* BSPathingLocation_ctor_2(P9960Key* key, const void* name);                 // makes a key from a name
void BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(void* part, void* key);                            // clears the part's entry for a key
void BSPathingSolution_SetLoadedVirtualNodeIndices(BSPathingSolution* target, uint32_t unk1, uint32_t unk2); // refreshes the target
void BSTArray_Add_BSPathingNode(void* points, void* key, P9960Point* point);       // sets the point for a key

// src: reasoned name (a capturing visitor; the real name is not known yet).
// Clears the target's entries for the source's name twice, refreshes the target, then sets the name's point to the
// default point twice. Always continues.
bool BuildZeroLengthPath(P9960Capture* aspRequest, BSPathingSolution** aspRetSolution)
{
    const void* name = aspRequest->source + 0x10;
    P9960Key key;
    BSPathingSolution* object = *aspRetSolution;
    BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(object->part, BSPathingLocation_ctor_2(&key, name));
    object = *aspRetSolution;
    BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(object->part, BSPathingLocation_ctor_2(&key, name));
    BSPathingSolution_SetLoadedVirtualNodeIndices(*aspRetSolution, 0, 1);
    {
        object = *aspRetSolution;
        P9960Point point(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
        BSTArray_Add_BSPathingNode(object->points, BSPathingLocation_ctor_2(&key, name), &point);
    }
    {
        object = *aspRetSolution;
        P9960Point point(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
        BSTArray_Add_BSPathingNode(object->points, BSPathingLocation_ctor_2(&key, name), &point);
    }
    return true;
}
}   // namespace ns_BuildZeroLengthPath

// @f4 0x140799ab0  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequest {
extern const unsigned char AutoRegisterPathBuilderFactory_vftable_PathingRequest[];


// One slot of the factory scatter table: identifier -> factory, chained to the next slot.
struct PathBuilderFactoryEntry
{
    unsigned int identifier;
    const IPathBuilderFactoryBase* factory;
    PathBuilderFactoryEntry* next;
};

// BSTStaticHashMapBase<unsigned int, const IPathBuilderFactoryBase*, 64>: inline storage, table header, entries.
struct PathBuilderFactoryMap
{
    PathBuilderFactoryEntry staticEntries[64];
    unsigned int padding;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    PathBuilderFactoryEntry* sentinel;
    PathBuilderFactoryEntry* entries;
};


extern "C" void* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
extern "C" void BSCRC32_GenerateCRC_2(unsigned int* aiCRC, unsigned int aData, unsigned int aiCRCStart);
extern "C" bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(PathBuilderFactoryMap* map, PathBuilderFactoryEntry* entries, unsigned int hash,
                              const unsigned int* key, const IPathBuilderFactoryBase* const* value,
                              NoOpPreviousValueFunctor* previous);
extern "C" void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(PathBuilderFactoryMap* map);

struct AutoRegisterPathBuilderFactory
{
    const void* vftable;

    AutoRegisterPathBuilderFactory(unsigned int aIdentifier);
};

// src: PC_PDB_2019 0x140799ab0
AutoRegisterPathBuilderFactory::AutoRegisterPathBuilderFactory(unsigned int aIdentifier)
{
    unsigned int identifier = aIdentifier;
    vftable = AutoRegisterPathBuilderFactory_vftable_PathingRequest;
    const IPathBuilderFactoryBase* factory = reinterpret_cast<const IPathBuilderFactoryBase*>(this);
    PathBuilderFactoryMap* map = reinterpret_cast<PathBuilderFactoryMap*>(static_cast<uint8_t*>(BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase()) + 8);

    unsigned int crc;
    BSCRC32_GenerateCRC_2(&crc, identifier, 0);
    unsigned int hash = crc;

    NoOpPreviousValueFunctor previous;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(map, map->entries, hash, &aIdentifier, &factory, &previous))
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(map);
}
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequest

// @f4 0x140799b70  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestRotate {
// The builder table the factory registers into; only the fields the factory
// touches are modelled.  src: reasoned name
struct PathBuilderBase {
    char pad00[4];       // 0x000
    uint32_t mask;       // 0x004
    uint32_t count;      // 0x008
    char pad0c[4];       // 0x00c
    void* head;          // 0x010
    char pad18[0x600];   // 0x018
    void* buckets;       // 0x618
};

// The registered path-builder factory object.  src: RTTI (class key)
struct PathingFactory {
    void* vtable;        // 0x000
};

extern "C" void* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern "C" bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(PathBuilderBase* self, void* buckets, uint32_t hash,
                              const int* key, void** owner, uint8_t* flag);
extern "C" void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(PathBuilderBase* self);
extern "C" char AutoRegisterPathBuilderFactory_vftable_PathingRequestRotate[];

// Registers the path-builder factory in the global builder table and returns it.
// src: RTTI (AutoRegisterPathBuilderFactory<PathingRequestRotate, PathBuilderRotatePath>)
PathingFactory* AutoRegisterPathBuilderFactory_ctor_PathingRequestRotate(PathingFactory* self, int aIdentifier)
{
    int key = aIdentifier;
    self->vtable = AutoRegisterPathBuilderFactory_vftable_PathingRequestRotate;
    void* owner = self;

    PathBuilderBase* base = (PathBuilderBase*)((char*)BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8);

    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, (uint32_t)key, 0);
    uint32_t id = hash;

    uint8_t flag;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(base, base->buckets, id, &aIdentifier, &owner, &flag))
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(base);

    return self;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestRotate

// @f4 0x140799c30  bspathfinding/BSPathfind.h:553
namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestStopMoving {
// src: PC_PDB_2019 0x140799c30


class IPathBuilderFactoryBase {
public:
    void* vftable;
};

namespace {
class PathBuilderStopMovingPath {};
}

struct PathBuilderFactoryEntry;

struct PathBuilderFactoryScatterTable {
    struct NoOpPreviousValueFunctor {};

    uint8_t pad00[0x618];
    PathBuilderFactoryEntry* pEntries;
};

struct PathBuilderFactoryManager {
    uint8_t pad00[8];
    PathBuilderFactoryScatterTable kTable;
};

extern "C" {
extern void* AutoRegisterPathBuilderFactory_vftable_PathingRequestStopMoving[];
PathBuilderFactoryManager* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(
    PathBuilderFactoryScatterTable* apTable,
    PathBuilderFactoryEntry* apEntries,
    uint32_t auiHash,
    const uint32_t& arKey,
    const IPathBuilderFactoryBase* const& arValue,
    PathBuilderFactoryScatterTable::NoOpPreviousValueFunctor& arFunctor);
void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(PathBuilderFactoryScatterTable* apTable);
void BSCRC32_GenerateCRC_2(uint32_t& arCRC, uint32_t aData, uint32_t aSeed);
}

template <class TRequest, class TBuilder>
class AutoRegisterPathBuilderFactory : public IPathBuilderFactoryBase, public TBuilder {
public:
    AutoRegisterPathBuilderFactory(unsigned int aIdentifier);
};

// src: PC_PDB_2019 0x140799c30
template <>
AutoRegisterPathBuilderFactory<PathingRequestStopMoving, PathBuilderStopMovingPath>::AutoRegisterPathBuilderFactory(unsigned int aIdentifier) {
    vftable = AutoRegisterPathBuilderFactory_vftable_PathingRequestStopMoving;
    uint32_t uiId = aIdentifier;
    const IPathBuilderFactoryBase* pFactory = this;
    PathBuilderFactoryScatterTable* pTable = &BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase()->kTable;
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_2(uiCRC, uiId, 0);
    uint32_t uiHash = uiCRC;
    PathBuilderFactoryScatterTable::NoOpPreviousValueFunctor kFunctor;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(pTable, pTable->pEntries, uiHash, aIdentifier, pFactory, kFunctor)) {
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(pTable);
    }
}
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_PathingRequestStopMoving

// @f4 0x140799da0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequest {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequest(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequest

// @f4 0x140799df0
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestRotate {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestRotate(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestRotate

// @f4 0x140799e40
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestStopMoving {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPathBuilderFactoryBase_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestStopMoving(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_PathingRequestStopMoving

// @f4 0x140799eb0  bspathfinding/BSPathfind.h:563
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequest {
extern unsigned MemoryManager_Instance_uiinitFence;  // src: PC_PDB_2019, uiinitFence

// src: PC_PDB_2019
class MemoryManager {
public:
    void Deallocate(void* memory, bool alignmentRequired) throw();

protected:
    static void UpdateInitState(char* storage, unsigned* initFence) throw();

    friend class BSPathingSolution;
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // src: PC_PDB_2019, cbuffer

// src: RTTI
class BSPathingRequest {
public:
    virtual ~BSPathingRequest() throw();
    virtual unsigned QClassType() const throw();  // src: reasoned name for the virtual type query

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    long DecRefCount() { return _InterlockedDecrement(&refCount); }

protected:
    long refCount;  // src: reasoned name from intrusive reference counting
};

// src: PC_PDB_2019
class PathingRequest : public BSPathingRequest {
public:
    long DecRefCount() { return _InterlockedExchangeAdd(&refCount, -1) - 1; }
};

extern "C" unsigned PathingRequest_GetClassType() throw();

// src: PC_PDB_2019
class BSPathingSolution {
public:
    ~BSPathingSolution() throw();

    long DecRefCount() { return _InterlockedDecrement(&refCount); }

    static void operator delete(void* memory) throw() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
    }

private:
    long refCount;  // src: reasoned name from intrusive reference counting
};

// src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* ptr) {
        if (ptr) {
            ptr->IncRefCount();
        }
    }

    template <class T>
    static void Release(T* ptr) {
        if (ptr && ptr->DecRefCount() == 0) {
            delete ptr;
        }
    }
};

// src: PC_PDB_2019
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(T* ptr) throw() : pPtr(ptr) { RefCount::Acquire(pPtr); }
    BSTSmartPointer(const BSTSmartPointer& other) throw() : pPtr(other.pPtr) {
        RefCount::Acquire(pPtr);
    }
    ~BSTSmartPointer() throw() { RefCount::Release(pPtr); }

    T* get() const { return pPtr; }

private:
    T* pPtr;
};

// src: PC_PDB_2019
class BSPathBuilder {
public:
    BSPathBuilder(const BSTSmartPointer<BSPathingRequest>& request,
                  const BSTSmartPointer<BSPathingSolution>& solution) throw();
    virtual ~BSPathBuilder() throw();
    virtual bool BuildPath() throw();

private:
    // The builder owns this state. Its fields are accessed by its out-of-line members.
    std::aligned_storage<0x58, 8>::type state;
};

namespace {
// src: PC_PDB_2019
class PathBuilderPathingRequest {
protected:
    bool BuildPath(const BSTSmartPointer<PathingRequest>& request,
                   const BSTSmartPointer<BSPathingSolution>& solution) const throw() {
        BSPathBuilder builder(request.get(), solution);
        return builder.BuildPath();
    }
};
}  // namespace


// src: PC_PDB_2019
template <class Request, class Builder>
class AutoRegisterPathBuilderFactory : public IPathBuilderFactoryBase, private Builder {
public:
    virtual bool BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                           BSTSmartPointer<BSPathingSolution> aspRetSolution) const throw();
};

// src: PC_PDB_2019 0x140799eb0
template <>
bool AutoRegisterPathBuilderFactory<PathingRequest, PathBuilderPathingRequest>::BuildPath(
    const BSTSmartPointer<BSPathingRequest>& aspRequest,
    BSTSmartPointer<BSPathingSolution> aspRetSolution) const throw() {
    bool builtPath;
    if (aspRequest.get() && aspRequest.get()->QClassType() == PathingRequest_GetClassType()) {
        BSTSmartPointer<PathingRequest> request(static_cast<PathingRequest*>(aspRequest.get()));
        builtPath = PathBuilderPathingRequest::BuildPath(request, aspRetSolution);
    } else {
        builtPath = false;
    }
    return builtPath;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathingRequest

// @f4 0x14079a1e0  shared/pathfinding/builders/PathBuilderCommonRequests.cpp:26
// A navigation request object: vtable at +0, intrusive count at +8.
struct NavTarget {
    virtual ~NavTarget() {}
    volatile long refCount;
};

// Holds one reference to a NavTarget for the duration of a scope.
struct NavRef {
    NavTarget* ptr;

    NavRef(NavTarget* p) : ptr(p) {
        if (p) _InterlockedIncrement(&p->refCount);
    }
    ~NavRef() {
        NavTarget* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) delete p;
    }
};

// Stand-in for the stack-local path builder object.
struct PathBuilderLocal {
    void* vtable;
    void* base00;
    void* base08;
    void* base10;
    void* base18;
    void* base20;
    void* base28;
    NavTarget* source;
    void* goal;
    void* field48;
    uint32_t field50;
    uint32_t field54;
    void* field58;
};

extern "C" void BSPathBuilder_ctor(void* builder, NavRef* source, void* goal);
extern "C" bool BSPathBuilder_BuildPath(void* builder);
extern "C" void BSPathBuilder_dtor(void* builder);

bool PathBuilderPathingRequest_BuildPath(void* self, NavTarget** source, void* goal) {
    PathBuilderLocal builder;
    {
        NavRef held(*source);
        BSPathBuilder_ctor(&builder, &held, goal);
    }
    bool ok = BSPathBuilder_BuildPath(&builder);
    BSPathBuilder_dtor(&builder);
    return ok;
}

// @f4 0x14079a250  shared/pathfinding/builders/PathBuilderCommonRequests.cpp:67
namespace ns_PathBuilderRotatePath_BuildPath {
struct Object;
struct BSPathingRequest;

struct Object
{
    PathingRequestRotate* m0; // +0x0
};


struct BSPathingRequest
{
    virtual void vf0(int);
};


unsigned char BuildZeroLengthPath(void*, void*, void*);

int PathBuilderRotatePath_BuildPath(void* apArg1, Object* apArg2, void* aspRetSolution)
{
    BSPathingRequest* tmp;
    tmp = (BSPathingRequest*)apArg2->m0;
    PathingRequestRotate* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m0->uiRefCount);
        value2 = (PathingRequestRotate*)tmp;
    }
    unsigned char result = BuildZeroLengthPath(&tmp, aspRetSolution, aspRetSolution);
    if (value2 != 0)
    {
        if (_InterlockedDecrement((long*)&value2->uiRefCount) == 0)
        {
            tmp->vf0(1);
        }
    }
    return result;
}
}   // namespace ns_PathBuilderRotatePath_BuildPath

// @f4 0x14079a2b0  shared/pathfinding/builders/PathBuilderCommonRequests.cpp:57
namespace ns_PathBuilderStopMovingPath_BuildPath {
extern "C" bool BuildZeroLengthPath(void* self, void* arg);


struct PathBuilderStopMovingPath {
    RefCounted* ptr;
};

extern "C" uint8_t PathBuilderStopMovingPath_BuildPath(PathBuilderStopMovingPath* self, void* arg, void* aspRetSolution)
{
    RefCounted* rbx = *static_cast<RefCounted**>(arg);
    RefCounted* local = rbx;
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
        rbx = local;
    }
    uint8_t edi = BuildZeroLengthPath(&local, aspRetSolution);
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            RefCounted* p = local;
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    return edi;
}
}   // namespace ns_PathBuilderStopMovingPath_BuildPath

// @f4 0x142a66710  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PathBuilderCommonRequests {
extern float DEG_1_PathBuilderCommonRequests;
extern float DEG_15_PathBuilderCommonRequests;

// Derives one global setting from another at startup.
void init_DEG_15_PathBuilderCommonRequests()
{
    DEG_15_PathBuilderCommonRequests = DEG_1_PathBuilderCommonRequests * 15.0f;
}
}   // namespace ns_init_DEG_15_PathBuilderCommonRequests

// @f4 0x142a66730  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PathBuilderCommonRequests {
extern float DEG_TO_RAD_PathBuilderCommonRequests;
extern float DEG_1_PathBuilderCommonRequests;

void init_DEG_1_PathBuilderCommonRequests()
{
    DEG_1_PathBuilderCommonRequests = DEG_TO_RAD_PathBuilderCommonRequests;
}
}   // namespace ns_init_DEG_1_PathBuilderCommonRequests

// @f4 0x142a66750  shared/pathfinding/builders/PathBuilderCommonRequests.cpp:73
// Static registration of the pathing request builder factory: it asks for the
// class id of PathingRequest, builds the registrar object, and hands the
// registrar's teardown to the runtime's exit table.
uint32_t PathingRequest_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_PathingRequest(void* registrar, uint32_t classID);
int atexit_atonexit(void* teardown);

extern unsigned char autoRegisterPathBuilderPathingRequest[];
extern unsigned char atexit_autoRegisterPathBuilderPathingRequest[];

// src: reasoned name (dynamic initializer of the AutoRegisterPathBuilderFactory
// object for PathingRequest; RTTI names the registered builder class)
int RegisterPathingRequestBuilderFactory()
{
    uint32_t classID = PathingRequest_GetClassType();
    AutoRegisterPathBuilderFactory_ctor_PathingRequest(autoRegisterPathBuilderPathingRequest, classID);
    return atexit_atonexit(atexit_autoRegisterPathBuilderPathingRequest);
}

// @f4 0x142a66780  shared/pathfinding/builders/PathBuilderCommonRequests.cpp:75
namespace ns_init_autoRegisterPathBuilderRotatePath {
extern char autoRegisterPathBuilderRotatePath;
int PathingRequestRotate_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_PathingRequestRotate(void* apThis, int aiValue);
void atexit_autoRegisterPathBuilderRotatePath();
int atexit_atonexit(void (*apFunc)());

void init_autoRegisterPathBuilderRotatePath()
{
	AutoRegisterPathBuilderFactory_ctor_PathingRequestRotate(&autoRegisterPathBuilderRotatePath, PathingRequestRotate_GetClassType());
	atexit_atonexit(atexit_autoRegisterPathBuilderRotatePath);
}
}   // namespace ns_init_autoRegisterPathBuilderRotatePath

// @f4 0x142a667b0  shared/pathfinding/builders/PathBuilderCommonRequests.cpp:74
namespace ns_init_autoRegisterPathBuilderStopMovingPath {
extern char autoRegisterPathBuilderStopMovingPath;
int PathingRequestStopMoving_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_PathingRequestStopMoving(void* apThis, int aiValue);
void atexit_autoRegisterPathBuilderStopMovingPath();
int atexit_atonexit(void (*apFunc)());

void init_autoRegisterPathBuilderStopMovingPath()
{
	AutoRegisterPathBuilderFactory_ctor_PathingRequestStopMoving(&autoRegisterPathBuilderStopMovingPath, PathingRequestStopMoving_GetClassType());
	atexit_atonexit(atexit_autoRegisterPathBuilderStopMovingPath);
}
}   // namespace ns_init_autoRegisterPathBuilderStopMovingPath

// @f4 0x142a667e0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderCommonRequests {
extern float DEG_15_PathBuilderCommonRequests;
extern float fMaxAngleToConsiderForwardC_PathBuilderCommonRequests;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderCommonRequests()
{
    fMaxAngleToConsiderForwardC_PathBuilderCommonRequests = DEG_15_PathBuilderCommonRequests;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PathBuilderCommonRequests

// @f4 0x142a66800  bspathfinding/MovementDefines.h:205
extern float DEG_1_PathBuilderCommonRequests;
extern float fSmallAngleS_PathBuilderCommonRequests;

void init_Movement_Constants_fSmallAngleS_PathBuilderCommonRequests()
{
    fSmallAngleS_PathBuilderCommonRequests = DEG_1_PathBuilderCommonRequests;
}

// @f4 0x142a66820  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathBuilderCommonRequests {
extern float DEG_1_PathBuilderCommonRequests;
extern float fSmallAngleSpeedS_PathBuilderCommonRequests;

void init_Movement_Constants_fSmallAngleSpeedS_PathBuilderCommonRequests()
{
    fSmallAngleSpeedS_PathBuilderCommonRequests = DEG_1_PathBuilderCommonRequests;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PathBuilderCommonRequests

// @f4 0x142bbe600
namespace ns_atexit_autoRegisterPathBuilderPathingRequest {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* autoRegisterPathBuilderPathingRequest;

void atexit_autoRegisterPathBuilderPathingRequest()
{
    autoRegisterPathBuilderPathingRequest = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_autoRegisterPathBuilderPathingRequest

// @f4 0x142bbe610
namespace ns_atexit_autoRegisterPathBuilderRotatePath {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* autoRegisterPathBuilderRotatePath;

void atexit_autoRegisterPathBuilderRotatePath()
{
    autoRegisterPathBuilderRotatePath = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_autoRegisterPathBuilderRotatePath

// @f4 0x142bbe620
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* autoRegisterPathBuilderStopMovingPath;

void atexit_autoRegisterPathBuilderStopMovingPath()
{
    autoRegisterPathBuilderStopMovingPath = &IPathBuilderFactoryBase_vftable;
}
