// Functions of shared/pathfinding/navmesh/NavMeshArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include "BSReadWriteLock.h"
#include "enums/BSContainer.h"

// @f4 0x14074b4e0  shared/pathfinding/navmesh/NavMeshArray.cpp:96
namespace ns_NavMeshArray_GetNonDeletedNavMeshCount {
struct BSReadWriteLock
{
    uint32_t owningThread;
    uint32_t lockCount;

    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

struct TrackedEntry
{
    void* vtable;
    void* unk08;
    uint32_t flags;

    bool IsInactive() const { return (flags >> 5) & 1; }
};

struct NavMeshArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TrackedEntry* GetAt(uint32_t i) const { return static_cast<TrackedEntry**>(data)[i]; }
    int NavMeshArray_GetNonDeletedNavMeshCount();
};

int NavMeshArray::NavMeshArray_GetNonDeletedNavMeshCount()
{
    NavMeshArray_ArrayAccessLock.BSReadWriteLock_LockForRead();
    int count = 0;
    for (uint32_t i = 0; i < size; ++i)
        if (!GetAt(i)->IsInactive())
            ++count;
    NavMeshArray_ArrayAccessLock.BSReadWriteLock_UnlockRead();
    return count;
}
}   // namespace ns_NavMeshArray_GetNonDeletedNavMeshCount

// @f4 0x14074b570  shared/pathfinding/navmesh/NavMeshArray.cpp:24
namespace ns_NavMeshArray_RemoveNavMesh {
struct Object;
struct NavMesh;

struct Object
{
    NavMesh* m0; // +0x0
};

struct NavMesh
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern unsigned char NavMeshArray_ArrayAccessLock[];
void NavMeshArray_RemoveNavMeshByIndexInternal(void*, int);
int NavMeshArray_GetNavMeshIndex(void*, void*);
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

void NavMeshArray_RemoveNavMesh(void* apArg1, Object* apArg2, void* unusedArg3)
{
    void* tmp;
    tmp = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m0->m30);
    }
    int result = NavMeshArray_GetNavMeshIndex(apArg1, &tmp);
    if (result != -1)
    {
        BSReadWriteLock_LockForWrite(NavMeshArray_ArrayAccessLock);
        NavMeshArray_RemoveNavMeshByIndexInternal(apArg1, result);
        BSReadWriteLock_UnlockWrite(NavMeshArray_ArrayAccessLock);
    }
    if (apArg2->m0 != 0)
    {
        NavMesh* value6 = apArg2->m0;
        if (_InterlockedDecrement((long*)&apArg2->m0->m30) == 0)
        {
            value6->vf0(1);
        }
    }
}
}   // namespace ns_NavMeshArray_RemoveNavMesh

// @f4 0x14074b600  shared/pathfinding/navmesh/NavMeshArray.cpp:54
namespace ns_NavMeshArray_RemoveNavMeshByID {
extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);
extern "C" void BSReadWriteLock_LockForWrite(void* lock);
extern "C" void BSReadWriteLock_UnlockWrite(void* lock);
extern "C" void NavMeshArray_RemoveNavMeshByIndexInternal(void* self, int32_t index);
extern "C" uint8_t NavMeshArray_ArrayAccessLock[];

// One registered object.  src: reasoned name
struct Object
{
    uint8_t m_auGap00[0x14];
    int32_t m_iId;  // 0x14
};

// The object holding the registration array.  src: reasoned name
struct NavMeshArray
{
    Object** m_pData;      // 0x00
    uint8_t m_auGap08[8];  // 0x08
    uint32_t m_uCount;     // 0x10
    void RemoveNavMeshByID(unsigned int id);
};

// Finds the index of the object with the given id under the read lock.
// src: reasoned name
static __forceinline int32_t FindIndex(NavMeshArray* self, int32_t id)
{
    BSReadWriteLock_LockForRead(NavMeshArray_ArrayAccessLock);

    for (uint32_t i = 0; i < self->m_uCount; ++i)
    {
        if (self->m_pData[i]->m_iId == id)
        {
            BSReadWriteLock_UnlockRead(NavMeshArray_ArrayAccessLock);
            return (int32_t)i;
        }
    }

    BSReadWriteLock_UnlockRead(NavMeshArray_ArrayAccessLock);
    return -1;
}

// src: reasoned name — rebinds the object with the given id under the write lock.
void NavMeshArray::RemoveNavMeshByID(unsigned int auiNavMeshID)
{
    int32_t index = FindIndex(this, auiNavMeshID);
    if (index != -1)
    {
        BSReadWriteLock_LockForWrite(NavMeshArray_ArrayAccessLock);
        NavMeshArray_RemoveNavMeshByIndexInternal(this, index);
        BSReadWriteLock_UnlockWrite(NavMeshArray_ArrayAccessLock);
    }
}
}   // namespace ns_NavMeshArray_RemoveNavMeshByID

// @f4 0x14074b6b0  shared/pathfinding/navmesh/NavMeshArray.cpp:36
namespace ns_NavMeshArray_RemoveNavMeshByIndex {
class NavMeshArray;
extern unsigned char NavMeshArray_ArrayAccessLock[];
void NavMeshArray_RemoveNavMeshByIndexInternal(void*, int);
void BSReadWriteLock_LockForWrite(void*, int);
void BSReadWriteLock_UnlockWrite(void*);

void NavMeshArray_RemoveNavMeshByIndex(NavMeshArray* apArg1, unsigned int aiNavMeshIndex)
{
    BSReadWriteLock_LockForWrite(NavMeshArray_ArrayAccessLock, aiNavMeshIndex);
    NavMeshArray_RemoveNavMeshByIndexInternal(apArg1, aiNavMeshIndex);
    BSReadWriteLock_UnlockWrite(NavMeshArray_ArrayAccessLock);
}
}   // namespace ns_NavMeshArray_RemoveNavMeshByIndex

// @f4 0x14074b700  shared/pathfinding/navmesh/NavMeshArray.cpp:230
namespace ns_NavMeshArray_ClearAllMeshes {

class BSNavmesh;

class BSPathing {
public:
    void UnlockExpiredNavMeshesForWrite();
    void AddExpiredNavmesh(BSNavmesh* navmesh);
};

class NavMesh {
public:
    virtual void Destroy(uint32_t flags);
    char pad[0x28];
    long refCount;
};

bool BSPathing_TryLockExpiredNavMeshesForWrite(BSPathing* pathing);
extern BSReadWriteLock NavMeshArray_ArrayAccessLock;
extern BSPathing* BSTSingletonSDMBase_pinstanceS_Pathing;

struct NavMeshIterator {
    NavMesh** ptr;
    NavMesh*& operator*() const { return *ptr; }
    NavMeshIterator& operator++() { ++ptr; return *this; }
    bool operator!=(const NavMeshIterator& other) const { return ptr != other.ptr; }
};

class NavMeshArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void ClearAllMeshes();
    __forceinline NavMeshIterator begin() { NavMesh** first; if (!size) first = 0; else first = (NavMesh**)data; NavMeshIterator it; (&it.ptr)[0] = first; return it; }
    __forceinline NavMeshIterator end() { NavMesh** last; if (!size) last = 0; else last = (NavMesh**)data + size; NavMeshIterator it = { last }; return it; }
    void Clear();
};

__forceinline void NavMeshArray::Clear()
{
    NavMesh** items = (NavMesh**)data;
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            NavMesh* mesh = items[i];
            if (mesh && _InterlockedDecrement(&mesh->refCount) == 0)
                mesh->Destroy(1);
        }
        Deallocate();
        size = 0;
    }
}

// src: PC_PDB_2019 0x14074b700
void NavMeshArray::ClearAllMeshes()
{
    NavMeshArray_ArrayAccessLock.LockForWrite();
    if (BSPathing_TryLockExpiredNavMeshesForWrite(BSTSingletonSDMBase_pinstanceS_Pathing)) {
        Clear();
        BSTSingletonSDMBase_pinstanceS_Pathing->UnlockExpiredNavMeshesForWrite();
    } else {
        NavMeshIterator it = begin();
        NavMeshIterator last = end();
        for (; it != last; ++it) {
            NavMesh* mesh = *it;
            BSTSingletonSDMBase_pinstanceS_Pathing->AddExpiredNavmesh(mesh ? (BSNavmesh*)((char*)mesh + 0x28) : 0);
        }
        Clear();
    }
    NavMeshArray_ArrayAccessLock.UnlockWrite();
}
}   // namespace ns_NavMeshArray_ClearAllMeshes

// @f4 0x14074b850  shared/pathfinding/navmesh/NavMeshArray.cpp:66
#pragma push_macro("LocalBSReadWriteLock")
#pragma push_macro("LocalBSTArray_NavMesh")
#pragma push_macro("LocalBSTSmartPointer_NavMesh")
#pragma push_macro("LocalNavMeshArray")
#pragma push_macro("LocalNavMesh")
namespace ns_NavMeshArray_RemoveMeshPointer {
// addr: 0x14074b850
// src: Fallout NavMeshArray::RemoveMeshPointer (PC_PDB_2019 0x14074b850)

#define LocalBSTSmartPointer_NavMesh BSTSmartPointer_NavMesh
#define LocalBSTArray_NavMesh BSTArray_NavMesh
#define LocalBSReadWriteLock BSReadWriteLock
#define LocalNavMeshArray NavMeshArray
#define LocalNavMesh NavMesh

class LocalBSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
};

extern LocalBSReadWriteLock NavMeshArray_ArrayAccessLock;

struct LocalNavMesh
{
    virtual ~LocalNavMesh();
    uint8_t pad[0x28];
    long uiRefCount;
};

struct LocalBSTSmartPointer_NavMesh
{
    LocalNavMesh* pPtr;
    LocalBSTSmartPointer_NavMesh(const LocalBSTSmartPointer_NavMesh& arRHS) : pPtr(arRHS.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    bool operator==(const LocalBSTSmartPointer_NavMesh& arRHS) const { return pPtr == arRHS.pPtr; }
    ~LocalBSTSmartPointer_NavMesh()
    {
        LocalNavMesh* p = pPtr;
        if (p)
        {
            if (_InterlockedDecrement(&p->uiRefCount) == 0)
                delete p;
        }
    }
};

struct LocalBSTArray_NavMesh
{
    LocalBSTSmartPointer_NavMesh* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
    uint32_t pad14;

    uint32_t GetItemIndex(const LocalBSTSmartPointer_NavMesh& aItem) const
    {
        uint32_t uiIndex = (uint32_t)-1;
        for (uint32_t i = 0; i < uiSize && uiIndex == (uint32_t)-1; ++i)
        {
            if (pData[i] == aItem)
                uiIndex = i;
        }
        return uiIndex;
    }
};

class NavMeshArray
{
public:
    LocalBSTArray_NavMesh kArray;

    void RemoveMeshPointer(LocalBSTSmartPointer_NavMesh apNavMesh);
private:
    void RemoveNavMeshByIndexInternal(uint32_t auiIndex) throw();
};

void NavMeshArray::RemoveMeshPointer(LocalBSTSmartPointer_NavMesh apNavMesh)
{
    NavMeshArray_ArrayAccessLock.LockForWrite();
    uint32_t uiIndex = kArray.GetItemIndex(apNavMesh);
    if (uiIndex != (uint32_t)-1)
        RemoveNavMeshByIndexInternal(uiIndex);
    NavMeshArray_ArrayAccessLock.UnlockWrite();
}
}   // namespace ns_NavMeshArray_RemoveMeshPointer
#pragma pop_macro("LocalBSReadWriteLock")
#pragma pop_macro("LocalBSTArray_NavMesh")
#pragma pop_macro("LocalBSTSmartPointer_NavMesh")
#pragma pop_macro("LocalNavMeshArray")
#pragma pop_macro("LocalNavMesh")

// @f4 0x14074b8f0  shared/pathfinding/navmesh/NavMeshArray.cpp:117
namespace ns_NavMeshArray_FindNavmeshForPoint {
struct SpinLock;

class NavMesh
{
public:
    virtual ~NavMesh();
    unsigned char entryState[0x20];
    const char* key;
    volatile long references;
};

struct EntryPointer
{
    NavMesh* entry;

    void Set(NavMesh* incoming)
    {
        NavMesh* previous = entry;
        if (incoming != previous)
        {
            if (incoming)
                _InterlockedIncrement(&incoming->references);
            entry = incoming;
            if (previous && !_InterlockedDecrement(&previous->references))
                delete previous;
        }
    }
};

struct NavMeshArray
{
    NavMesh** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
    bool FindNavmeshForPoint(const char* query, EntryPointer* output);
};

extern SpinLock NavMeshArray_ArrayAccessLock;
void BSReadWriteLock_LockForRead(SpinLock* lock);
void BSReadWriteLock_UnlockRead(SpinLock* lock);
bool BSNavmesh_IsPointInsideNavmesh(const char* const* key, const char* query);

bool NavMeshArray::FindNavmeshForPoint(const char* aPoint, EntryPointer* aReturnNavMeshPtr)
{
    BSReadWriteLock_LockForRead(&NavMeshArray_ArrayAccessLock);
    bool found;
    for (uint32_t index = 0; index < count; ++index)
    {
        if (BSNavmesh_IsPointInsideNavmesh(&entries[index]->key, aPoint))
        {
            aReturnNavMeshPtr->Set(entries[index]);
            found = true;
            goto unlock;
        }
    }
    found = false;

unlock:
    BSReadWriteLock_UnlockRead(&NavMeshArray_ArrayAccessLock);
    return found;
}
}   // namespace ns_NavMeshArray_FindNavmeshForPoint

// @f4 0x14074b9a0  shared/pathfinding/navmesh/NavMeshArray.cpp:141
namespace ns_NavMeshArray_FindNavmeshAndTriangleForPoint {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};
extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct BSNavmesh { char pad[8]; };

class NavMesh
{
public:
    virtual void* Delete(uint32_t flags);
    char pad[0x28 - 8];
    BSNavmesh sub;          // 0x28
    long refCount;              // 0x30
};

struct NavMeshArray
{
    void* data;                 // 0x00
    NavMesh* At(uint32_t i) const { return ((NavMesh**)data)[i]; }
    uint32_t pad08[2];
    uint32_t size;              // 0x10
    bool FindNavmeshAndTriangleForPoint(void* key, NavMesh** out, uint16_t* index);
};

uint16_t BSNavmesh_FindTriangleForLocation(BSNavmesh* sub, void* key);

bool NavMeshArray::FindNavmeshAndTriangleForPoint(void* aPoint, NavMesh** aReturnNavMeshPtr, uint16_t* arReturnTriangle)
{
    NavMeshArray_ArrayAccessLock.BSReadWriteLock_LockForRead();
    bool found = false;
    for (uint32_t i = 0; i < size && !found; ++i)
    {
        uint16_t idx = BSNavmesh_FindTriangleForLocation(&At(i)->sub, aPoint);
        *arReturnTriangle = idx;
        if (idx != 0xffff)
        {
            NavMesh* e = At(i);
            NavMesh* old = *aReturnNavMeshPtr;
            if (e != old)
            {
                if (e)
                    _InterlockedIncrement(&e->refCount);
                *aReturnNavMeshPtr = e;
                if (old && _InterlockedDecrement(&old->refCount) == 0)
                    old->Delete(1);
            }
            found = true;
        }
    }
    NavMeshArray_ArrayAccessLock.BSReadWriteLock_UnlockRead();
    return found;
}
}   // namespace ns_NavMeshArray_FindNavmeshAndTriangleForPoint

// @f4 0x14074ba80  shared/pathfinding/navmesh/NavMeshArray.cpp:165
void NavMeshArray_FindClosestNavmeshAndTriangleForPoint(void* apA, void* apB, void* apC, void* apOut);

void NavMeshArray_FindClosestNavmeshForPoint(void* apA, void* apB, void* apC)
{
	char acBuffer[8];
	NavMeshArray_FindClosestNavmeshAndTriangleForPoint(apA, apB, apC, acBuffer);
}

// @f4 0x14074bcd0  shared/pathfinding/navmesh/NavMeshArray.cpp:78
namespace ns_NavMeshArray_RemoveNavMeshByIndexInternal {
struct NavMeshArray;
struct Type1_0;

struct NavMeshArray
{
	Type1_0* p0;
    void RemoveNavMeshByIndexInternal(unsigned int auiArg1);
};

struct Type1_0
{
	unsigned __int64 a0[1];
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Pathing;
unsigned char BSPathing_TryLockExpiredNavMeshesForWrite(unsigned __int64);
void BSTArray_Remove_NavMesh(NavMeshArray*, unsigned int, unsigned int);
void BSPathing_UnlockExpiredNavMeshesForWrite(unsigned __int64);
void BSPathing_AddExpiredNavmesh(unsigned __int64, unsigned __int64);

void NavMeshArray::RemoveNavMeshByIndexInternal(unsigned int auiIndex)
{
	unsigned char tryLockExpiredNavMeshesForWrite = BSPathing_TryLockExpiredNavMeshesForWrite(BSTSingletonSDMBase_pinstanceS_Pathing);
	if ((unsigned char)tryLockExpiredNavMeshesForWrite)
	{
	BSTArray_Remove_NavMesh(this, (unsigned int)auiIndex, 1);
	BSPathing_UnlockExpiredNavMeshesForWrite(BSTSingletonSDMBase_pinstanceS_Pathing);
	return;
	}
	unsigned __int64 v0 = p0->a0[(unsigned __int64)((unsigned int)auiIndex)];
	unsigned __int64 v1;
	v1 = v0;
	if (v0)
	{
	v1 = v0 + 0x28;
	}
	BSPathing_AddExpiredNavmesh(BSTSingletonSDMBase_pinstanceS_Pathing, v1);
	BSTArray_Remove_NavMesh(this, (unsigned int)auiIndex, 1);
}
}   // namespace ns_NavMeshArray_RemoveNavMeshByIndexInternal

// @f4 0x14074bd60  shared/pathfinding/navmesh/NavMeshArray.cpp:253
namespace ns_NavMeshArray_lambda_6350d609_operator_call {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Pathing;
void BSPathing_AddExpiredNavmesh(unsigned __int64, unsigned __int64);

unsigned int NavMeshArray_lambda_6350d609_operator_call(void*, Arg1* arspNavmesh)
{
	unsigned __int64 v0 = arspNavmesh->u0;
	unsigned __int64 v1;
	v1 = v0;
	if (v0)
	{
	v1 = v0 + 0x28;
	}
	BSPathing_AddExpiredNavmesh(BSTSingletonSDMBase_pinstanceS_Pathing, v1);
	return BSContainer::Continue;
}
}   // namespace ns_NavMeshArray_lambda_6350d609_operator_call

// @f4 0x14074bd90  shared/pathfinding/navmesh/NavMeshArray.cpp:253
namespace ns_NavMeshArray_lambda_6350d609_helper_func_cdecl {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Pathing;
void BSPathing_AddExpiredNavmesh(unsigned __int64, unsigned __int64);

unsigned int NavMeshArray_lambda_6350d609_helper_func_cdecl(Object* arspNavmesh)
{
	unsigned __int64 v0 = arspNavmesh->u0;
	unsigned __int64 v1;
	v1 = v0;
	if (v0)
	{
	v1 = v0 + 0x28;
	}
	BSPathing_AddExpiredNavmesh(BSTSingletonSDMBase_pinstanceS_Pathing, v1);
	return BSContainer::Continue;
}
}   // namespace ns_NavMeshArray_lambda_6350d609_helper_func_cdecl

// @f4 0x14074bde0  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x14074be30  bscore/bstarrayalg.h:220
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSTArray(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}

// @f4 0x14074be80  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_6350d609 {
struct Item
{
    uint8_t unknown000[0x28];
    uint8_t unknown028;
};

extern "C" void BSPathing_AddExpiredNavmesh(void* heap, void* object);

extern void* BSTSingletonSDMBase_pinstanceS_Pathing;

struct ItemArray
{
    Item** data;
    uint8_t unknown008[0x8];
    uint32_t count;

    uint32_t BSTArray_ForEach_lambda_6350d609();
};

uint32_t ItemArray::BSTArray_ForEach_lambda_6350d609()
{
    Item** current = count == 0 ? 0 : data;
    Item** end = count == 0 ? 0 : data + count;
    for (; current != end; ++current)
    {
        Item* item = *current;
        void* object = item ? &item->unknown028 : 0;
        BSPathing_AddExpiredNavmesh(BSTSingletonSDMBase_pinstanceS_Pathing, object);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_6350d609

// @f4 0x14074bf10  shared/pathfinding/navmesh/NavMeshArray.h:293

struct BSAutoReadLock
{
    explicit BSAutoReadLock(BSReadWriteLock* l) throw() : lock(l) { lock->LockForRead(); }
    ~BSAutoReadLock() throw() { lock->UnlockRead(); }

    BSReadWriteLock* lock;
};

class NavMesh
{
public:
    char pad00[0x14];
    uint32_t formID;        // 0x14
};

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class NavMeshArray
{
public:
    NavMesh** data;         // 0x00
    uint32_t capacity;      // 0x08
    uint32_t pad0c;
    uint32_t size;          // 0x10

    // src: PC_PDB_2019 0x14074bf10
    uint32_t GetNavMeshIndex(uint32_t apNavMeshID);
};

uint32_t NavMeshArray::GetNavMeshIndex(uint32_t apNavMeshID)
{
    BSAutoReadLock guard(&NavMeshArray_ArrayAccessLock);
    for (uint32_t i = 0; i < size; ++i)
    {
        if (data[i]->formID == apNavMeshID)
            return i;
    }
    return 0xffffffff;
}

// @f4 0x14074c030  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_NavMesh {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_MoveItems_NavMesh(CharPtrArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(char*));
}
}   // namespace ns_BSTArray_MoveItems_NavMesh

// @f4 0x14074c060  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_NavMesh {
struct NavMesh {
    virtual ~NavMesh();
    uint8_t unk08[0x28];
    volatile long refCount;
};

struct Arr {
    NavMesh** data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

void BSTArray_Remove_NavMesh(Arr* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t size = arr->base.size;
    if (aiHowMany == size) {
        NavMesh** p = arr->data;
        if (p) {
            if (size) {
                size_t i = size;
                do {
                    NavMesh* obj = *p;
                    if (obj) {
                        if (_InterlockedDecrement(&obj->refCount) == 0) {
                            delete obj;
                        }
                    }
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        NavMesh** p = arr->data + aiIndex;
        if (aiHowMany) {
            size_t i = aiHowMany;
            do {
                NavMesh* obj = *p;
                if (obj) {
                    if (_InterlockedDecrement(&obj->refCount) == 0) {
                        delete obj;
                    }
                }
                ++p;
                --i;
            } while (i);
        }
        arr->base.MoveItems(arr->data, aiIndex, aiIndex + aiHowMany, arr->base.size - aiIndex - aiHowMany, sizeof(NavMesh*));
        arr->base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_NavMesh

// @f4 0x142a64ae0  shared/pathfinding/navmesh/NavMeshArray.cpp:19
namespace ns_init_NavMeshArray_ArrayAccessLock {
void BSReadWriteLock_ctor(void* object);
extern char NavMeshArray_ArrayAccessLock;

void init_NavMeshArray_ArrayAccessLock()
{
    BSReadWriteLock_ctor(&NavMeshArray_ArrayAccessLock);
}
}   // namespace ns_init_NavMeshArray_ArrayAccessLock
