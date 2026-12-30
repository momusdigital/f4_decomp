// Functions of shared/pathfinding/pathing/PathingSpace in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include <windows.h>
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "types/BSPathingSpace.h"
#include "enums/BSCRC32.h"

// @f4 0x14077ba80  shared/pathfinding/pathing/PathingSpace.cpp:21
struct RC { unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct PathingSpace : RC { virtual ~PathingSpace(); void* m10; unsigned int m18; PathingSpace(); };
// src: RTTI
PathingSpace::PathingSpace() : m10(0), m18(0xffffffff) {}

// @f4 0x14077bab0  shared/pathfinding/pathing/PathingSpace.cpp:32
namespace ns_PathingSpace_ctor_TESWorldSpace {
struct WorldSpace;

struct TESObjectCELL
{
    void* vtable;
    uint8_t formState[0x38];
    uint16_t sCellFlags;
    uint8_t cellState[0x86];
    WorldSpace* pWorldSpace;
};

struct PathingReference
{
    uint32_t referenceCount;

    PathingReference() : referenceCount(0) {}
};

class TESObjectCELL;
struct PathingSpace : PathingReference
{
    enum Kind
    {
        Invalid = -1,
        InteriorCell = 0,
        ExteriorWorld = 1
    };

    virtual ~PathingSpace();
    PathingSpace(WorldSpace* worldSpace, TESObjectCELL* cell);

    void* space;
    Kind kind;
};

inline PathingSpace::PathingSpace(WorldSpace* worldSpace, TESObjectCELL* cell)
    : kind(Invalid)
{
    if (worldSpace)
    {
        space = worldSpace;
        kind = PathingSpace::ExteriorWorld;
        return;
    }

    if (!(cell->sCellFlags & 1))
    {
        WorldSpace* cellWorld = cell->pWorldSpace;
        if (cellWorld)
        {
            space = cellWorld;
            kind = PathingSpace::ExteriorWorld;
            return;
        }
    }

    space = cell;
    kind = PathingSpace::InteriorCell;
}

PathingSpace* PathingSpace_ctor(PathingSpace* pathingSpace, WorldSpace* apWorldSpace, TESObjectCELL* apCell)
{
    pathingSpace->PathingSpace::PathingSpace(apWorldSpace, apCell);
    return pathingSpace;
}
}   // namespace ns_PathingSpace_ctor_TESWorldSpace

// @f4 0x14077bb10  shared/pathfinding/pathing/PathingSpace.cpp:65
// The destructor of BSPathingSpace: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)


BSPathingSpace::~BSPathingSpace()
{
}

// @f4 0x14077bb30  shared/pathfinding/pathing/PathingSpace.cpp:71
namespace ns_PathingSpace_GetType {
extern "C" void BSCRC32_GenerateCRC_char_ForceCaseMode(int* out, const char* name, uint32_t a, uint32_t b);

// src: reasoned name — looks up a named pathing-space id.
int PathingSpace_GetType(int unused)
{
    int value = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&value, "PathingSpace", BSCRC32::FORCE_CASE_NONE, 0);
    return value;
}
}   // namespace ns_PathingSpace_GetType

// @f4 0x14077bb70  shared/pathfinding/pathing/PathingSpace.cpp:78
namespace ns_PathingSpace_GetClassType {
uint64_t BSCRC32_GenerateCRC_char_ForceCaseMode(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char str_PathingSpace[];

uint32_t PathingSpace_GetClassType()
{
    uint32_t icrc;
    icrc = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(reinterpret_cast<uintptr_t>(&icrc), reinterpret_cast<uintptr_t>(str_PathingSpace), BSCRC32::FORCE_CASE_NONE, 0);
    const uint32_t value3 = icrc;
    return value3;
}
}   // namespace ns_PathingSpace_GetClassType

// @f4 0x14077bbb0  shared/pathfinding/pathing/PathingSpace.cpp:90
namespace ns_PathingSpace_IsEqual {
// src: PC_PDB_2019 0x14077bbb0

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr) {
            RefManager::Acquire(pPtr);
        }
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject) {
            RefManager::Release(pObject);
        }
    }
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class TESWorldSpace;
class TESObjectCELL;

class BSPathingSpace
{
public:
    virtual unsigned int QType() const;
    virtual void Unk01();
    virtual void GetFlightMaximumHeightAtPosition();
    virtual ~BSPathingSpace();
    virtual bool IsEqual(const BSTSmartPointer<BSPathingSpace>& aspSpace) const = 0;
    volatile long uiRefCount;
};

class PathingSpace : public BSPathingSpace
{
public:
    enum PATHING_SPACE_TYPE
    {
        TYPE_WORLDSPACE = 0,
        TYPE_INTERIOR = 1
    };

    virtual bool IsEqual(const BSTSmartPointer<BSPathingSpace>& aspSpace) const;

    union {
        TESWorldSpace* pWorldSpace;
        TESObjectCELL* pInteriorCell;
    };                              // +0x10
    PATHING_SPACE_TYPE eType;       // +0x18
};

bool PathingSpace::IsEqual(const BSTSmartPointer<BSPathingSpace>& aspSpace) const
{
    bool bResult = false;
    if (aspSpace->QType() == QType()) {
        BSTSmartPointer<PathingSpace> spOther(static_cast<PathingSpace*>(aspSpace.get()));
        bResult = spOther->eType == eType && spOther->pWorldSpace == pWorldSpace;
    }
    return bResult;
}
}   // namespace ns_PathingSpace_IsEqual

// @f4 0x14077bc50  shared/pathfinding/pathing/PathingSpace.cpp:109
struct Arg3;
struct Object;

struct Arg3
{
	unsigned int u0;
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned int u18;
};

unsigned char TESWorldSpace_GetFlightMaxHeightAtPoint(unsigned __int64);

unsigned char PathingSpace_GetFlightMaximumHeightAtPosition(Object* apThis, void*, void*, Arg3* apArg3)
{
	apArg3->u0 = 0xff7fffff;
	if (apThis->u18 == 1)
	{
	unsigned char u102 = TESWorldSpace_GetFlightMaxHeightAtPoint(apThis->u10);
	unsigned __int64 v0 = u102;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	return 0;
}

// @f4 0x14077bca0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_PathingSpace_lambda_215df5de_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathingSpace_lambda_215df5de_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_PathingSpace_lambda_215df5de_operator_call

// @f4 0x14077bd70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingSpace_lambda_95024444_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PathingSpace_lambda_95024444_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PathingSpace_lambda_95024444_operator_call

// @f4 0x14077bd90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_PathingSpace_lambda_95024444_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool PathingSpace_lambda_95024444_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_PathingSpace_lambda_95024444_helper_func_cdecl

// @f4 0x14077be30
namespace ns_BSPathingSpace_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSPathingSpace_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSPathingSpace_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSPathingSpace_vftable;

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
}   // namespace ns_BSPathingSpace_scalar_deleting_dtor

// @f4 0x14077be80
namespace ns_PathingSpace_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSPathingSpace_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* PathingSpace_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSPathingSpace_vftable;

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
}   // namespace ns_PathingSpace_scalar_deleting_dtor
