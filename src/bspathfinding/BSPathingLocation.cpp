// Functions of bspathfinding/BSPathingLocation in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <string.h>
#include <emmintrin.h>
#include <atomic>
#include "shared/BSStream.h"
#include "shared/FactoryCreator.h"
#include "shared/RefCounted.h"
#include "shared/RefObject.h"
#include "shared/Shared.h"
#include "NiPoint2.h"
#include "shared/FindTriangleForLocationFilter.h"
#include "shared/NavMeshInfo.h"
#include "fields/BSPathingLocation.h"
#include "types/BSNavmesh.h"
#include "types/BSCompressedNavmeshBounds.h"
#include "types/BSPathingCell.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingStreamWrite.h"
#include "types/BSPathingSpace.h"
#include "types/bhkWorld.h"
#include "shared/Resource.h"

// @f4 0x142488da0  bspathfinding/BSPathingLocation.cpp:47
uint32_t * BSPathingLocation_ctor(uint32_t *self)

{

  *self = 0x7f7fffff;

  self[1] = 0x7f7fffff;

  self[2] = 0x7f7fffff;

  *(uint64_t *)(self + 4) = 0;

  *(uint64_t *)(self + 6) = 0;

  *(uint64_t *)(self + 8) = 0;

  self[10] = 0xffff;

  return self;

}

// @f4 0x142488de0  bspathfinding/BSPathingLocation.cpp:66
namespace ns_BSPathingLocation_ctor_2 {

struct BSPathingLocation {
    uint32_t Location_x;
    uint32_t Location_y;
    uint32_t Location_z;
    uint32_t unk0c;
    uint64_t pNavMesh;
    uint64_t pNavMeshes;
    RefCounted* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

extern "C" BSPathingLocation* BSPathingLocation_ctor_2(BSPathingLocation* self, const BSPathingLocation& arLoc)
{
    self->Location_x = arLoc.Location_x;
    self->Location_y = arLoc.Location_y;
    self->Location_z = arLoc.Location_z;
    self->pNavMesh = arLoc.pNavMesh;
    self->pNavMeshes = arLoc.pNavMeshes;
    self->spCell = arLoc.spCell;
    RefCounted* p = arLoc.spCell;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    self->usTriangle = arLoc.usTriangle;
    self->uiFlags = arLoc.uiFlags;
    self->uiClientData = arLoc.uiClientData;
    return self;
}
}   // namespace ns_BSPathingLocation_ctor_2

// @f4 0x142488e40  bspathfinding/BSPathingLocation.cpp:78
namespace ns_BSPathingLocation_ctor_BSNavmeshTriLocation {

struct BSNavmeshInfo {
    char pad00[0x50];
    Shared* shared;   // 0x50
};

struct BSNavmeshTriLocation {
    BSNavmeshInfo* owner;     // 0x00
    uint16_t usTriangle;                // 0x08
    char pad0a[6];
    float pos[3];               // 0x10
};

struct BSPathingLocation {
    float pos[3];               // 0x00
    char pad0c[4];
    BSNavmeshInfo* owner;     // 0x10
    void* pNavMeshes;                // 0x18
    Shared* shared;   // 0x20
    uint16_t usTriangle;                // 0x28
    bool uiFlags;                 // 0x2a
    bool uiClientData;                 // 0x2b
};

BSPathingLocation* BSPathingLocation_ctor_BSNavmeshTriLocation(BSPathingLocation* self, const BSNavmeshTriLocation& arLoc) {
    self->pos[0] = arLoc.pos[0];
    self->pos[1] = arLoc.pos[1];
    self->pos[2] = arLoc.pos[2];
    BSNavmeshInfo* owner = arLoc.owner;
    self->pNavMeshes = 0;
    self->owner = owner;
    self->shared = owner->shared;
    Shared* shared = owner->shared;
    if (shared)
        _InterlockedIncrement(&shared->refCount);
    uint16_t id = arLoc.usTriangle;
    self->uiFlags = true;
    self->uiClientData = false;
    self->usTriangle = id;
    return self;
}
}   // namespace ns_BSPathingLocation_ctor_BSNavmeshTriLocation

// @f4 0x142488e90  bspathfinding/BSPathingLocation.cpp:91
namespace ns_BSPathingLocation_ctor_BSFastNavmeshTriLocation {
struct BSPathingCell
{
    virtual void* Destroy(uint32_t flags);

    volatile long refCount;     // 0x08
};

// Intrusive smart pointer: assignment adds a reference to the new object and drops the old one.
struct CountedPtr
{
    CountedPtr() throw() : object(0) {}

    CountedPtr& operator=(BSPathingCell* other)
    {
        BSPathingCell* old = object;
        if (other != old)
        {
            if (other)
                _InterlockedIncrement(&other->refCount);
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->Destroy(1);
        }
        return *this;
    }

    BSPathingCell* object;
};

struct Node
{
    uint8_t pad[0x50];
    BSPathingCell* counted; // 0x50
};

struct Src
{
    void* handle;               // 0x00
    uint16_t word;              // 0x08
    uint8_t pad0a[6];
    uint32_t a;                 // 0x10
    uint32_t b;                 // 0x14
    uint32_t c;                 // 0x18
};

Node* BSNavmesh_QNavmeshInfo(void* handle);

struct Dest_BSPathingLocation_ctor_BSFastNavmeshTriLocation
{
    Dest_BSPathingLocation_ctor_BSFastNavmeshTriLocation(const Src& src);

    uint32_t a;                 // 0x00
    uint32_t b;                 // 0x04
    uint32_t c;                 // 0x08
    uint32_t pad0c;
    Node* node;       // 0x10
    uint64_t zero18;            // 0x18
    CountedPtr counted;   // 0x20
    uint16_t word;              // 0x28
    bool flag2a;                // 0x2a
    bool flag2b;                // 0x2b
};

Dest_BSPathingLocation_ctor_BSFastNavmeshTriLocation::Dest_BSPathingLocation_ctor_BSFastNavmeshTriLocation(const Src& arLoc)
    : a(arLoc.a), b(arLoc.b), c(arLoc.c),
      node(arLoc.handle ? BSNavmesh_QNavmeshInfo(arLoc.handle) : 0),
      zero18(0), word(arLoc.word), flag2a(true), flag2b(false)
{
    if (node)
        counted = node->counted;
}
}   // namespace ns_BSPathingLocation_ctor_BSFastNavmeshTriLocation

// @f4 0x142488f30  bspathfinding/BSPathingLocation.cpp:107
namespace ns_BSPathingLocation_ctor_BSFastNavmeshEdgeLocation {
struct BSPathingCell
{
    virtual ~BSPathingCell();
    long uiRefCount;
};

struct BSNavmeshInfo
{
    char pad0[0x50];
    BSPathingCell* spCell;
};

extern "C" BSNavmeshInfo* BSNavmesh_QNavmeshInfo(void* aHandle);

class BSNavmesh;
struct BSFastNavmeshEdgeLocation
{
    BSNavmesh* pNavMesh;
    unsigned short volatile m_usField08;
    char pad0A[0x0E];
    float Location_x;
    float Location_y;
    float Location_z;
};

struct BSPathingLocation
{
    float Location_x;
    float Location_y;
    float Location_z;
    char pad0C[0x04];
    BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

BSPathingLocation* BSPathingLocation_ctor_BSFastNavmeshEdgeLocation(BSPathingLocation* self, const BSFastNavmeshEdgeLocation& arLoc)
{
    self->Location_x = arLoc.Location_x;
    self->Location_y = arLoc.Location_y;
    self->Location_z = arLoc.Location_z;

    self->pNavMesh = arLoc.pNavMesh ? BSNavmesh_QNavmeshInfo(arLoc.pNavMesh) : NULL;
    self->pNavMeshes = NULL;
    self->spCell = NULL;
    self->usTriangle = arLoc.m_usField08;
    self->uiFlags = 1;
    self->uiClientData = 0;

    if (self->pNavMesh)
    {
        BSPathingCell* p = self->pNavMesh->spCell;
        BSPathingCell* old = self->spCell;
        if (p != old)
        {
            if (p)
                _InterlockedIncrement(&p->uiRefCount);
            self->spCell = p;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
                delete old;
        }
    }
    return self;
}
}   // namespace ns_BSPathingLocation_ctor_BSFastNavmeshEdgeLocation

// @f4 0x142488fd0  bspathfinding/BSPathingLocation.cpp:203
namespace ns_BSPathingLocation_ctor_BSTSmartPointer {
struct BSPathingCell
{
    const void* dispatch;
    volatile long referenceCount;
};

struct ResourceResult
{
    Resource** entries;
    void* allocator;
    uint32_t count;
};

struct BSPathing
{
    virtual void Destroy();
    virtual ResourceResult* Resolve(BSPathingCell* source);
};

extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

struct NiPoint3
{
    uint32_t x;
    uint32_t y;
    uint32_t z;

    void CopyFrom(const NiPoint3& source)
    {
        x = source.x;
        y = source.y;
        z = source.z;
    }
};

struct BSPathingLocation
{
    NiPoint3 Location;
    Resource* pNavMesh;
    ResourceResult* pNavMeshes;
    BSPathingCell* spCell;
    union
    {
        uint32_t packedState;
        struct
        {
            uint16_t usTriangle;
            uint8_t uiFlags;
            uint8_t uiClientData;
        };
    };
};

BSPathingLocation* BSPathingLocation_ctor_BSTSmartPointer(BSPathingLocation* lookup, const NiPoint3& arLocation,
                              BSPathingCell* const& aspCell)
{
    lookup->Location.CopyFrom(arLocation);
    lookup->spCell = aspCell;
    if (aspCell)
        _InterlockedIncrement(&aspCell->referenceCount);
    lookup->packedState = 0xffff;

    if (aspCell)
    {
        ResourceResult* results = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->Resolve(aspCell);
        lookup->pNavMeshes = results;
        if (results && results->count == 1)
        {
            Resource* resource = results->entries[0];
            lookup->pNavMeshes = 0;
            lookup->uiFlags |= 1;
            lookup->pNavMesh = resource;
        }
        else
        {
            lookup->pNavMesh = 0;
            lookup->uiFlags &= ~1;
        }
    }
    else
    {
        lookup->pNavMesh = 0;
        lookup->pNavMeshes = 0;
    }

    return lookup;
}
}   // namespace ns_BSPathingLocation_ctor_BSTSmartPointer

// @f4 0x142489070  bspathfinding/BSPathingLocation.cpp:142
namespace ns_BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}

    float x;
    float y;
    float z;
};

class BSPathingCell {
public:
    virtual ~BSPathingCell();

    volatile long uiRefCount;   // 0x08
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }

    T* pPtr;
};

class BSNavmeshInfo {
public:
    uint32_t NavMeshID;                                 // 0x00
    NiPoint3 ApproxLocation;                            // 0x04
    void* pConnectedDoorsA;                             // 0x10
    uint32_t* pAdjacentMeshesA;                         // 0x18
    uint8_t AdjacentDynamicMeshesA[0x18];               // 0x20
    uint16_t usConnectedDoorCount;                      // 0x38
    uint16_t usAdjacentMeshCount;                       // 0x3a
    float fPreferredPercent;                            // 0x3c
    BSNavmesh* pNavMesh;                                     // 0x40
    BSCompressedNavmeshBounds* pBounds;                                      // 0x48
    BSTSmartPointer<BSPathingCell> spCell;              // 0x50
    uint16_t usPreferredStartIndex;                     // 0x58
    uint8_t uiFlags;                                    // 0x5a
};

struct NavmeshInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
};

class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3& arLocation, const BSNavmeshInfo* apNavMeshInfo);

    NiPoint3 Location;                                  // 0x00
    const BSNavmeshInfo* pNavMesh;                      // 0x10
    const NavmeshInfoArray* pNavMeshes;                 // 0x18
    BSTSmartPointer<BSPathingCell> spCell;              // 0x20
    uint16_t usTriangle;                                // 0x28
    uint8_t uiFlags;                                    // 0x2a
    uint8_t uiClientData;                               // 0x2b
};

// src: PC_PDB_2019 0x142489070
BSPathingLocation::BSPathingLocation(const NiPoint3& arLocation, const BSNavmeshInfo* apNavMeshInfo)
    : Location(arLocation),
      pNavMesh(apNavMeshInfo),
      pNavMeshes(0),
      spCell(apNavMeshInfo->spCell),
      usTriangle(0xffff),
      uiFlags(1),
      uiClientData(0)
{
}
}   // namespace ns_BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo

// @f4 0x1424890c0  bspathfinding/BSPathingLocation.cpp:159
namespace ns_BSPathingLocation_ctor_ushort {
struct NiPoint3
{
    void Set(const NiPoint3& o)
    {
        x = o.x;
        y = o.y;
        z = o.z;
    }

    int32_t x, y, z;
};


struct BSNavmeshInfo
{
    uint8_t               unk00[0x50];
    RefCounted* spCell; // 0x50
};

struct BSPathingLocation
{
    BSPathingLocation* BSPathingLocation_ctor_ushort(const NiPoint3& point, BSNavmeshInfo* source, uint16_t id); // constructor

    NiPoint3       point;  // 0x00
    uint8_t               unk0C[4];
    BSNavmeshInfo*     pNavMesh; // 0x10
    void*                 pNavMeshes;  // 0x18
    RefCounted* spCell;  // 0x20
    uint16_t              usTriangle;     // 0x28
    uint8_t               uiFlags; // 0x2a
    uint8_t               uiClientData;  // 0x2b
};

BSPathingLocation* BSPathingLocation::BSPathingLocation_ctor_ushort(const NiPoint3& arLocation, BSNavmeshInfo* apNavMeshInfo, uint16_t ausTriangleIndex)
{
    point.Set(arLocation);
    pNavMesh = apNavMeshInfo;
    pNavMeshes = NULL;
    spCell = apNavMeshInfo->spCell;
    if (apNavMeshInfo->spCell)
    {
        _InterlockedIncrement(&apNavMeshInfo->spCell->refCount);
    }
    usTriangle = ausTriangleIndex;
    uiFlags = 1;
    uiClientData = 0;
    return this;
}
}   // namespace ns_BSPathingLocation_ctor_ushort

// @f4 0x142489110  bspathfinding/BSPathingLocation.cpp:174
extern uint64_t BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
void BSPathingLocation_SetupData_FindTriangleForLocationFilter(uint64_t, uint64_t, uint64_t);

uint32_t * BSPathingLocation_ctor_NiPoint3(uint32_t *self,uint32_t *arLocation,uint64_t arHintLoc)

{

  *self = *arLocation;

  self[1] = arLocation[1];

  self[2] = arLocation[2];

  *(uint64_t *)(self + 4) = 0;

  *(uint64_t *)(self + 6) = 0;

  *(uint64_t *)(self + 8) = 0;

  self[10] = 0xffff;

  BSPathingLocation_SetupData_FindTriangleForLocationFilter((uint64_t)(self),(uint64_t)(arHintLoc),(uint64_t)(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS + 8));

  return self;

}

// @f4 0x142489170  bspathfinding/BSPathingLocation.cpp:190
void BSPathingLocation_SetupData_FindTriangleForLocationFilter(uint64_t, uint64_t, uint64_t);

uint32_t *

BSPathingLocation_ctor_FindTriangleForLocationFilter(uint32_t *self,uint32_t *arLocation,uint64_t arHintLoc,uint64_t arFilter)

{

  *self = *arLocation;

  self[1] = arLocation[1];

  self[2] = arLocation[2];

  *(uint64_t *)(self + 4) = 0;

  *(uint64_t *)(self + 6) = 0;

  *(uint64_t *)(self + 8) = 0;

  self[10] = 0xffff;

  BSPathingLocation_SetupData_FindTriangleForLocationFilter((uint64_t)(self),(uint64_t)(arHintLoc),(uint64_t)(arFilter));

  return self;

}

// @f4 0x1424891c0  bspathfinding/BSPathingLocation.cpp:52
namespace ns_BSPathingLocation_dtor {
struct BSPathingCell {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Drops the reference the object holds at +0x20; the last reference destroys the pointee (deleting destructor).
void BSPathingLocation_dtor(char* object)
{
    BSPathingCell* released = *reinterpret_cast<BSPathingCell**>(object + 0x20);
    if (released && _InterlockedDecrement(&released->refCount) == 0) {
        released->DeletingDestructor(1);
    }
}
}   // namespace ns_BSPathingLocation_dtor

// @f4 0x1424891f0  bspathfinding/BSPathingLocation.cpp:119
struct Object {
    virtual void unk00(int flags) = 0;

    long refCount;
    uint32_t unk0c;
};

struct CopyableRecord {
    uint32_t field00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    Object* object;
    uint16_t unk28;
    uint8_t unk2a;
    uint8_t unk2b;
};

CopyableRecord* BSPathingLocation_operator_assign(CopyableRecord* dest, const CopyableRecord* src)
{
    dest->field00 = src->field00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;
    dest->unk18 = src->unk18;
    dest->unk28 = src->unk28;
    dest->unk2a = src->unk2a;

    Object* incoming = src->object;
    Object* previous = dest->object;
    if (incoming != previous) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        dest->object = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk00(1);
    }

    dest->unk2b = src->unk2b;
    return dest;
}

// @f4 0x142489280  bspathfinding/BSPathingLocation.cpp:354
namespace ns_BSPathingLocation_SetNavMeshInfo {
class BSNavmeshInfo;
struct BSPathingLocation {
    uint8_t unk00[0x10];
    void* pNavMesh;
    uint64_t pNavMeshes;
    RefCounted* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
};

extern "C" void BSPathingLocation_SetNavMeshInfo(BSPathingLocation* self, void* apNavMeshInfo)
{
    self->pNavMeshes = 0;
    self->pNavMesh = apNavMeshInfo;
    RefCounted* rax = *reinterpret_cast<RefCounted**>(static_cast<uint8_t*>(apNavMeshInfo) + 0x50);
    RefCounted* rcx = self->spCell;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->spCell = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&rcx->refCount) == 0) {
                delete reinterpret_cast<BSPathingCell*>(rcx);
            }
        }
    }
    self->uiFlags |= 1;
    self->usTriangle = 0xFFFF;
}
}   // namespace ns_BSPathingLocation_SetNavMeshInfo

// @f4 0x1424892e0  bspathfinding/BSPathingLocation.cpp:371
namespace ns_BSPathingLocation_SetLocation {
class BSPathingCell
{
public:
    virtual void DeleteThis(uint32_t flags);   // 0x00
    volatile long refCount;                    // 0x08
};

struct BSPathingCellManager
{
    virtual void GetExteriorCellWidth();
    virtual bool FUN_Lookup(void* key, BSPathingCell** current, BSPathingCell** found);   // 0x08
};

extern BSPathingCellManager* BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;

class Record
{
public:
    void BSPathingLocation_SetLocation(const Record* other);

    uint32_t a;                     // 0x00
    uint32_t b;                     // 0x04
    uint32_t c;                     // 0x08
    char pad0c[0x20 - 0x0c];
    BSPathingCell* object;    // 0x20
    uint16_t id;                    // 0x28
};

void BSPathingLocation_SetupData_NiPoint3(Record* self, const Record* other, BSPathingCell** object);

void Record::BSPathingLocation_SetLocation(const Record* arLocation)
{
    BSPathingCell* spnewCell = 0;
    a = arLocation->a;
    b = arLocation->b;
    c = arLocation->c;
    id = 0xffff;
    bool ok = BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->FUN_Lookup(this, &object, &spnewCell);
    BSPathingCell* newObj = spnewCell;
    if (ok && newObj != object)
    {
        BSPathingCell* old = object;
        if (newObj)
            _InterlockedIncrement(&newObj->refCount);
        object = newObj;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
        BSPathingLocation_SetupData_NiPoint3(this, arLocation, &object);
    }
    BSPathingCell* p = spnewCell;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->DeleteThis(1);
}
}   // namespace ns_BSPathingLocation_SetLocation

// @f4 0x1424893c0  bspathfinding/BSPathingLocation.cpp:393
namespace ns_BSPathingLocation_SetTriangleIndex {
struct BSPathingLocation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pNavMesh;
    uint64_t pNavMeshes;
    uint64_t spCell;
    uint16_t usTriangle;
    void SetTriangleIndex(uint16_t value);
};

void BSPathingLocation::SetTriangleIndex(uint16_t aiTriIndex) {
    usTriangle = aiTriIndex;
}
}   // namespace ns_BSPathingLocation_SetTriangleIndex

// @f4 0x1424893d0  bspathfinding/BSPathingLocation.cpp:232
namespace ns_BSPathingLocation_SetLocationAndCell {
struct NiPoint3;
struct BSPathingLocation;
struct Object3;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct NiPoint3
{
    int x;
    int y;
    int z;
};

struct BSPathingLocation
{
    int Location_x;
    int Location_y;
    int Location_z;
    uint8_t padc[0x4];
    void* pNavMesh;
    void* pNavMeshes;
    Object5* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    void* SetLocationAndCell(const NiPoint3& apArg2, Object3* apArg3);
};

struct Object3
{
    BSPathingCell* m0;
};


struct Object5
{
    virtual void vf0(int, Object3*);
    int uiRefCount;
};

struct Object6
{
    virtual void vf0();
    virtual Object7* GetPotentialNavMeshInfoForLocation(void*);
};

struct Object7
{
    Object8* m0;
    uint8_t pad8[0x8];
    int m10;
};

struct Object8
{
    void* m0;
};

extern Object6* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

void* BSPathingLocation::SetLocationAndCell(const NiPoint3& arLocation, Object3* aspCell)
{
    Location_x = arLocation.x;
    Location_y = arLocation.y;
    (&Location_z)[0] = arLocation.z;
    uiFlags = 0;
    usTriangle = 0xffff;
    if (aspCell->m0 != (void*)spCell)
    {
        void* value3 = aspCell->m0;
        Object5* value4 = spCell;
        if (aspCell->m0 != 0)
        {
            void* value = aspCell->m0;
            void* value2 = spCell;
            _InterlockedIncrement((long*)&aspCell->m0->uiRefCount);
            value3 = value;
            value4 = (Object5*)value2;
        }
        spCell = (Object5*)value3;
        if (value4 != 0)
        {
            if (_InterlockedDecrement((long*)&value4->uiRefCount) == 0)
            {
                value4->vf0(1, aspCell);
            }
        }
    }
    Object7* result2 = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->GetPotentialNavMeshInfoForLocation(aspCell->m0);
    pNavMeshes = result2;
    if (result2 != 0 && result2->m10 == 1)
    {
        void* value7 = result2->m0;
        void* value8 = result2->m0->m0;
        uiFlags |= 1;
        pNavMeshes = 0;
        pNavMesh = value8;
        return value7;
    }
    uiFlags &= -2;
    pNavMesh = 0;
    return result2;
}
}   // namespace ns_BSPathingLocation_SetLocationAndCell

// @f4 0x142489760  bspathfinding/BSPathingLocation.cpp:447
uint64_t BSPathingLocation_GetBestNavMeshInfo(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value1 != 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x18);
        if (!(value2 == 0)) {
            const uint8_t value3 = *reinterpret_cast<const uint8_t*>(self + 0x2a);
            if (!((value3 & 1) == 0)) {
                const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
                const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4);
                return value5;
            }
            return static_cast<uint64_t>(0);
        }
        return static_cast<uint64_t>(0);
    }
    return value1;
}

// @f4 0x142489830  bspathfinding/BSPathingLocation.cpp:491
namespace ns_BSPathingLocation_GetNavMesh_BSTSmartPointer {
extern "C" void BSNavmeshInfo_GetNavMesh_BSTSmartPointer(void* self, void* ptr);

struct RefCounted {
    void* vtable;
    volatile long refCount;
    uint32_t pad0c;
};

class BSNavmeshInfo;
struct BSPathingLocation {
    uint8_t unk00[0x10];
    BSNavmeshInfo* pNavMesh;
};

extern "C" bool BSPathingLocation_GetNavMesh_BSTSmartPointer(const BSPathingLocation* self, RefCounted** arRetNavMesh)
{
    RefCounted* obj = *arRetNavMesh;
    if (obj != nullptr) {
        *arRetNavMesh = nullptr;
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            typedef void (*DeletingDtor)(RefCounted*, int);
            DeletingDtor dtor = *reinterpret_cast<DeletingDtor*>(obj->vtable);
            dtor(obj, 1);
        }
    }
    if (self->pNavMesh != nullptr) {
        BSNavmeshInfo_GetNavMesh_BSTSmartPointer(self->pNavMesh, arRetNavMesh);
    }
    return *arRetNavMesh != nullptr;
}
}   // namespace ns_BSPathingLocation_GetNavMesh_BSTSmartPointer

// @f4 0x142489890  bspathfinding/BSPathingLocation.cpp:506
namespace ns_BSPathingLocation_GetNavMeshAndTriangle {
extern "C" bool BSNavmeshInfo_GetNavMesh(void* self);

struct BSPathingLocation {
    uint8_t unk00[0x10];
    BSNavmeshInfo* pNavMesh;
    uint8_t unk18[0x10];
    uint16_t usTriangle;
};

extern "C" bool BSPathingLocation_GetNavMeshAndTriangle(const BSPathingLocation* self, uint64_t arpRetNavMesh, uint16_t* arRetTriangle)
{
    void* p = self->pNavMesh;
    if (p != nullptr && self->usTriangle != 0xFFFF) {
        if (BSNavmeshInfo_GetNavMesh(p)) {
            *arRetTriangle = self->usTriangle;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSPathingLocation_GetNavMeshAndTriangle

// @f4 0x1424898f0  bspathfinding/BSPathingLocation.cpp:525
namespace ns_BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer {
extern "C" bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(void* self);

class BSNavmeshInfo;
struct BSPathingLocation {
    uint8_t unk00[0x10];
    BSNavmeshInfo* pNavMesh;
    uint8_t unk18[0x10];
    uint16_t usTriangle;
};

extern "C" bool BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer(const BSPathingLocation* self, uint64_t arRetNavMesh, uint16_t* arRetTriangle)
{
    void* p = self->pNavMesh;
    if (p != nullptr && self->usTriangle != 0xFFFF) {
        if (BSNavmeshInfo_GetNavMesh_BSTSmartPointer(p)) {
            *arRetTriangle = self->usTriangle;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSPathingLocation_GetNavMeshAndTriangle_BSTSmartPointer

// @f4 0x142489990  bspathfinding/BSPathingLocation.cpp:560
namespace ns_BSPathingLocation_GetFastNavMeshTriLocation {
extern "C" bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(void* self, void** out);

struct BSPathingLocation {
    uint32_t Location_x;
    uint32_t Location_y;
    uint32_t Location_z;
    uint8_t unk0c[4];
    void* pNavMesh;
    uint8_t unk18[0x10];
    uint16_t usTriangle;
};

struct BSFastNavmeshTriLocation {
    void* pNavMesh;
    uint16_t usTriangle;
    uint8_t unk0a[6];
    uint32_t Location_x;
    uint32_t Location_y;
    uint32_t Location_z;
};

extern "C" bool BSPathingLocation_GetFastNavMeshTriLocation(const BSPathingLocation* self, BSFastNavmeshTriLocation& arRetLocation)
{
    void* rcx = self->pNavMesh;
    bool bl = false;
    if (rcx != nullptr && self->usTriangle != 0xffff) {
        void* result = nullptr;
        bool ok = BSNavmeshInfo_GetNavMesh_BSTSmartPointer(rcx, &result);
        rcx = result;
        if (ok) {
            arRetLocation.pNavMesh = rcx;
            arRetLocation.usTriangle = self->usTriangle;
            bl = true;
            arRetLocation.Location_x = self->Location_x;
            arRetLocation.Location_y = self->Location_y;
            arRetLocation.Location_z = self->Location_z;
        }
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx)->refCount) == 0) {
                delete reinterpret_cast<BSNavmesh*>(rcx);
            }
        }
    }
    return bl;
}
}   // namespace ns_BSPathingLocation_GetFastNavMeshTriLocation

// @f4 0x142489a30  bspathfinding/BSPathingLocation.cpp:579
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void* BSPathingLocation_GetNavMesh(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x40) : 0; }

// @f4 0x142489a50  bspathfinding/BSPathingLocation.cpp:1307
namespace ns_BSPathingLocation_GetCell {
struct BSPathingLocation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pNavMesh;
    uint64_t pNavMeshes;
    uint8_t unk20;
    void* GetCell();
};

void* BSPathingLocation::GetCell() {
    return &unk20;
}
}   // namespace ns_BSPathingLocation_GetCell

// @f4 0x142489a60  bspathfinding/BSPathingLocation.cpp:585
namespace ns_BSPathingLocation_HasNavMeshData {
struct BSPathingLocation;
struct BSNavmeshInfo;

struct BSPathingLocation
{
	char pad00[0x10];
	BSNavmeshInfo* pNavMesh;
	char pad18[0x10];
	unsigned short usTriangle;
    unsigned char HasNavMeshData();
};

struct BSNavmeshInfo
{
	char pad00[0x40];
	unsigned __int64 pNavMesh;
};

unsigned char BSPathingLocation::HasNavMeshData()
{
	BSNavmeshInfo* p102 = pNavMesh;
	if (p102)
	{
	if (p102->pNavMesh)
	{
	if (usTriangle != 0xffff)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_BSPathingLocation_HasNavMeshData

// @f4 0x142489a90  bspathfinding/BSPathingLocation.cpp:594
namespace ns_BSPathingLocation_ResolveNavMeshInfo {
class BSPathingLocation;
// The object the global at 0x1458ceb18 points to; only its member at +8 is used here.
struct Global
{
	void* m_00;  // 00
	void* m_toAddress;  // 08
};

extern Global* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

void BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(void* a_object, void** a_entry);

// Calls BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter with the member at +8 of the object the global points to.
void BSPathingLocation_ResolveNavMeshInfo(BSPathingLocation* a_object)
{
	BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(a_object, &BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->m_toAddress);
}
}   // namespace ns_BSPathingLocation_ResolveNavMeshInfo

// @f4 0x142489f70  bspathfinding/BSPathingLocation.cpp:809
void BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(void* self);

// src: reasoned - sets field +0x28 to 0xffff then tail-calls BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter
void BSPathingLocation_ForceResolveNavMeshInfo(void* self)
{
    *(unsigned short *)&((fields::BSPathingLocation *)self)->usTriangle = 0xffff;
    BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(self);
}

// @f4 0x142489f90  bspathfinding/BSPathingLocation.cpp:827
namespace ns_BSPathingLocation_ResolveToClosestNavmeshAndTriangle {
class BSPathingLocation;
// The object the global at 0x1458ceb18 points to; only its member at +8 is used here.
struct Global
{
	void* m_00;  // 00
	void* m_toAddress;  // 08
};

extern Global* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

void BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(void* a_object, void** a_entry);

// Calls BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter with the member at +8 of the object the global points to.
void BSPathingLocation_ResolveToClosestNavmeshAndTriangle(BSPathingLocation* a_object)
{
	BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(a_object, &BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->m_toAddress);
}
}   // namespace ns_BSPathingLocation_ResolveToClosestNavmeshAndTriangle

// @f4 0x14248a5b0  bspathfinding/BSPathingLocation.cpp:975
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathingLocation_ResolveNavMeshInfoOnly {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSNavmeshBounds {
public:
  struct NavMeshBoundsTriangle {
    unsigned short indices[3];
  };
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  NavMeshBoundsTriangle *pTriangles;
  NiPoint3 *pVertices;
  unsigned short uiNumTriangles, uiNumVertices;
  BSNavmeshBounds() throw();  /* Q14: nonthrowing bounds and array operations */
  ~BSNavmeshBounds() throw(); /* Q14: nonthrowing bounds and array operations */
  bool IsPointInBounds(const NiPoint3 &) const
      throw(); /* Q14: nonthrowing bounds and array operations */
};
class BSNavmeshInfo {
public:
  bool GetBounds(BSNavmeshBounds &) const throw(); /* Q14: nonthrowing bounds and array operations */
};
typedef const BSNavmeshInfo *Mesh;
class MeshArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
class ScrapMeshArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit ScrapMeshArray(unsigned reserve) throw() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    InitialReserve(allocator, reserve, sizeof(Mesh));
  }
  ~ScrapMeshArray() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  Mesh &operator[](unsigned i) { return static_cast<Mesh *>(data)[i]; }
  void Append(Mesh mesh) throw() {
    unsigned index;
    {
      BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
      index = AddUninitialized(allocator, capacity, sizeof(Mesh));
    }
    if (index != UINT32_MAX)
      new (&(*this)[index]) Mesh(mesh);
  }
  void RemoveAt(unsigned i) throw() {
    unsigned following = size - i - 1;
    unsigned count = following < 1 ? following : 1;
    MoveItems(data, i, size - count, count, sizeof(Mesh));
    --size;
  }
};
extern bool BSTArray_CopyTo_BSNavmeshInfo_BSPathingLocation(const MeshArray *,
                          ScrapMeshArray &) throw(); /* Q14: nonthrowing bounds and array operations */

class BSPathingLocation {
  NiPoint3 Location;
  Mesh pNavMesh;
  const MeshArray *pNavMeshes;
  BSPathingCell *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  void SetReachable(unsigned value) { uiFlags = (uiFlags & ~1u) | value; }
  bool AreAllMeshesReachable() const throw(); /* Q14: nonthrowing bounds and array operations */
public:
  bool ResolveNavMeshInfoOnly();
};

// src: PC_PDB_2019 0x14248a5b0
bool BSPathingLocation::ResolveNavMeshInfoOnly() {
  bool result = false;
  if ((uiFlags & 2u) <= 0 && (pNavMesh || pNavMeshes)) {
    if (pNavMesh) {
      result = true;
    } else {
      ScrapMeshArray allMeshes(pNavMeshes->size);
      BSTArray_CopyTo_BSNavmeshInfo_BSPathingLocation(pNavMeshes, allMeshes);
      for (unsigned i = 0; i < allMeshes.size; ++i) {
        Mesh mesh = allMeshes[i];
        BSNavmeshBounds bounds;
        if (mesh->GetBounds(bounds)) {
          if (bounds.IsPointInBounds(Location)) {
            if (allMeshes.data)
              allMeshes.size = 0;
            allMeshes.Append(mesh);
          } else {
            allMeshes.RemoveAt(i);
            --i;
          }
        }
      }
      if (allMeshes.size == 1) {
        pNavMesh = allMeshes[0];
        pNavMeshes = 0;
        SetReachable(true);
        result = true;
      } else {
        SetReachable(AreAllMeshesReachable());
        result = (uiFlags & 1) != 0;
      }
    }
  }
  return result;
}
}   // namespace ns_BSPathingLocation_ResolveNavMeshInfoOnly
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14248a7f0  bspathfinding/BSPathingLocation.cpp:1048
namespace ns_BSPathingLocation_ResolveNavMeshLocation {
class BSPathingLocation;
// The object the global at 0x1458ceb18 points to; only its member at +8 is used here.
struct Global
{
	void* m_00;  // 00
	void* m_toAddress;  // 08
};

extern Global* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

void BSPathingLocation_ResolveNavMeshLocation_FindTriangleForLocationFilter(void* a_object, void** a_entry);

// Calls BSPathingLocation_ResolveNavMeshLocation_FindTriangleForLocationFilter with the member at +8 of the object the global points to.
void BSPathingLocation_ResolveNavMeshLocation(BSPathingLocation* a_object)
{
	BSPathingLocation_ResolveNavMeshLocation_FindTriangleForLocationFilter(a_object, &BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->m_toAddress);
}
}   // namespace ns_BSPathingLocation_ResolveNavMeshLocation

// @f4 0x14248a890  bspathfinding/BSPathingLocation.cpp:404

// src: PDB 1.10.155 BSPathingLocation
struct BSPathingLocation {
    float Location[3];
    BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    BSPathingCell* pCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
    bool QValid();
};

// src: PDB 1.10.155 BSPathingLocation::QValid
bool BSPathingLocation::QValid()
{
    bool result = true;
    if ((uiFlags & 2u) <= 0u) {
        BSPathingCell* pCell = this->pCell;
        if (pCell == nullptr || !pCell->QValid())
            return false;
    }
    return result;
}

// @f4 0x14248aa70  bspathfinding/BSPathingLocation.cpp:818
// An object with a 16-bit value at +0x28.
struct ShortValue
{
	void* unk00;             // 00
	void* unk08;             // 08
	void* unk10;             // 10
	void* unk18;             // 18
	void* unk20;             // 20
	unsigned short m_value;  // 28

	void BSPathingLocation_ClearTriangleData();
};

// Sets the 16-bit value to all ones.
void ShortValue::BSPathingLocation_ClearTriangleData()
{
	m_value = 0xFFFF;
}

// @f4 0x14248aa80  bspathfinding/BSPathingLocation.cpp:1154
namespace ns_BSPathingLocation_PrintDebugText {
int FormatTextBuffer(char* dest, size_t capacity, const char* format, ...);
struct NavMeshInfoID { unsigned id; };
struct NavMeshInfoList : BSTArrayHeapAllocator, BSTArrayBase {
    NavMeshInfoID* operator[](unsigned index) const {
        return static_cast<NavMeshInfoID**>(data)[index];
    }
};
struct PathingLocation {
    float x, y, z;
    NavMeshInfoID* mesh;
    NavMeshInfoList* meshes;
    void* cell;
    unsigned short triangle;
};

// src: STRING "<Unknown Pathing Location>"
void FormatPathingLocation(const PathingLocation& location, char* apBuffer, int aiMaxSize)
{
    if (location.mesh) {
        char meshID[260];
        FormatTextBuffer(meshID, sizeof(meshID), "%08x", location.mesh->id);
        if (location.triangle != 0xffff)
            FormatTextBuffer(apBuffer, aiMaxSize, "%s, Tri %u, %.2f %.2f %.2f", meshID,
                             location.triangle, location.x, location.y, location.z);
        else
            FormatTextBuffer(apBuffer, aiMaxSize, "%s, %.2f %.2f %.2f", meshID,
                             location.x, location.y, location.z);
    } else if (location.meshes) {
        char list[260];
        FormatTextBuffer(list, sizeof(list), "[");
        unsigned count = location.meshes->size < 20 ? location.meshes->size : 20;
        for (unsigned i = 0; i < count; ++i) {
            char meshID[260];
            FormatTextBuffer(meshID, sizeof(meshID), "%08x", (*location.meshes)[i]->id);
            strcat_s(list, sizeof(list), meshID);
            if (i < location.meshes->size - 1)
                strcat_s(list, sizeof(list), ", ");
        }
        strcat_s(list, sizeof(list), "]");
        FormatTextBuffer(apBuffer, aiMaxSize, "%.2f %.2f %.2f %s",
                         location.x, location.y, location.z, list);
    } else if (location.cell) {
        char cellName[260];
        cellName[0] = '\0';
        FormatTextBuffer(apBuffer, aiMaxSize, "<Cell %s has no navmesh>", cellName);
    } else {
        FormatTextBuffer(apBuffer, aiMaxSize, "<Unknown Pathing Location>");
    }
}
}   // namespace ns_BSPathingLocation_PrintDebugText

// @f4 0x14248acf0  bspathfinding/BSPathingLocation.cpp:1201
namespace ns_BSPathingLocation_IsValidLocation {
// src: PC_PDB_2019 0x14248acf0




class BSPathingLocation;

class BSPathing {
public:
    struct CheckLineOfSightFilter;

    uint8_t pad00[0x08];
    FindTriangleForLocationFilter kDefaultFilter;

    bool CheckLineOfSight(BSPathingLocation& arStart, const NiPoint3& arEnd, BSPathingLocation* apHitLoc, CheckLineOfSightFilter* apFilter);
};

extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern uint32_t S4_BSPathingLocation;
extern __declspec(align(16)) NiPoint2 directionMultArray[8];
extern const __m128 xmm_3f3504f3bf3504f33f80000000000000;
extern const __m128 xmm_bf3504f33f3504f3bf80000000000000;
extern const __m128 xmm_bf3504f3bf3504f300000000bf800000;

class BSPathingLocation {
public:
    NiPoint3 Location;
    uint32_t pad0C;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;

    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& arFilter);
    bool IsValidLocation(float afRadius);
};

bool BSPathingLocation::IsValidLocation(float afRadius) {
    bool bValid = true;
    if (ResolveNavMeshInfo(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->kDefaultFilter) &&
        pNavMesh && pNavMesh->pNavMesh && usTriangle != 0xFFFF && afRadius > 0.0f) {
        if (!(S4_BSPathingLocation & 1)) {
            S4_BSPathingLocation |= 1;
            directionMultArray[1].x = 0.70710677f;
            directionMultArray[1].y = 0.70710677f;
            *reinterpret_cast<__m128*>(&directionMultArray[2]) = xmm_3f3504f3bf3504f33f80000000000000;
            *reinterpret_cast<__m128*>(&directionMultArray[4]) = xmm_bf3504f3bf3504f300000000bf800000;
            *reinterpret_cast<__m128*>(&directionMultArray[6]) = xmm_bf3504f33f3504f3bf80000000000000;
        }
        for (uint32_t i = 0; i < 8 && bValid; ++i) {
            NiPoint3 testLocation;
            testLocation.x = Location.x + afRadius * directionMultArray[i].x;
            testLocation.y = Location.y + afRadius * directionMultArray[i].y;
            testLocation.z = Location.z;
            bValid = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->CheckLineOfSight(*this, testLocation, 0, 0);
        }
    } else {
        bValid = false;
    }
    return bValid;
}
}   // namespace ns_BSPathingLocation_IsValidLocation

// @f4 0x14248ae60  bspathfinding/BSPathingLocation.cpp:1224
namespace ns_BSPathingLocation_GetNavMeshHeightOffset {
struct BSTSmartPointerIntrusiveRefCount {};
class BSNavmesh;
class BSNavmeshInfo;

class BSNavmesh {
public:
    virtual ~BSNavmesh() throw();
    long refs;
    bool ComputeTriangleZForLocation(unsigned short tri, const NiPoint3& loc, float& z) const throw();
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* p;
    BSTSmartPointer() throw() : p(0) {}
    ~BSTSmartPointer() throw() {}
    operator T*() const throw() { return p; }
    T* operator->() const throw() { return p; }
    BSTSmartPointer& operator=(T* v) throw() {
        T* old = p;
        p = v;
        if (old) {
            if (_InterlockedDecrement((long*)&old->refs) == 0) {
                void** vt = *(void***)old;
                ((void (__fastcall *)(T*, int))vt[0])(old, 1);
            }
        }
        return *this;
    }
};

typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> SmartPtr;
class BSNavmeshInfo { public: char pad[0x40]; void* x; bool GetNavMesh(SmartPtr& out) const throw(); };
extern unsigned char* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern float real_7f7fffff;
class BSPathingLocation {
public:
    NiPoint3 Location; int pad; const BSNavmeshInfo* pNavMesh; const void* pNavMeshes; void* spCell; unsigned short usTriangle;
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter& filter) throw();
    float GetNavMeshHeightOffset() throw();
};

float BSPathingLocation::GetNavMeshHeightOffset() {
    float fresult = real_7f7fffff;
    SmartPtr spnavmesh; spnavmesh.p = 0;
    if (ResolveNavMeshInfo(*(FindTriangleForLocationFilter*)(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS + 8)) && pNavMesh && pNavMesh->x && usTriangle != 0xffff) {
        if (spnavmesh) spnavmesh = (BSNavmesh*)0;
        if (pNavMesh) pNavMesh->GetNavMesh(spnavmesh);
        if (spnavmesh.p && spnavmesh.p->ComputeTriangleZForLocation(usTriangle, Location, fresult))
            fresult = Location.z - fresult;
    }
    __m128 resultVec = _mm_load_ss(&fresult);
    if (spnavmesh.p) {
        BSNavmesh* old = spnavmesh.p;
        if (_InterlockedDecrement((long*)&old->refs) == 0) {
            void** vt = *(void***)old;
            ((void (__fastcall *)(BSNavmesh*, int))vt[0])(old, 1);
        }
    }
    return _mm_cvtss_f32(resultVec);
}
}   // namespace ns_BSPathingLocation_GetNavMeshHeightOffset

// @f4 0x14248af80  bspathfinding/BSPathingLocation.cpp:1239
namespace ns_BSPathingLocation_IsCloseTo {
class BSPathingCellManager {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t IsCloseTo(uint64_t, uint64_t, uint64_t, uint64_t, float) = 0;
};

extern uint64_t BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;

uint64_t BSPathingLocation_IsCloseTo(uint64_t self, uint64_t aOtherLoc, float afTolerance)
{
    const uint64_t value1 = BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;
    const uint64_t callResult1 = reinterpret_cast<BSPathingCellManager*>(value1)->IsCloseTo(self, self + 0x20, aOtherLoc, aOtherLoc + 0x20, afTolerance);
    return callResult1;
}
}   // namespace ns_BSPathingLocation_IsCloseTo

// @f4 0x14248afc0  bspathfinding/BSPathingLocation.cpp:1248
namespace ns_BSPathingLocation_IsWaterLocation {
// The filter a triangle search passes through.  src: RTTI
class FindTriangleForLocationFilter {
public:
    virtual bool Accept(const void* triangle);
};

// Accepts triangles within a height range.  src: RTTI
class FindTriangleForLocationFilterCheckDeltaZ : public FindTriangleForLocationFilter {
public:
    FindTriangleForLocationFilterCheckDeltaZ() : maxDeltaUp(3.402823466e+38F), maxDeltaDown(3.402823466e+38F) {}
    virtual bool Accept(const void* triangle);

    float maxDeltaUp;
    float maxDeltaDown;
};

class NavMesh;

// A location on the navmesh: the mesh it is on and the triangle index.
struct BSPathingLocation {
    uint8_t unk00[0x10];
    NavMeshInfo* pNavMesh;
    uint8_t unk18[0x10];
    uint16_t usTriangle;
    bool IsWaterLocation(bool search);
};

bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(BSPathingLocation* location, FindTriangleForLocationFilter* filter);
void BSNavmeshInfo_GetNavMesh(NavMeshInfo* info, NavMesh** mesh);
bool BSNavmesh_IsWaterTriangle(NavMesh* mesh, uint16_t triangle);

inline bool HasTriangle(const BSPathingLocation* location) {
    return location->pNavMesh && location->usTriangle != 0xffff;
}

// True when the location's triangle is valid, looking it up first when search is set.
bool BSPathingLocation::IsWaterLocation(bool aResolveIfNoTriangleInfo) {
    if (!HasTriangle(this)) {
        if (!aResolveIfNoTriangleInfo) {
            return false;
        }
        FindTriangleForLocationFilterCheckDeltaZ zFilter;
        if (!BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(this, &zFilter) || !HasTriangle(this)) {
            return false;
        }
    }
    NavMesh* pnav;
    BSNavmeshInfo_GetNavMesh(pNavMesh, &pnav);
    if (pnav && BSNavmesh_IsWaterTriangle(pnav, usTriangle)) {
        return true;
    }
    return false;
}
}   // namespace ns_BSPathingLocation_IsWaterLocation

// @f4 0x14248b070  bspathfinding/BSPathingLocation.cpp:1277
namespace ns_BSPathingLocation_IsTraversable {
struct Entry
{
    char pad[0x14];
    uint8_t value;      // 0x14
    char pad15[3];
};

struct Table
{
    char pad[0x28];
    Entry* entries;   // 0x28 (stride 0x18)
    char pad30[8];
    uint32_t count;             // 0x38
    Entry* Get(uint16_t i) { if (i >= count) return 0; return &entries[i]; }
};

class BSNavmeshInfo;
struct BSPathingLocation
{
    char pad00[0x10];
    BSNavmeshInfo* pNavMesh;               // 0x10
    char pad18[0x10];
    uint16_t usTriangle;             // 0x28

    Entry* GetEntry();
    bool BSPathingLocation_IsTraversable(uint8_t flag);
};

struct Global
{
    char pad[8];
};

extern Global* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(BSPathingLocation* self, void* arg);
bool BSNavmeshInfo_GetNavMesh(void* source, Table** out);
bool TraversalFlagsAreCompatible_uchar(uint8_t flag, uint8_t value);

inline Entry* BSPathingLocation::GetEntry()
{
    Table* table;
    if (!BSNavmeshInfo_GetNavMesh(pNavMesh, &table))
        return 0;
    return table->Get(usTriangle);
}

bool BSPathingLocation::BSPathingLocation_IsTraversable(uint8_t aActorTraversalFlagsC)
{
    if (!pNavMesh || usTriangle == 0xffff)
    {
        if (!BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(this, BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS + 1))
            return false;
        if (!pNavMesh || usTriangle == 0xffff)
            return false;
    }
    Entry* entry = GetEntry();
    if (!entry)
        return false;
    return TraversalFlagsAreCompatible_uchar(aActorTraversalFlagsC, entry->value);
}
}   // namespace ns_BSPathingLocation_IsTraversable

// @f4 0x14248b130  bspathfinding/BSPathingLocation.cpp:1315
namespace ns_BSPathingLocation_Read {
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& value);
    virtual bool ReadDouble(double& value);
    virtual bool ReadInt64(__int64& value);
    virtual bool ReadUInt(unsigned int& value);
    virtual bool ReadInt(int& value);
    virtual bool ReadUShort(unsigned short& value);
    virtual bool ReadShort(short& value);
    virtual bool ReadByte(unsigned char& value);
    virtual bool ReadChar(char& value);
    virtual bool ReadBool(bool& value);
    virtual bool DoReadNumericID(unsigned int& value, bool& resolved);
    virtual bool ReadNumericID(unsigned int& value);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<T*>(this->data)[index]; }
};

class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* object)
    {
        if (object->DecRef() == 0)
            delete object;
    }
};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* get() const { return pointer; }
    T* operator->() const { return pointer; }
    void reset()
    {
        T* old = pointer;
        if (old) {
            pointer = 0;
            Policy::Release(old);
        }
    }

private:
    T* pointer;
};

struct PathingCellHandle;

class BSPathingCell {
public:
    virtual ~BSPathingCell();
    virtual unsigned int GetType() const = 0;
    virtual void Write(BSPathingStreamWrite& stream) const = 0;
    virtual void Read(BSPathingStreamRead& stream) = 0;
    virtual void ResolveFormIDs(BSPathingStreamRead& stream) = 0;
    virtual bool operator==(const PathingCellHandle& other) const = 0;
    virtual void GetSpace(BSTSmartPointer<BSPathingSpace>& space) const = 0;
    virtual bhkWorld* GetHavokWorld() const = 0;
    virtual bool IsValid() const = 0;

    unsigned int DecRef() { return _InterlockedDecrement(&refCount); }
    long refCount;
};

template <class T, class Policy, unsigned int MaxTypes> class BSTPathingFactoryManager {
public:
    static bool Read(BSPathingStreamRead& stream, BSTSmartPointer<T, Policy>& value);
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int formID);
    virtual BSNavmeshInfo* GetNavMeshInfo(unsigned int formID);
};

class BSPathing {
public:
    virtual ~BSPathing();
    virtual const BSTArray<BSNavmeshInfo*>* FindNavMeshInfoForCell(const BSPathingCell* cell);
};

extern "C" BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
extern "C" BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

class BSPathingLocation {
public:
    void Read(BSPathingStreamRead& stream);

private:
    NiPoint3 position;
    const BSNavmeshInfo* navmeshInfo;
    const BSTArray<BSNavmeshInfo*>* navmeshInfos;
    BSTSmartPointer<BSPathingCell> cell;
    uint16_t triangleIndex;
    uint8_t flags;
    uint8_t userData;
};

// src: PC_PDB_2019 0x14248b130
void BSPathingLocation::Read(BSPathingStreamRead& aStream)
{
    aStream.ReadFloat(position.x);
    aStream.ReadFloat(position.y);
    aStream.ReadFloat(position.z);
    BSTPathingFactoryManager<BSPathingCell, BSTSmartPointerIntrusiveRefCount, 64>::Read(aStream, cell);
    if (cell.get() && !cell->IsValid())
        cell.reset();

    unsigned int formID = 0;
    aStream.ReadNumericID(formID);
    if (formID)
        navmeshInfo = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavMeshInfo(formID);
    else
        navmeshInfo = 0;
    aStream.ReadUShort(triangleIndex);
    aStream.ReadByte(flags);
    aStream.ReadByte(userData);

    if (navmeshInfo) {
        navmeshInfos = 0;
    } else if (cell.get()) {
        navmeshInfos = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->FindNavMeshInfoForCell(cell.get());
        if (navmeshInfos && navmeshInfos->size == 1) {
            navmeshInfo = (*navmeshInfos)[0];
            navmeshInfos = 0;
        } else {
            triangleIndex = 0xffff;
        }
    }
}
}   // namespace ns_BSPathingLocation_Read

// @f4 0x14248b260  bspathfinding/BSPathingLocation.cpp:1357
namespace ns_BSPathingLocation_Write {
class BSNavmeshInfo;
class BSPathingCell;
struct BSPathingLocation {
    float Location_x;
    float Location_y;
    float Location_z;
    uint8_t unk0c[4];
    BSNavmeshInfo* pNavMesh;
    uint8_t unk18[8];
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

extern "C" void BSPathingLocation_Write(const BSPathingLocation* self, void* aStream)
{
    void** vtbl = *reinterpret_cast<void***>(aStream);
    reinterpret_cast<void(*)(void*, float)>(vtbl[1])(aStream, self->Location_x);
    vtbl = *reinterpret_cast<void***>(aStream);
    reinterpret_cast<void(*)(void*, float)>(vtbl[1])(aStream, self->Location_y);
    vtbl = *reinterpret_cast<void***>(aStream);
    reinterpret_cast<void(*)(void*, float)>(vtbl[1])(aStream, self->Location_z);

    void* p = self->spCell;
    if (p != nullptr) {
        void** pvtbl = *reinterpret_cast<void***>(p);
        uint32_t n = reinterpret_cast<uint32_t(*)(void*)>(pvtbl[1])(p);
        void** wvtbl = *reinterpret_cast<void***>(aStream);
        reinterpret_cast<void(*)(void*, uint32_t)>(wvtbl[4])(aStream, n);
        void* p2 = self->spCell;
        void** pvtbl2 = *reinterpret_cast<void***>(p2);
        reinterpret_cast<void(*)(void*, void*)>(pvtbl2[2])(p2, aStream);
    } else {
        void** wvtbl = *reinterpret_cast<void***>(aStream);
        reinterpret_cast<void(*)(void*, uint32_t)>(wvtbl[4])(aStream, 0);
    }

    void* q = self->pNavMesh;
    uint32_t v = 0;
    if (q != nullptr) {
        v = *reinterpret_cast<uint32_t*>(q);
    }
    void** wvtbl = *reinterpret_cast<void***>(aStream);
    reinterpret_cast<void(*)(void*, uint32_t)>(wvtbl[0xb])(aStream, v);

    wvtbl = *reinterpret_cast<void***>(aStream);
    reinterpret_cast<void(*)(void*, uint16_t)>(wvtbl[6])(aStream, self->usTriangle);

    wvtbl = *reinterpret_cast<void***>(aStream);
    reinterpret_cast<void(*)(void*, uint8_t)>(wvtbl[8])(aStream, self->uiFlags);

    wvtbl = *reinterpret_cast<void***>(aStream);
    reinterpret_cast<void(*)(void*, uint8_t)>(wvtbl[8])(aStream, self->uiClientData);
}
}   // namespace ns_BSPathingLocation_Write

// @f4 0x14248b320  bspathfinding/BSPathingLocation.cpp:256
namespace ns_BSPathingLocation_SetupData_NiPoint3 {
struct BSPathingLocation {
    uint32_t Location_x;
    uint32_t Location_y;
    uint32_t Location_z;
    uint8_t unk0c[4];
    void* pNavMesh;
    void* pNavMeshes;
    void* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
};

extern "C" void BSPathingLocation_SetupData_NiPoint3(BSPathingLocation* self, const uint32_t* arLocation, void** aspCell)
{
    self->Location_x = arLocation[0];
    self->Location_y = arLocation[1];
    self->Location_z = arLocation[2];
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->uiFlags = 0;

    void* rax = *aspCell;
    void* rcx = self->spCell;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        self->spCell = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx)->refCount) == 0) {
                delete reinterpret_cast<BSPathingCell*>(rcx);
            }
        }
    }

    if (self->pNavMesh != nullptr) {
        self->uiFlags |= 1;
        self->pNavMeshes = nullptr;
        self->usTriangle = 0xffff;
        return;
    }

    void* rax2 = self->pNavMeshes;
    if (rax2 != nullptr && *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax2) + 0x10) == 1) {
        self->uiFlags |= 1;
        void** p = *reinterpret_cast<void***>(rax2);
        void* rcx2 = p[0];
        self->pNavMeshes = nullptr;
        self->pNavMesh = rcx2;
        self->usTriangle = 0xffff;
        return;
    }

    self->uiFlags &= 0xfe;
    self->pNavMesh = nullptr;
    self->usTriangle = 0xffff;
}
}   // namespace ns_BSPathingLocation_SetupData_NiPoint3

// @f4 0x14248b9a0  bscore/BSTArray.inl:166
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

class Unknown_ScrapArray;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_SetSize(Unknown_ScrapArray* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown_ScrapArray {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    void Push(void* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// A BSTArray of pointers on the heap allocator.
class Unknown_Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown_Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown_Iterator<void*>(first);
    }
    Unknown_Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown_Iterator<void*>(last);
    }

    bool CopyTo(Unknown_ScrapArray& other) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown_Array::CopyTo(Unknown_ScrapArray& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_SetSize(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &other.allocator;
        if (!BSTArrayBase_SetAllocSize(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}

// @f4 0x14248bb30  bscore/BSTScatterTable.h:342
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSPathingCell(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}

// @f4 0x14248bba0  bspathfinding/bspathingstream.h:122
namespace ns_BSPathingStreamRead_Read_BSNavmeshInfo_BSPathingLocation {
class BSNavmeshInfoMap
{
public:
    virtual void r0();
    virtual void r1();
    virtual void* Lookup(uint32_t id);      // 0x10
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

class BSPathingStreamRead
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual bool GetId(uint32_t* id);       // 0x60

    bool BSPathingStreamRead_Read_BSNavmeshInfo_BSPathingLocation(void** out);
};

bool BSPathingStreamRead::BSPathingStreamRead_Read_BSNavmeshInfo_BSPathingLocation(void** arRetVal)
{
    uint32_t id = 0;
    bool result = GetId(&id);
    if (id != 0)
        *arRetVal = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->Lookup(id);
    else
        *arRetVal = 0;
    return result;
}
}   // namespace ns_BSPathingStreamRead_Read_BSNavmeshInfo_BSPathingLocation

// @f4 0x14248bc80  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_operator_assign_BSPathingLocation(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_BSPathingLocation(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}

// @f4 0x14248bd10  bssystem/bstcreatefactory.h:79
class BSFixedString;
class FactoryManager;

FactoryManager* BSTSingletonImplicit_QInstance_BSPathingCell();
FactoryCreator* BSTFactoryManager_GetFactory_BSPathingCell(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_BSPathingCell(BSTSingletonImplicit_QInstance_BSPathingCell(), name);
    if (creator)
        result = creator->Create();
    return result;
}

// @f4 0x14248bd70  bscore/BSTScatterTable.h:301
struct HashSetEntry {
    uint32_t key;
    uint64_t value;
    HashSetEntry* next;
};

struct HashSetHeader {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08;
    HashSetEntry* sentinel;
};

// src: reasoned name (BSTScatterTable-style lookup of a 32-bit key in its hash bucket chain)
HashSetEntry* FindHashEntry(HashSetHeader* table, HashSetEntry* entries, uint32_t hash, const uint32_t* key)
{
    HashSetEntry* result = 0;
    if (entries) {
        HashSetEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// @f4 0x14248bdd0  bscore/BSTScatterTable.h:1133
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_BSPathingCell(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}

// @f4 0x14248be70  bssystem/bstfactory.h:124
namespace ns_BSTFactoryManager_GetFactory_BSPathingCell {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry { uint32_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint32_t& arName)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(arName);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_BSPathingCell

// @f4 0x14248bf50  bscore/BSTArray.inl:1478
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}

void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_MoveItems(BSTArrayBase* self, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* param_rax = (void*)self;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);

    uint32_t stack_28 = 8;
    uint32_t stack_20 = aiCount;
    uint32_t arg_r8 = aiSrcIndex;
    uint32_t arg_rdx = aiDestIndex;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)self + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}

// @f4 0x14248bfb0  bspathfinding/bstpathingfactory.h:42
namespace ns_BSTPathingFactoryManager_Read_BSPathingCell {
struct BSPathingCell {
    void (**vtbl)(void);
    volatile long refCount;

    __forceinline void Read(BSStream* stream) {
        ((void (*)(BSPathingCell*, BSStream*))vtbl[3])(this, stream);
    }
    __forceinline void Delete() {
        ((void (*)(BSPathingCell*, int32_t))vtbl[0])(this, 1);
    }
};

struct Creator {
    void (**vtbl)(void);
    __forceinline BSPathingCell* Create() {
        return ((BSPathingCell* (*)(Creator*))vtbl[1])(this);
    }
};

struct FactoryEntry {
    uint32_t key;
    uint32_t unk04;
    Creator* creator;
    FactoryEntry* next;
};

struct FactoryManager {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint8_t unk10[0x08];
    FactoryEntry* sentinel;
    uint8_t unk20[0x600];
    FactoryEntry* entries;

    __forceinline FactoryEntry* Find(uint32_t key, uint32_t hash) {
        FactoryEntry* found = 0;
        if (entries != 0) {
            FactoryEntry* e = &entries[hash & (capacity - 1)];
            if (e != 0 && e->next != 0) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e != 0 && e != sentinel);
            }
        }
        return found;
    }
};

struct SmartPtr {
    BSPathingCell* ptr;

    __forceinline void Assign(BSPathingCell* p) {
        BSPathingCell* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->Delete();
                }
            }
        }
    }

    __forceinline void Clear() {
        if (ptr != 0) {
            BSPathingCell* old = ptr;
            ptr = 0;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                old->Delete();
            }
        }
    }
};

extern "C" {
FactoryManager& BSTSingletonImplicit_QInstance_BSPathingCell();
void BSCRC32_GenerateCRC_2(uint32_t& outCrc, uint32_t val, uint32_t seed);
}

// src: PC_PDB_2019 0x14248bfb0
bool LocalRead(BSStream* stream, SmartPtr& aspRetObject) {
    uint32_t typeId;
    stream->ReadU32(typeId);
    if (typeId != 0) {
        BSPathingCell* created = 0;
        FactoryManager& mgr = BSTSingletonImplicit_QInstance_BSPathingCell();
        uint32_t crc;
        BSCRC32_GenerateCRC_2(crc, typeId, 0);
        FactoryEntry* e = mgr.Find(typeId, crc);
        if (e != 0 && e->creator != 0) {
            created = e->creator->Create();
        }
        aspRetObject.Assign(created);
        aspRetObject.ptr->Read(stream);
    } else {
        aspRetObject.Clear();
    }
    return true;
}
}   // namespace ns_BSTPathingFactoryManager_Read_BSPathingCell

// @f4 0x14248c0d0  bspathfinding/bspathingstreamhelper.h:111
namespace ns_BSPathingStream_Trait_BSNavmeshInfo_Read_BSPathingLocation {
struct BSPathingStreamRead
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual uint8_t unknown060(uint32_t* outValue);
};

struct BSNavmeshInfoMap
{
    virtual void unknown000();
    virtual void GetNavMeshInfoFixID();
    virtual void* GetNavmeshInfo(uint32_t value);
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

uint8_t BSPathingStream_Trait_BSNavmeshInfo_Read_BSPathingLocation(BSPathingStreamRead* object, void** arpVal)
{
    uint32_t value = 0;
    uint8_t success = object->unknown060(&value);
    if (value != 0)
    {
        *arpVal = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavmeshInfo(value);
    }
    else
    {
        *arpVal = NULL;
    }
    return success;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshInfo_Read_BSPathingLocation

// @f4 0x14248c140  bscore/BSTArray.inl:1146
void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_RemoveFast(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}

// @f4 0x14248c1f0  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_SetSize {
struct BSNavmeshInfo;  // BSNavmeshInfo
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSNavmeshInfo*, BSScrapArrayAllocator>
struct BSNavmeshInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSNavmeshInfoPtrArrayScrap::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, aiNewSize, sizeof(BSNavmeshInfo*));
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSNavmeshInfo*));
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_SetSize

// @f4 0x14248c280  bspathfinding/bstpathingfactory.h:67
struct Connection;

struct ConnectionSource {
    virtual void Release();
    virtual uint32_t GetFlags();
    virtual void Attach(Connection*);
};

struct Connection {
    virtual void Release();
    virtual void Enable();
    virtual void Disable();
    virtual uint32_t GetFlags();
    virtual void SetFlags(uint32_t);

    bool BSTPathingFactoryManager_Write_BSPathingCell(ConnectionSource* const& source);
};

bool Connection::BSTPathingFactoryManager_Write_BSPathingCell(ConnectionSource* const& source)
{
    if (source) {
        const uint32_t flags = source->GetFlags();
        SetFlags(flags);
        source->Attach(this);
    } else {
        SetFlags(0);
    }
    return true;
}
