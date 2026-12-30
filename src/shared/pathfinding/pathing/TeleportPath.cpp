// Functions of shared/pathfinding/pathing/TeleportPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <atomic>
#include <stdint.h>
#include <string.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <cstdint>
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "TESObjectREFR.h"
#include "types/TESObjectCELL.h"
#include "types/ParentSpaceNode.h"

// @f4 0x14077ff40  shared/pathfinding/pathing/TeleportPath.cpp:18
namespace ns_TeleportPath_ctor {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The doors and points of a path that teleports.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class TeleportPath {
public:
    TeleportPath();

    BSTArray doors;
    BSTArray points;
    uint8_t unknown30[0x18];
    bool valid;
};

// src: modding community (Buffout 4 PDB)
TeleportPath::TeleportPath() : valid(false)
{
}
}   // namespace ns_TeleportPath_ctor

// @f4 0x14077ff90  shared/pathfinding/pathing/TeleportPath.cpp:30
namespace ns_TeleportPath_ctor_2 {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArray_CopyTo_ParentSpaceNode(void* self, void* src);
extern "C" void BSTArray_CopyTo_TeleportLink(void* self, void* src);

struct TeleportPath {
    uint8_t unk00[0x10];
    uint8_t unk10[8];
    uint8_t unk18[0x10];
    uint8_t unk28[8];
    uint32_t Start_x;
    uint32_t Start_y;
    uint32_t Start_z;
    uint32_t End_x;
    uint32_t End_y;
    uint32_t End_z;
    uint8_t bWorldMapOnly;
};

extern "C" TeleportPath* TeleportPath_ctor_2(TeleportPath* self, TeleportPath* aPath)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->unk10);
    BSTArrayHeapAllocator_ctor(&self->unk18);
    BSTArrayBase_ctor(&self->unk28);
    BSTArray_CopyTo_ParentSpaceNode(aPath, self);
    BSTArray_CopyTo_TeleportLink(&aPath->unk18, &self->unk18);
    self->Start_x = aPath->Start_x;
    self->Start_y = aPath->Start_y;
    self->Start_z = aPath->Start_z;
    self->End_x = aPath->End_x;
    self->End_y = aPath->End_y;
    self->End_z = aPath->End_z;
    self->bWorldMapOnly = aPath->bWorldMapOnly;
    return self;
}
}   // namespace ns_TeleportPath_ctor_2

// @f4 0x140780030  shared/pathfinding/pathing/TeleportPath.cpp:24
namespace ns_TeleportPath_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A BSTArray whose element type needs no destruction.
struct TeleportPath_dtor_Array {
    ~TeleportPath_dtor_Array()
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

// Two BSTArrays side by side.
struct TeleportPath {
    TeleportPath_dtor_Array Spaces;
    TeleportPath_dtor_Array Doors;
};

void TeleportPath_dtor(TeleportPath* pair)
{
    pair->Doors.~TeleportPath_dtor_Array();
    pair->Spaces.~TeleportPath_dtor_Array();
}
}   // namespace ns_TeleportPath_dtor

// @f4 0x1407800a0  shared/pathfinding/pathing/TeleportPath.cpp:41
struct Part
{
    void BSTArray_CopyTo_TeleportLink(Part* target) const; // copies into the target

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Record
{
    void              BSTArray_CopyTo_ParentSpaceNode(Record* target) const; // copies the first part into the target
    Record* TeleportPath_operator_assign(const Record* source);

    uint64_t       unk00;
    uint64_t       unk08;
    uint64_t       unk10;
    Part part;      // 0x18
    uint32_t       values[6]; // 0x30
    uint8_t        flag;      // 0x48
};

// Copies the source record into this one.
Record* Record::TeleportPath_operator_assign(const Record* source)
{
    source->BSTArray_CopyTo_ParentSpaceNode(this);
    source->part.BSTArray_CopyTo_TeleportLink(&part);
    values[0] = source->values[0];
    values[1] = source->values[1];
    values[2] = source->values[2];
    values[3] = source->values[3];
    values[4] = source->values[4];
    values[5] = source->values[5];
    flag = source->flag;
    return this;
}

// @f4 0x140780110  shared/pathfinding/pathing/TeleportPath.cpp:53
// A BSTArray: allocator then base.
struct Array
{
    void Free() { if (allocator.data) { allocator.Deallocate(); base.size = 0; } }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

struct Object
{
    void TeleportPath_Clear(); // clear

    Array first;  // 0x00
    Array second; // 0x18
    uint8_t         unk30[0x18];
    bool            unk48;  // 0x48
};

void Object::TeleportPath_Clear()
{
    first.Free();
    second.Free();
    unk48 = false;
}

// @f4 0x140780300  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TeleportPath_lambda_c140cca9_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TeleportPath_lambda_c140cca9_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TeleportPath_lambda_c140cca9_operator_call

// @f4 0x140780380  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TeleportPath_lambda_41ef18d4_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TeleportPath_lambda_41ef18d4_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TeleportPath_lambda_41ef18d4_operator_call

// @f4 0x140780410  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TeleportPath_lambda_ad5c88d4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TeleportPath_lambda_ad5c88d4_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TeleportPath_lambda_ad5c88d4_operator_call

// @f4 0x140780460  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TeleportPath_lambda_ad5c88d4_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x1407804e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TeleportPath_lambda_878b6190_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TeleportPath_lambda_878b6190_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TeleportPath_lambda_878b6190_operator_call

// @f4 0x140780500  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TeleportPath_lambda_878b6190_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TeleportPath_lambda_878b6190_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TeleportPath_lambda_878b6190_helper_func_cdecl

// @f4 0x140780530  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_ParentSpaceNode {
class TESWorldSpace;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class ParentSpaceNodeArray
{
public:
    uint32_t Add(const ParentSpaceNode& arItem);
    bool SetSize(uint32_t auiSize);
};

template <>
inline uint32_t BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::Add(const ParentSpaceNode& arItem)
{
    return reinterpret_cast<ParentSpaceNodeArray*>(this)->Add(arItem);
}

template <>
inline bool BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::SetSize(uint32_t auiSize)
{
    return reinterpret_cast<ParentSpaceNodeArray*>(this)->SetSize(auiSize);
}

// src: PC_PDB_2019 0x140780530
template <>
template <>
bool BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>::CopyTo<ParentSpaceNode, BSTArrayHeapAllocator>(BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(ParentSpaceNode)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_ParentSpaceNode

// @f4 0x140780690  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_TeleportLink {

// The game's NiPoint3 has its own copy assignment; the shared header leaves it out, so it is written here.
inline void AssignPoint(NiPoint3& arDest, const NiPoint3& arSource)
{
    arDest.x = arSource.x;
    arDest.y = arSource.y;
    arDest.z = arSource.z;
}

struct TeleportLink
{
    TeleportLink& operator=(const TeleportLink& arRhs)
    {
        pDoor = arRhs.pDoor;
        AssignPoint(DoorTeleportLocation, arRhs.DoorTeleportLocation);
        return *this;
    }

    TESObjectREFR* pDoor;
    NiPoint3 DoorTeleportLocation;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apEntry) : pEntry(apEntry) {}

        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }

        const T* pEntry;
    };

    const_iterator begin() const
    {
        const T* first = 0;
        if (size)
            first = static_cast<const T*>(this->data);
        return const_iterator(first);
    }

    const_iterator end() const
    {
        const T* last;
        if (!size)
            last = 0;
        else
            last = static_cast<const T*>(this->data) + size;
        return const_iterator(last);
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x140780690
template <>
template <>
bool BSTArray<TeleportLink, BSTArrayHeapAllocator>::CopyTo<TeleportLink, BSTArrayHeapAllocator>(BSTArray<TeleportLink, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (const TeleportLink& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size
            || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(TeleportLink)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const TeleportLink& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_TeleportLink

// @f4 0x140780800  bscore/BSTArray.inl:43
namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_ctor

// @f4 0x140780820  bscore/BSTArray.inl:43
namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TeleportLink_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_ctor

// @f4 0x140780860  bscore/BSTArray.inl:155
namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_dtor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArrayCount
{
    uint32_t count;
};

struct HeapArray
{
    ArrayStorage storage;
    ArrayCount elements;
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(ArrayCount* elements);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

void BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_dtor(HeapArray* array)
{
    if (array->storage.entries)
    {
        BSTArrayHeapAllocator_Deallocate(&array->storage);
        array->elements.count = 0;
    }
    BSTArrayBase_dtor(&array->elements);
    return BSTArrayHeapAllocator_dtor(&array->storage);
}
}   // namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_dtor

// @f4 0x1407808a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_dtor {
struct TeleportLink;  // TeleportLink
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TeleportLink, BSTArrayHeapAllocator>
struct TeleportLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TeleportLink_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TeleportLinkArray::BSTArray_TeleportLink_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_dtor

// @f4 0x1407809c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_SetSize {
struct ParentSpaceNode;  // ParentSpaceNode
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<ParentSpaceNode, BSTArrayHeapAllocator>
struct ParentSpaceNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool ParentSpaceNodeArray::SetSize(uint32_t aiNewSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 24  /* sizeof(ParentSpaceNode) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 24  /* sizeof(ParentSpaceNode) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_ParentSpaceNode_BSTArrayHeapAllocator_SetSize

// @f4 0x140780a50  bscore/BSTArray.inl:380
namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_SetSize {
struct TeleportLink;  // TeleportLink
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<TeleportLink, BSTArrayHeapAllocator>
struct TeleportLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool TeleportLinkArray::SetSize(uint32_t aiNewSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 24  /* sizeof(TeleportLink) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 24  /* sizeof(TeleportLink) */);
        }
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_TeleportLink_BSTArrayHeapAllocator_SetSize

// @f4 0x142a65ba0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportPath {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportPath();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportPath()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportPath);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportPath

// @f4 0x142a65bb0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportPath();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportPath()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportPath);
}

// @f4 0x142a65bc0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TeleportPath[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TeleportPath()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TeleportPath, 0);
}

// @f4 0x142bbe320
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportPath {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportPath()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TeleportPath

// @f4 0x142bbe330
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportPath {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportPath()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TeleportPath
