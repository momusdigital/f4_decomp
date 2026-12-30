// Functions of bspathfinding/MovementAvoidBoxManager in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include <new>
#include "types/BSPathingDoor.h"
#include "types/MovementAvoidBoxQuery.h"

// @f4 0x142530c50  bspathfinding/MovementAvoidBoxManager.cpp:177
namespace ns_MovementAvoidBoxManager_RemoveAllPendingOperations {
// src: PC_PDB_2019 0x142530c50

class BSPathingDoor {
public:
    virtual void Delete(uint32_t flags);
    volatile long m_refCount;
};

struct RefPtr {
    RefPtr& operator=(BSPathingDoor* ptr) {
        if (m_ptr) {
            BSPathingDoor* old = m_ptr;
            m_ptr = ptr;
            if (_InterlockedDecrement(&old->m_refCount) == 0) {
                old->Delete(1);
            }
        }
        return *this;
    }
    BSPathingDoor* m_ptr;
};

struct Sub {
    uint32_t m_val0;
    uint32_t m_unk04;
    RefPtr m_ref;
    volatile long m_lock;
};

class BSPathingLocation {
public:
    ~BSPathingLocation();
    uint8_t m_unk00[0x40];
};

struct Elem {
    uint64_t m_unk00;
    BSPathingLocation m_loc;
    Sub* m_sub;
};

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    void Clear() {
        Elem* it = static_cast<Elem*>(data);
        if (it) {
            uint32_t count = size;
            if (count) {
                BSPathingLocation* loc = &it->m_loc;
                uint64_t n = count;
                do {
                    loc->~BSPathingLocation();
                    loc = reinterpret_cast<BSPathingLocation*>(reinterpret_cast<uint8_t*>(loc) + sizeof(Elem));
                    --n;
                } while (n);
            }
            Deallocate();
            size = 0;
        }
    }
};

class Host {
public:
    void LocalClear(uint32_t val);

    uint32_t m_unk00;
    BSSpinLock m_lock;
    uint32_t m_unk0C;
    Array m_arr;
};

void Host::LocalClear(uint32_t aeResultToSend) {
    BSAutoLock<BSSpinLock> guard(m_lock);
    for (uint32_t i = 0; i < m_arr.size; ++i) {
        Sub* s = static_cast<Elem*>(m_arr.data)[i].m_sub;
        while (_InterlockedCompareExchange(&s->m_lock, -1, 0) != 0) {
        }
        s->m_val0 = aeResultToSend;
        s->m_ref = nullptr;
        _InterlockedExchange(&s->m_lock, 1);
    }
    m_arr.Clear();
}
}   // namespace ns_MovementAvoidBoxManager_RemoveAllPendingOperations

// @f4 0x142530d80  bspathfinding/MovementAvoidBoxManager.cpp:199
namespace ns_MovementAvoidBoxManager_Update {
extern __declspec(thread) int etMemContextS;
extern unsigned int iMaxAvoidBoxCheckPerFrame_uValue_str;

void BSPathingLocation_dtor(BSPathingLocation* apLocation);


struct DoorPointer {
    DoorPointer() : pPtr(0) {}
    ~DoorPointer() {
        BSPathingDoor* p = pPtr;
        if (p && _InterlockedExchangeAdd((long*)&p->uiRefCount, -1) - 1 == 0) {
            delete p;
        }
    }
    DoorPointer& operator=(const DoorPointer& arRhs) {
        BSPathingDoor* pOld = pPtr;
        BSPathingDoor* pNew = arRhs.pPtr;
        if (pNew != pOld) {
            if (pNew) {
                _InterlockedIncrement((long*)&pNew->uiRefCount);
            }
            pPtr = pNew;
            if (pOld && _InterlockedExchangeAdd((long*)&pOld->uiRefCount, -1) - 1 == 0) {
                delete pOld;
            }
        }
        return *this;
    }
    BSPathingDoor* pPtr;
};

class MovementAvoidBoxResultSignal {
public:
    class Result {
    public:
        Result() : eType(-1) {}
        int eType;
        DoorPointer spDoor;
    };

    void Set(const Result& arResult) {
        while (_InterlockedCompareExchange(&eState, -1, 0) != 0) {
        }
        kValue = arResult;
        _InterlockedExchange(&eState, 1);
    }

    Result kValue;
    long eState;
};


struct MovementAvoidBoxOperation {
    unsigned int iSenderID;
    MovementAvoidBoxQuery Query;
    MovementAvoidBoxResultSignal* pResult;

    ~MovementAvoidBoxOperation() { BSPathingLocation_dtor(&Query.Location); }
};

template <> class BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    MovementAvoidBoxOperation* Buffer() { return static_cast<MovementAvoidBoxOperation*>(data); }

    __forceinline void Clear() {
        if (data) {
            MovementAvoidBoxOperation* pItem = Buffer();
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i) {
                pItem[i].~MovementAvoidBoxOperation();
            }
            size = 0;
        }
    }

    __forceinline void RemoveFirst() {
        if (size == 1) {
            Clear();
        } else {
            Buffer()->~MovementAvoidBoxOperation();
            MoveItems(data, 0, 1, size - 1, sizeof(MovementAvoidBoxOperation));
            --size;
        }
    }
};

struct ScopedMemoryContext {
    __forceinline ScopedMemoryContext(int aiContext) { iSaved = etMemContextS; etMemContextS = aiContext; }
    __forceinline ~ScopedMemoryContext() { etMemContextS = iSaved; }
    int iSaved;
};

class MovementAvoidBoxManager {
public:
    void Update();

private:
    bool CheckAvoidBox(const MovementAvoidBoxQuery& arQuery, MovementAvoidBoxResultSignal::Result& arResult);

public:
    uint32_t uiUnk00;
    BSSpinLock PendingOperationsLock;
    BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator> PendingOperationsA;
};

// src: PC_PDB_2019 0x142530d80
void MovementAvoidBoxManager::Update()
{
    ScopedMemoryContext kContext(0x47);
    uint32_t uiChecked = 0;
    PendingOperationsLock.Lock();
    while (PendingOperationsA.size) {
        if (uiChecked >= iMaxAvoidBoxCheckPerFrame_uValue_str) {
            break;
        }
        MovementAvoidBoxOperation* pOperation = PendingOperationsA.Buffer();
        ++uiChecked;
        MovementAvoidBoxResultSignal::Result result;
        if (CheckAvoidBox(pOperation->Query, result)) {
            pOperation->pResult->Set(result);
            PendingOperationsA.RemoveFirst();
        }
    }
    PendingOperationsLock.Unlock();
}
}   // namespace ns_MovementAvoidBoxManager_Update

// @f4 0x1425315d0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_MovementAvoidBoxOperation {
class MovementAvoidBoxResultSignal;

struct BSNavmeshInfo;
struct BSPathingCell;
struct BSPathingLocation;
void BSPathingLocation_dtor(BSPathingLocation* location);
struct BSPathingLocation {
    float Location[3];
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    ~BSPathingLocation() { BSPathingLocation_dtor(this); }
    BSPathingLocation(const BSPathingLocation& other);
};
void BSPathingLocation_ctor_2(BSPathingLocation* query, const BSPathingLocation& other);
inline BSPathingLocation::BSPathingLocation(const BSPathingLocation& other) {
    BSPathingLocation_ctor_2(this, other);
}
struct MovementAvoidBoxQuery {
    BSPathingLocation data;
    float x, y, z;
};
class MovementAvoidBoxOperation {
    unsigned int iSenderID;
    MovementAvoidBoxQuery Query;
    MovementAvoidBoxResultSignal* pResult;
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg> void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, Arg aP0);
};

template <> template <>
// src: PC_PDB_2019 0x1425315d0
void BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::ConstructItems<const MovementAvoidBoxOperation&>(
    unsigned int aiStartIndex, unsigned int aiCount, const MovementAvoidBoxOperation& aP0)
{
    MovementAvoidBoxOperation* next = static_cast<MovementAvoidBoxOperation*>(data) + aiStartIndex;
    if (aiCount) {
        size_t remaining = aiCount;
        do {
            new (next) MovementAvoidBoxOperation(aP0);
            ++next;
        } while (--remaining);
    }
}
}   // namespace ns_BSTArray_ConstructItems_MovementAvoidBoxOperation

// @f4 0x142531a00  bscore/BSTArray.inl:584
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_Add {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after the addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142531a00 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// The heap allocator's accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (the copy constructor and its parameter; the size, 0x30, with the alignment of its pointer
// members); a private stand-in until include/ has it
class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& arLoc);

private:
    uint64_t unknown000[0x6];
};

// src: PDB 1.10.155 (members, the copy constructor and its parameter, with the body of the game's own copy
// 0x1425317e0); a private stand-in until include/ has it
class MovementAvoidBoxQuery
{
public:
    MovementAvoidBoxQuery(const MovementAvoidBoxQuery& arAvoidBoxQuery)
        : Location(arAvoidBoxQuery.Location),
          fRadius(arAvoidBoxQuery.fRadius),
          fHeightOffset(arAvoidBoxQuery.fHeightOffset),
          fZAngle(arAvoidBoxQuery.fZAngle)
    {
    }

private:
    BSPathingLocation Location;
    float fRadius;
    float fHeightOffset;
    float fZAngle;
};

class MovementAvoidBoxResultSignal;

// src: PDB 1.10.155 (members, the copy constructor and its parameter, with the body of the game's own copy
// 0x142531710); a private stand-in until include/ has it
class MovementAvoidBoxOperation
{
public:
    MovementAvoidBoxOperation(const MovementAvoidBoxOperation& arOperation)
        : iSenderID(arOperation.iSenderID),
          Query(arOperation.Query),
          pResult(arOperation.pResult)
    {
    }

private:
    unsigned int iSenderID;
    MovementAvoidBoxQuery Query;
    MovementAvoidBoxResultSignal* pResult;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize and Add with its parameter); the
// inline member with its body as the template defines it
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    unsigned int Add(const T& aValue);

private:
    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0);
            ++item;
        }
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element. A slot is added at the end (growing the
// block when it is full) and a copy of the given operation is built in it; the slot's index is returned, or
// 0xFFFFFFFF when nothing could be added.
template <>
unsigned int BSTArray<MovementAvoidBoxOperation, BSTArrayHeapAllocator>::Add(const MovementAvoidBoxOperation& aValue)
{
    unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QAllocSize(),
                                          sizeof(MovementAvoidBoxOperation));
    if (index != 0xFFFFFFFF)
        ConstructItems<const MovementAvoidBoxOperation&>(index, 1, aValue);
    return index;
}
}   // namespace ns_BSTArray_MovementAvoidBoxOperation_BSTArrayHeapAllocator_Add
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
